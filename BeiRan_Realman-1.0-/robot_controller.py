# robot_controller.py

"""
机器人运动控制模块

该脚本是项目的“肌肉”，负责与睿尔曼（Realman）机械臂进行通信，并将最终生成的、
包含完整工艺参数的焊接路径发送给机械臂执行。它处理从连接、单位转换、
路径指令发送到安全断开的全部流程。

此版本采用先进的“分段提交”策略：
1. 在停留点之间，将所有路径点作为一个“运动段”通过 rm_moves(connect=1) 提交，
   由机器人底层控制器进行整体的平滑规划，以最大程度消除振动。
2. 在每个停留点，通过 rm_moves(connect=0) 触发该段运动的执行，并等待其完成。
3. 使用 time.sleep() 实现精确的程序停留。
"""

import json
import time
import numpy as np

# 假设睿尔曼的SDK已经安装，并且可以从以下路径导入
from Robotic_Arm.rm_robot_interface import RoboticArm, rm_thread_mode_e


def load_weld_path_data(file_path: str) -> list:
    """
    从JSON文件中加载包含工艺参数的焊接路径数据。
    """
    try:
        with open(file_path, 'r', encoding='utf-8') as f:
            data = json.load(f)
        path_data = data["weld_path_data"]
        print(f"成功从 {file_path} 加载路径数据，共 {len(path_data)} 个点。")
        return path_data
    except FileNotFoundError:
        print(f"错误：找不到路径文件 {file_path}")
        return []
    except Exception as e:
        print(f"错误：加载路径文件时发生未知错误: {e}")
        return []


def convert_path_units(path_data: list) -> list:
    """
    将路径数据中所有位姿的单位从项目内部的“毫米/度”转换为机器人SDK要求的“米/弧度”。
    """
    if not path_data:
        return []
    converted_path_data = []
    for point_obj in path_data:
        pose_mm_deg = np.array(point_obj['pose'])
        pose_m_rad_pos = pose_mm_deg[:3] / 1000.0
        pose_m_rad_rot = np.deg2rad(pose_mm_deg[3:])
        converted_pose = np.concatenate((pose_m_rad_pos, pose_m_rad_rot)).tolist()
        converted_path_data.append({
            "pose": converted_pose,
            "dwell_time": point_obj['dwell_time']
        })
    print("路径单位已成功从 (mm, deg) 转换为 (m, rad)。")
    return converted_path_data


def execute_weld_path(arm: RoboticArm, path_data: list, speed: int, cycle_delay_s: float, safe_height: float = 0.05):
    """
    控制机械臂执行给定的、包含停留指令的焊接路径。

    Args:
        arm (RoboticArm): 已实例化的机械臂对象。
        path_data (list): 经过单位转换后的路径点对象列表。
        speed (int): 机械臂运动速度百分比。
        cycle_delay_s (float): 每个 rm_moves 指令间的发送延迟，防止控制器缓存溢出。
        safe_height (float): 移动到路径起始点上方的安全高度（单位：米）。
    """
    if not path_data:
        print("路径为空，无法执行。")
        return

    start_pose = path_data[0]['pose']

    # 步骤1：安全移动到起始点上方
    print("\n步骤1：安全移动到起始点上方...")
    # 使用关节运动(movej_p)快速移动到任务区附近，block=1表示阻塞等待运动完成
    ret = arm.rm_movej_p(np.copy(start_pose).tolist(), speed, 0, 0, 1)
    if ret != 0:
        print(f"错误：移动到安全起始点失败，错误码: {ret}。程序终止。")
        return

    # 步骤2：线性接近路径起始点
    print("\n步骤2：线性移动到路径起始点...")
    # 使用直线运动(movel)精确地移动到路径的第一个点
    ret = arm.rm_movel(start_pose, speed // 2, 0, 0, 1)
    if ret != 0:
        print(f"错误：移动到路径起始点失败，错误码: {ret}。程序终止。")
        return

    # 步骤3：分段执行焊接路径
    print(f"\n步骤3：开始分段执行焊接路径...")

    segment_points = []
    for i, point_obj in enumerate(path_data):
        segment_points.append(point_obj)

        # 当遇到一个停留点，或者这是整个路径的最后一个点时，就作为一个运动段的结束
        if point_obj['dwell_time'] > 0 or i == len(path_data) - 1:
            print(f"--- 正在提交一个包含 {len(segment_points)} 个点的运动段，结束于总路径点 {i + 1} ---")

            # 提交这个运动段内的所有点
            for j, sub_point_obj in enumerate(segment_points):
                is_last_in_segment = (j == len(segment_points) - 1)
                # 核心逻辑：段内所有点connect=1，让控制器缓存并规划；段尾点connect=0，触发整个段的平滑运动
                connect_flag = 0 if is_last_in_segment else 1

                # block=1仅在段尾点生效，此时程序会等待机器人走完整个平滑段
                ret = arm.rm_moves(sub_point_obj['pose'], speed, 0, connect_flag, 1)
                if ret != 0:
                    print(f"错误：提交运动段中的第 {j + 1} 个点失败，错误码: {ret}。程序终止。")
                    return

                # 为每个非阻塞的moves指令增加一个短暂延时，防止因发送过快而冲垮控制器缓存
                if not is_last_in_segment:
                    time.sleep(cycle_delay_s)

            # 上一个 rm_moves(connect=0, block=1) 是阻塞的，所以代码执行到这里时，
            # 机器人已经运动到了这个运动段的终点（即停留点）。

            # 现在执行精确的程序停留
            dwell_time = point_obj['dwell_time']
            if dwell_time > 0:
                print(f"  --> 在第 {i + 1} 个点停留 {dwell_time:.2f} 秒...")
                time.sleep(dwell_time)

            # 清空列表，为下一个运动段做准备
            segment_points = []

    print("\n焊接路径执行完毕！")

    # 步骤4：任务完成，抬起机械臂
    print("\n步骤4：任务完成，抬起机械臂...")
    final_pose = path_data[-1]['pose']
    safe_end_pose = np.copy(final_pose)
    safe_end_pose[2] += safe_height
    ret = arm.rm_movel(safe_end_pose.tolist(), speed, 0, 0, 1)
    if ret != 0:
        print(f"警告：任务后抬升机械臂失败，错误码: {ret}。")


def main():
    """主函数，定义所有参数并按顺序执行整个流程。"""
    # =========================================================================
    # 1. 参数配置区域
    # =========================================================================
    ROBOT_IP = "192.168.1.19"
    ROBOT_PORT = 8080
    INPUT_PATH_FILE = 'weld_path.json'
    WELDING_SPEED = 5

    # --- 指令发送周期 ---
    # 用于控制发送给机器人的指令频率，防止因指令过快导致缓存区溢出。单位：秒。
    # 8ms (0.008s) 是一个相对安全的初始值，可以根据实际情况微调。
    CYCLE_DELAY_S = 0.025

    # =========================================================================
    # 2. 程序执行流程 (无需修改以下代码)
    # =========================================================================
    path_data_mm_deg = load_weld_path_data(INPUT_PATH_FILE)
    if not path_data_mm_deg:
        return
    path_data_m_rad = convert_path_units(path_data_mm_deg)

    arm = RoboticArm(rm_thread_mode_e.RM_TRIPLE_MODE_E)

    try:
        handle = arm.rm_create_robot_arm(ROBOT_IP, ROBOT_PORT)
        if handle is None or handle.id == 0:
            print(f"无法连接到机械臂 {ROBOT_IP}:{ROBOT_PORT}。请检查网络连接和IP设置。")
            return

        print(f"\n成功连接到机械臂，句柄ID: {handle.id}")
        execute_weld_path(arm, path_data_m_rad, WELDING_SPEED, CYCLE_DELAY_S)

    except Exception as e:
        print(f"程序执行过程中发生严重错误: {e}")
    finally:
        print("\n正在断开与机械臂的连接...")
        if 'arm' in locals() and arm is not None:
            # 注意：根据SDK文档，销毁所有连接和线程的函数是 rm_destroy()
            arm.rm_destroy()
        print("程序执行完毕。")


if __name__ == '__main__':
    main()

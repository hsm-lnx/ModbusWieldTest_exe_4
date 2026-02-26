# run_weld_damping_control.py

"""
睿尔曼机械臂焊接路径执行脚本 (无边缘停留)
经过测试目前无法正常发挥作用
================================================================================
脚本目标:
本脚本旨在控制睿尔曼机械臂，使其沿着一个预先计算好的、以JSON格式
存储的6D位姿路径进行运动。其特色是利用睿尔曼机械臂的“力跟踪”模式实现
主动的柔顺控制，通过将所有方向的期望力设置为零，来吸收和抑制机械臂在高速
摆动焊接过程中可能产生的振动，从而提升轨迹精度和焊接质量。

主要功能:
- 路径加载: 从JSON文件读取焊接路径点。
- 单位转换: 将路径点的单位从毫米(mm)和度(degree)转换为API要求的米(m)和弧度(rad)。
- 力位混合控制: 使用`rm_force_position_move()`透传指令 ，为每个路径点
  附加力控参数。
- 主动减振: 将`control_mode`全部设为“力跟踪模式” ，并将`desired_force`
  全部设为0 ，使机械臂表现出全向的柔顺性。

================================================================================
"""

import json
import math
import time
from Robotic_Arm.rm_robot_interface import *

# ==============================================================================
# --- 1. 全局参数配置区 ---
# ==============================================================================

# --- A. 机械臂连接配置 ---
ROBOT_IP = "192.168.1.19"  # 机械臂的IP地址
ROBOT_PORT = 8080          # 机械臂的端口号，默认为8080

# --- B. 日志与路径配置 ---
# 运行模式: 0 -> 仿真模式 (在不连接真实机械臂的情况下测试程序逻辑)
#           1 -> 真实模式 (控制真实机械臂，仅在此模式下能测出控制效果)
RUN_MODE = 1

ENABLE_LOGGING = False  # 是否开启日志记录功能
LOG_FILE_PATH = "robot_weld_damping_log.txt"  # 日志文件保存路径

PATH_FILE = '../weld_path.json'  # 存储焊接路径的JSON文件名

# --- C. 核心控制参数 ---
# 用于 rm_force_position_move_t 结构体
FLAG_FOR_POSE = 1       # 标志位, 1: 指令目标是位姿(pose)
SENSOR_TYPE = 1         # 传感器类型, 1: 使用末端六维力传感器
TOOL_FRAME_MODE = 1     # 控制坐标系, 1: 沿工具坐标系进行力控

# 控制模式: 4 -> 力跟踪模式。将六个自由度全部设为此模式以实现全向柔顺减振
CONTROL_MODE_SETTING = [ 4, 4, 4, 4, 4, 4]

# 期望力: 将所有方向的期望力/力矩设为0。在力跟踪模式下，机械臂会主动维持此状态以抑制振动
# 暂不确定这个力是怎么计算，是与静止状态的差值还是绝对值，如果是绝对值则需要手动补偿
DESIRED_FORCES = [5.5, -4, -2.8, 0, 0, 0]

# 跟随模式: True -> 高跟随，适用于需要精密轨迹跟踪的场景
HIGH_FOLLOW = True

# 轨迹模式 (仅在高跟随模式下生效): 0 -> 完全透传模式，不对预计算路径做额外处理，最适合本场景
TRAJECTORY_MODE = 0

# 力控轴的速度限制: 分别对应 [X, Y, Z, Rx, Ry, Rz]，单位为 [m/s] 和 [rad/s]
LIMIT_VEL = [0.2, 0.2, 0.2, 1.0, 1.0, 1.0]


def load_and_convert_weld_path(filename: str) -> list:
    """
    从JSON文件加载焊接路径，并将其单位从(mm, degree)转换为(m, rad)。

    pose参数为了保证0.001mm的位置分辨率和0.001rad的姿态分辨率，
    接收的单位必须是米(m)和弧度(rad) 。

    Args:
        filename (str): 输入的JSON文件名。

    Returns:
        list: 一个列表，其中每个元素都是一个转换好单位的6D位姿列表 [m, rad]。
              如果加载或转换失败，则返回空列表。
    """
    print(f"INFO: 正在从 {filename} 加载路径数据...")
    try:
        with open(filename, 'r', encoding='utf-8') as f:
            data = json.load(f)
        path_in_mm_deg = data['weld_path']

        path_in_m_rad = []
        for pose in path_in_mm_deg:
            # 执行单位转换
            new_pose = [
                pose[0] / 1000.0,      # x: mm -> m
                pose[1] / 1000.0,      # y: mm -> m
                pose[2] / 1000.0,      # z: mm -> m
                math.radians(pose[3]),  # rx: degree -> rad
                math.radians(pose[4]),  # ry: degree -> rad
                math.radians(pose[5]),  # rz: degree -> rad
            ]
            path_in_m_rad.append(new_pose)

        print(f"INFO: 路径加载和单位转换成功，共 {len(path_in_m_rad)} 个点。")
        return path_in_m_rad
    except FileNotFoundError:
        print(f"ERROR: 找不到路径文件 {filename}！请检查文件名和路径。")
        return []
    except Exception as e:
        print(f"ERROR: 加载或转换路径时出错: {e}")
        return []


def main():
    """
    程序主执行函数。
    负责初始化、连接、执行控制循环和安全清理。
    """
    # 加载并准备路径数据
    weld_path = load_and_convert_weld_path(PATH_FILE)
    if not weld_path:
        print("CRITICAL: 因路径数据未能加载，程序终止。")
        return

    # 实例化RoboticArm类，使用推荐的三线程模式以获得最佳性能
    arm = RoboticArm(rm_thread_mode_e.RM_TRIPLE_MODE_E)

    # ==========================================================================
    # --- A. 初始化与安全清理机制 ---
    # 使用try...finally结构，确保无论程序如何退出，清理代码都会被执行
    # ==========================================================================
    try:
        # 创建机械臂连接控制句柄
        handle = arm.rm_create_robot_arm(ROBOT_IP, ROBOT_PORT)
        print(f"INFO: 连接成功，句柄ID: {handle.id}")

        if ENABLE_LOGGING:
            # 设置日志保存路径
            arm.rm_set_log_save(LOG_FILE_PATH)
            print(f"INFO: 日志记录已开启，将保存到: {LOG_FILE_PATH}")

        # 设置真实/仿真模式
        arm.rm_set_arm_run_mode(RUN_MODE)
        mode_text = "仿真模式" if RUN_MODE == 0 else "真实模式"
        print(f"INFO: 已将机械臂设置为: {mode_text}")

        # ======================================================================
        # --- 【新增关键步骤】: 移动到路径起始点 ---
        # ======================================================================
        print("INFO: 正在移动到焊接路径的起始点...")

        # 提取路径的第一个点作为目标位姿
        start_pose = weld_path[0]
        move_ret = arm.rm_movej_p(start_pose, 20, 50, 0, 1)

        if move_ret == 0:
            print("INFO: 已成功到达起始点。")
        else:
            print(f"CRITICAL: 移动到起始点失败，错误码: {move_ret}。程序终止。")
            return

        # 等待操作者确认
        print("INFO: 请确保机械臂处于安全起始位置... 程序将在3秒后继续...")

        time.sleep(3)

        # ======================================================================
        # --- B. 主控制循环 ---
        # ======================================================================
        print("INFO: 开始执行减振摆动路径...")
        for i, pose_m_rad in enumerate(weld_path):
            # 打印当前进度
            print(f"INFO: 正在发送路径点 {i+1}/{len(weld_path)} (减振模式)")

            # 核心步骤: 为每个路径点创建独立的力控补偿参数对象
            force_move_param = rm_force_position_move_t(
                flag=FLAG_FOR_POSE,
                pose=pose_m_rad,
                sensor=SENSOR_TYPE,
                mode=TOOL_FRAME_MODE,
                follow=HIGH_FOLLOW,
                control_mode=CONTROL_MODE_SETTING,
                desired_force=DESIRED_FORCES,
                limit_vel=LIMIT_VEL,
                trajectory_mode=TRAJECTORY_MODE
            )

            # 调用API，发送包含位姿和力控参数的透传指令
            ret = arm.rm_force_position_move(force_move_param)

            # 检查指令返回值
            if ret != 0:
                print(f"ERROR: 发送路径点 {i+1} 失败，错误码: {ret}。路径执行中止。")
                break  # 如果指令失败，则跳出循环

            # 添加一个短暂的延时，以控制指令发送频率。
            # 0.02s对应50Hz，可根据实际控制器性能调整。
            time.sleep(0.02)

    except KeyboardInterrupt:
        # 允许用户通过 Ctrl+C 安全地中断程序
        print("\nWARN: 检测到手动中断 (Ctrl+C)。正在安全退出...")
    except Exception as e:
        # 捕获其他未知异常
        print(f"\nERROR: 程序发生未知错误: {e}")
    finally:
        # ======================================================================
        # --- C. 安全清理 ---
        # 无论程序是正常结束、手动中断还是异常退出，此部分代码都将被执行
        # ======================================================================
        # 检查arm对象是否已成功创建，并且通过查询信息确认连接仍然有效
        if 'arm' in locals() and arm.rm_get_robot_info()[0] == 0:
            print("INFO: 正在删除机械臂实例并断开连接...")
            # 删除指定机械臂实例，安全断开连接
            arm.rm_delete_robot_arm()
            print("INFO: 连接已断开。")
        else:
            print("WARN: 机械臂未连接或实例不存在，无需断开。")

        print("INFO: 程序执行完毕。")


if __name__ == '__main__':
    main()
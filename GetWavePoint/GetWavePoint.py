#GetWavePoint.py

import json
import math
import numpy as np
import matplotlib.pyplot as plt
from mpl_toolkits.mplot3d import Axes3D

 # ========== 功能函数部分 ==========
"""
从JSON文件读取焊接位姿数据(适配位置+欧拉角格式)
    
参数:
    json_file_path (str): JSON文件路径
        
返回:
    list: 包含所有位姿的列表,每个位姿是包含position和euler_angles的字典
        
示例JSON结构:
{
    "pose": [
        [10, 20, 30, 40, 50, 60],
        [11, 21, 31, 41, 51, 61]
    ]
}
"""
#todo:根据zx方向间距插值，而非y方向
def ReadJsonPoints(json_file_path):
    try:
        with open(json_file_path, 'r') as f:
            data = json.load(f)
            
            # 验证根结构包含pose键
            if "pose" not in data:
                raise ValueError("JSON文件缺少必需的'pose'键")
                
            poses_data = data["pose"]
            
            # 验证数据结构
            if not isinstance(poses_data, list):
                raise ValueError("'pose'对应的值应该是一个二维数组")
                
            parsed_poses = []
            for i, pose in enumerate(poses_data):
                # 验证每个位姿的数据格式
                if not isinstance(pose, list) or len(pose) != 6:
                    raise ValueError(f"位姿 {i+1} 格式错误，应为包含6个数值的数组")
                
                # 验证数值类型
                for j, val in enumerate(pose):
                    if not isinstance(val, (int, float)):
                        raise ValueError(f"位姿 {i+1} 的第{j+1}个值不是数字类型")
                
                # 解析为结构化数据
                parsed_poses.append({
                    "position": {
                        "x": pose[0],
                        "y": pose[1],
                        "z": pose[2]
                    },
                    "euler_angles": {
                        "roll": pose[3],
                        "pitch": pose[4],
                        "yaw": pose[5]
                    }
                })
            
            return parsed_poses#直接通过返回值调用获取的参数
            
    except FileNotFoundError:
        raise FileNotFoundError(f"文件 {json_file_path} 未找到")
    except json.JSONDecodeError:
        raise ValueError("JSON文件格式错误")
       
def GetWavePoint(p1,p2,w=0.0):
    """
    生成构成Z形路径的2个中间摆动点（均匀插值版本）
    参数:
        p1, p2: 相邻两个原始位姿点（字典格式）
    返回:
        wp1, wp2: 两个摆动点位姿字典
    """
    # 定义插值系数
    t1 = 1/4  # 第一个摆动点位置
    t2 = 3/4  # 第二个摆动点位置
    
    # 线性插值
    def LinearInterp(start, end, t):
        return start + (end - start) * t

    # 位置插值
    x_wp1 = LinearInterp(p1["position"]["x"], p2["position"]["x"], t1)
    z_wp1 = LinearInterp(p1["position"]["z"], p2["position"]["z"], t1)
    
    x_wp2 = LinearInterp(p1["position"]["x"], p2["position"]["x"], t2)
    z_wp2 = LinearInterp(p1["position"]["z"], p2["position"]["z"], t2)
    
    if w==0:
        y_wp1 = LinearInterp(p1["position"]["y"], p2["position"]["y"], t1)
        y_wp2 = LinearInterp(p1["position"]["y"], p2["position"]["y"], t2)
    else:
        # Y方向偏移计算（基于相邻点均值）
        y_base = (p1["position"]["y"] + p2["position"]["y"]) / 2
        y_wp1 = y_base + w  # 正向偏移
        y_wp2 = y_base - w  # 负向偏移

    # 欧拉角线性插值
    def angle_interp(a1, a2, t):
        return a1 + (a2 - a1) * t

    # 生成摆动点
    wp1 = {
        "position": {
            "x": x_wp1,
            "y": y_wp1,
            "z": z_wp1
        },
        "euler_angles": {
            "roll": angle_interp(p1["euler_angles"]["roll"], p2["euler_angles"]["roll"], t1),
            "pitch": angle_interp(p1["euler_angles"]["pitch"], p2["euler_angles"]["pitch"], t1),
            "yaw": angle_interp(p1["euler_angles"]["yaw"], p2["euler_angles"]["yaw"], t1)
        }
    }

    wp2 = {
        "position": {
            "x": x_wp2,
            "y": y_wp2,
            "z": z_wp2
        },
        "euler_angles": {
            "roll": angle_interp(p1["euler_angles"]["roll"], p2["euler_angles"]["roll"], t2),
            "pitch": angle_interp(p1["euler_angles"]["pitch"], p2["euler_angles"]["pitch"], t2),
            "yaw": angle_interp(p1["euler_angles"]["yaw"], p2["euler_angles"]["yaw"], t2)
        }
    }

    return wp1, wp2

def insert_points(input_json_path, output_json_path):
    """
    为输入JSON文件中的每个点插入新的点（LB、RB、LT、RT），并保存到输出JSON文件
    参数:
        input_json_path (str): 输入的JSON文件路径
        output_json_path (str): 输出的JSON文件路径
    """
    try:
        with open(input_json_path, 'r') as f:
            data = json.load(f)
            original_points = data["pose"]

        new_points_list = []
        for point in original_points:
            x, y, z = point[0], point[1], point[2]
            # 插入 LB 点
            lb = [x , y - 0.002, z, point[3], point[4], point[5], "LB"]
            # 插入 RB 点
            rb = [x , y + 0.002, z, point[3], point[4], point[5], "RB"]
            # 插入 LT 点
            lt = [x , y - 0.006, z + 0.01, point[3], point[4], point[5], "LT"]
            # 插入 RT 点
            rt = [x , y + 0.006, z + 0.01, point[3], point[4], point[5], "RT"]
            new_points = [lt, rt, lb, rb]
            new_points_list.append(new_points)

        output_data = {
            "pose": new_points_list
        }

        with open(output_json_path, 'w') as f:
            json.dump(output_data, f, indent=2)
        print(f"新的 JSON 文件 {output_json_path} 已生成。")
    except FileNotFoundError:
        print(f"文件 {input_json_path} 未找到。")
    except json.JSONDecodeError:
        print(f"JSON 文件 {input_json_path} 格式错误。")
    except KeyError:
        print(f"JSON 文件 {input_json_path} 缺少 'pose' 字段。")


    
def main(input_json_path, output_json_path,w=0.0):
    """
    主函数:读取原始焊接点位姿,生成摆动点并保存到新JSON文件
    
    参数:
        input_json_path (str): 输入的JSON文件路径
        output_json_path (str): 输出的JSON文件路径
    """
    # 读取原始点位姿
    original_poses = ReadJsonPoints(input_json_path)
    
    # 生成包含摆动点的新序列
    new_poses = []
    new_poses.extend([original_poses[0]])
    i=0
    while i<len(original_poses) - 1:
        print(i)
        p1 = original_poses[i]
        while i<len(original_poses) - 2 and abs(p1["position"]["x"]-original_poses[i+1]["position"]["x"])<0.002:i=i+1
        p2 = original_poses[i+1]
        # 生成并添加两个摆动点
        wp1, wp2 = GetWavePoint(p1, p2,w)
        if w==0:
            new_poses.extend([wp1, wp2, p2])
        else:
            new_poses.extend([wp1, wp2])
        i=i+1
    new_poses.extend([original_poses[len(original_poses) - 1]])
    
    
    # 转换为JSON可存储格式
    output_data = {"pose": []}
    for pose in new_poses:
        output_data["pose"].append([
            pose["position"]["x"],
            pose["position"]["y"],
            pose["position"]["z"],
            pose["euler_angles"]["roll"],
            pose["euler_angles"]["pitch"],
            pose["euler_angles"]["yaw"]
        ])
    
    # 写入输出文件
    with open(output_json_path, 'w') as f:
        json.dump(output_data, f, indent=4)

def VisualizeWeldingPath(original_poses, new_poses, show_plot=True, save_path=None):
    """
    完整的焊接路径可视化函数
    参数:
        original_poses (list): 原始点位字典列表
        new_poses (list): 包含摆动点的完整路径字典列表
        show_plot (bool): 是否显示交互窗口
        save_path (str): 图片保存路径（可选）
    """
    try:
        # 创建三维画布
        fig = plt.figure(figsize=(12, 8))
        ax = fig.add_subplot(111, projection='3d')

        # ========== 数据提取 ==========
        # 提取原始点坐标
        orig_x = [p["position"]["x"] for p in original_poses]
        orig_y = [p["position"]["y"] for p in original_poses]
        orig_z = [p["position"]["z"] for p in original_poses]

        # 提取完整路径坐标
        wave_x = [p["position"]["x"] for p in new_poses]
        wave_y = [p["position"]["y"] for p in new_poses]
        wave_z = [p["position"]["z"] for p in new_poses]

        # ========== 绘图元素 ==========
        # 绘制原始路径（红色虚线）
        ax.plot(orig_x, orig_y, orig_z, 
                'r--', marker='o', markersize=8, 
                linewidth=1.5, alpha=0.7, 
                label='Original Path')

        # 绘制摆动路径（蓝色实线）
        ax.plot(wave_x, wave_y, wave_z, 
                'b-', marker='x', markersize=6,
                linewidth=1.2, alpha=0.9,
                label='Wave Path')

        # ========== 图表装饰 ==========
        ax.set_xlabel('X (mm)', labelpad=15)
        ax.set_ylabel('Y (mm)', labelpad=15)
        ax.set_zlabel('Z (mm)', labelpad=15)
        ax.set_title('Welding Path Comparison', pad=20)
        
        # 设置视角参数
        ax.view_init(elev=25, azim=-45)  # 仰角25度，方位角-45度
        
        # 添加图例和网格
        ax.legend(loc='upper right', fontsize=10)
        ax.grid(True, linestyle=':', alpha=0.5)

        # ========== 输出控制 ==========
        if save_path:
            plt.savefig(save_path, dpi=300, bbox_inches='tight')
            print(f"可视化结果已保存至：{save_path}")
            
        if show_plot:
            plt.show()

    except Exception as e:
        print(f"可视化过程中发生错误：{str(e)}")

def VisualizeFromFiles(original_json_path, wave_json_path, **kwargs):
    """
    从文件加载数据的完整可视化流程
    参数:
        original_json_path: 原始路径文件
        wave_json_path: 生成的摆动路径文件
        kwargs: 传递给VisualizeWeldingPath的参数
    """
    def load_poses(json_path):
        """通用数据加载方法"""
        with open(json_path) as f:
            data = json.load(f)
        return [{
            "position": {"x": p[0], "y": p[1], "z": p[2]},
            "euler_angles": {"roll": p[3], "pitch": p[4], "yaw": p[5]}
        } for p in data["pose"]]

    try:
        # 加载数据
        original_poses = load_poses(original_json_path)
        wave_poses = load_poses(wave_json_path)
        
        # 执行可视化
        VisualizeWeldingPath(original_poses, wave_poses, **kwargs)
        
    except FileNotFoundError as e:
        print(f"文件不存在：{str(e)}")
    except json.JSONDecodeError:
        print("JSON文件解析错误,请检查文件格式")
    except KeyError:
        print("JSON结构错误,缺少'pose'字段")





if __name__ == "__main__":
    # 应用示例
    input_path = "D:\\QTfiles\\ModbusWieldTest_exe\\GetWavePoint_exe\\converted_weld_data.json"
    mid_path = "D:\\QTfiles\\ModbusWieldTest_exe\\GetWavePoint\\MidPoint.JSON"
    output_path = "D:\\QTfiles\\ModbusWieldTest_exe\\GetWavePoint\\WavePoint.JSON"
    trap_path = "D:\\QTfiles\\ModbusWieldTest_exe\\GetWavePoint_exe\\weld_data_4_points.json"

    # 调用 insert_points 函数
    insert_points(input_path, trap_path)
    
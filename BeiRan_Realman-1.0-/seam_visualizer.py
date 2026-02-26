# seam_visualizer.py

"""
焊缝扫描数据独立可视化脚本。

该脚本的功能是：
1. 从指定的JSON文件中加载四点格式（LT, RT, LB, RB）的焊缝扫描数据。
2. 支持两种不同的输入单位制（米/弧度 或 毫米/度）。
3. (新增功能) 对加载的数据进行高斯平滑处理，以消除噪声和抖动。
4. 生成一个清晰、可交互的3D图表，直观展示焊缝的几何形态，并能同时对比平滑前后的效果。
"""
import json
import numpy as np
import matplotlib.pyplot as plt
import os
from scipy.ndimage import gaussian_filter1d

# =========================================================================
# 1. 参数配置区域
# =========================================================================

# --- 文件路径 ---
# 输入文件名：指定包含原始四点扫描数据的文件。
INPUT_JSON_FILE = 'scan_data.json'

# --- 单位配置 ---
# 如果输入JSON文件中的单位是毫米(mm)和度(°)，请设为True。
# 如果单位是米(m)和弧度(rad)，请设为False。
INPUT_UNITS_ARE_MM_DEG = False

# --- 新增：平滑处理配置 ---
# 是否启用高斯平滑来减少数据抖动
ENABLE_SMOOTHING = True
# 高斯平滑的强度。值越大，平滑效果越强，但可能丢失细节。建议范围: 1.0-5.0
SMOOTHING_SIGMA = 2.0

# --- 可视化配置 ---
# 图像保存路径。如果设为None，则只显示不保存。
OUTPUT_3D_PLOT_FILE = "image/seam_visualization.png"


def load_weld_seam_data(file_path: str, units_are_mm_deg: bool) -> dict | None:
    """
    从指定的JSON文件加载并解析四点格式的焊缝扫描数据。
    此函数会确保输出的数据单位统一为毫米/度，以便于绘图。

    Args:
        file_path (str): 包含扫描数据的JSON文件路径。
        units_are_mm_deg (bool): 一个标志，指示输入文件中的单位。

    Returns:
        dict: 包含'LT', 'RT', 'LB', 'RB'四组扫描点的字典，单位为毫米/度。
              如果文件或数据有问题，则返回None。
    """
    try:
        with open(file_path, 'r', encoding='utf-8') as f:
            data = json.load(f)

        scan_list = data['pose']
        points_LT, points_RT, points_LB, points_RB = [], [], [], []

        for scan in scan_list:
            if len(scan) < 4: continue  # 跳过不完整的截面数据
            scan_dict = {point_data[6]: point_data[0:6] for point_data in scan}
            if all(key in scan_dict for key in ['LT', 'RT', 'LB', 'RB']):
                points_LT.append(scan_dict['LT'])
                points_RT.append(scan_dict['RT'])
                points_LB.append(scan_dict['LB'])
                points_RB.append(scan_dict['RB'])

        if not points_LT:
            print("错误：在文件中没有找到任何有效的四点截面数据。")
            return None

        # 如果输入单位是米/弧度，则转换为毫米/度
        if not units_are_mm_deg:
            print("检测到输入单位为(m, rad)，正在转换为(mm, deg)以进行可视化...")
            for point_group in [points_LT, points_RT, points_LB, points_RB]:
                for i in range(len(point_group)):
                    point_group[i][:3] = [coord * 1000 for coord in point_group[i][:3]]
                    point_group[i][3:] = np.rad2deg(point_group[i][3:]).tolist()

        return {
            'LT': np.array(points_LT),
            'RT': np.array(points_RT),
            'LB': np.array(points_LB),
            'RB': np.array(points_RB)
        }
    except FileNotFoundError:
        print(f"错误：找不到文件 {file_path}")
        return None
    except Exception as e:
        print(f"加载和解析数据时出错: {e}")
        return None


def smooth_seam_points(seam_points: dict, sigma: float) -> dict:
    """
    使用高斯滤波器对焊缝的四条角点轨迹进行平滑处理。
    平滑仅作用于位置坐标(x, y, z)，姿态数据保持不变。

    Args:
        seam_points (dict): 包含原始扫描点的字典。
        sigma (float): 高斯滤波器的标准差，控制平滑强度。

    Returns:
        dict: 包含平滑后扫描点的字典。
    """
    smoothed_points = {}
    for key in ['LT', 'RT', 'LB', 'RB']:
        original_path = seam_points[key]
        if len(original_path) < 3:  # 滤波至少需要几个点
            smoothed_points[key] = original_path.copy()
            continue

        # 对每个坐标轴(x, y, z)独立进行高斯滤波
        smoothed_path_coords = gaussian_filter1d(original_path[:, :3], sigma=sigma, axis=0)

        # 保持原始姿态数据不变，只替换坐标部分
        smoothed_full_path = original_path.copy()
        smoothed_full_path[:, :3] = smoothed_path_coords
        smoothed_points[key] = smoothed_full_path

    print(f"已对焊缝数据进行高斯平滑处理，Sigma值为 {sigma}。")
    return smoothed_points


def plot_weld_seam(seam_points: dict, original_points: dict = None, save_path: str = None):
    """
    对焊缝扫描数据进行高质量的3D可视化。
    (已更新，可同时显示平滑前后的数据以供对比)

    Args:
        seam_points (dict): 主要显示的扫描点数据（通常是平滑后的）。
        original_points (dict, optional): 原始的、未平滑的扫描点数据。
        save_path (str, optional): 图像保存路径。
    """
    points_LT_pos = seam_points['LT'][:, :3]
    points_RT_pos = seam_points['RT'][:, :3]
    points_LB_pos = seam_points['LB'][:, :3]
    points_RB_pos = seam_points['RB'][:, :3]

    plt.style.use('seaborn-v0_8-whitegrid')
    fig = plt.figure(figsize=(16, 12))
    ax = fig.add_subplot(111, projection='3d')

    # --- 绘制图形元素 ---

    # 如果提供了原始数据，则先绘制原始数据作为对比基准
    if original_points:
        orig_LT = original_points['LT'][:, :3]
        orig_RT = original_points['RT'][:, :3]
        orig_LB = original_points['LB'][:, :3]
        orig_RB = original_points['RB'][:, :3]
        ax.plot(orig_LT[:, 0], orig_LT[:, 1], orig_LT[:, 2], '--', color='lightgray', label='Original LT Path')
        ax.plot(orig_RT[:, 0], orig_RT[:, 1], orig_RT[:, 2], '--', color='lightgray', label='Original RT Path')
        ax.plot(orig_LB[:, 0], orig_LB[:, 1], orig_LB[:, 2], '--', color='lightgray', label='Original LB Path')
        ax.plot(orig_RB[:, 0], orig_RB[:, 1], orig_RB[:, 2], '--', color='lightgray', label='Original RB Path')
        title = '3D Visualization of Weld Seam (Smoothed vs. Original)'
    else:
        title = '3D Visualization of Weld Seam Scan Data'

    # 绘制每个截面的轮廓（使用主要数据）
    for i, (lt, rt, lb, rb) in enumerate(zip(points_LT_pos, points_RT_pos, points_LB_pos, points_RB_pos)):
        label = 'Weld Groove Outline' if i == 0 else ""
        ax.plot([lt[0], rt[0], rb[0], lb[0], lt[0]], [lt[1], rt[1], rb[1], lb[1], lt[1]],
                [lt[2], rt[2], rb[2], lb[2], lt[2]],
                '-', color='gray', alpha=0.6, linewidth=1, label=label)

    # 绘制连接四个角点的轨迹线（使用主要数据）
    ax.plot(points_LT_pos[:, 0], points_LT_pos[:, 1], points_LT_pos[:, 2], '-o', color='#1f77b4', markersize=4,
            label='Smoothed Left Top (LT) Path')
    ax.plot(points_RT_pos[:, 0], points_RT_pos[:, 1], points_RT_pos[:, 2], '-o', color='#ff7f0e', markersize=4,
            label='Smoothed Right Top (RT) Path')
    ax.plot(points_LB_pos[:, 0], points_LB_pos[:, 1], points_LB_pos[:, 2], '-s', color='#2ca02c', markersize=4,
            label='Smoothed Left Bottom (LB) Path')
    ax.plot(points_RB_pos[:, 0], points_RB_pos[:, 1], points_RB_pos[:, 2], '-s', color='#d62728', markersize=4,
            label='Smoothed Right Bottom (RB) Path')

    # --- 图表格式化 ---
    ax.set_xlabel('X Axis (mm)', fontweight='bold')
    ax.set_ylabel('Y Axis (mm)', fontweight='bold')
    ax.set_zlabel('Z Axis (mm)', fontweight='bold')
    ax.set_title(title, fontweight='bold', fontsize=16)
    ax.legend(fontsize=10)
    ax.grid(True)
    ax.view_init(elev=30, azim=-120)
    ax.autoscale_view()
    plt.tight_layout()

    if save_path:
        directory = os.path.dirname(save_path)
        if directory and not os.path.exists(directory):
            os.makedirs(directory, exist_ok=True)
        plt.savefig(save_path, dpi=300, bbox_inches='tight')
        print(f"3D焊缝图已保存至: {save_path}")

    print("正在显示交互式3D焊缝图 (可使用鼠标拖动旋转)...")
    plt.show()


def main():
    """主执行函数"""
    print("--- 开始执行焊缝数据可视化程序 ---")

    # 步骤 1: 加载焊缝数据
    seam_points = load_weld_seam_data(INPUT_JSON_FILE, units_are_mm_deg=INPUT_UNITS_ARE_MM_DEG)

    if seam_points:
        # 步骤 2: 如果启用平滑，则对数据进行处理
        if ENABLE_SMOOTHING:
            smoothed_points = smooth_seam_points(seam_points, sigma=SMOOTHING_SIGMA)
            # 将平滑后与平滑前的数据都传入绘图函数
            plot_weld_seam(smoothed_points, original_points=seam_points, save_path=OUTPUT_3D_PLOT_FILE)
        else:
            # 如果不启用，则只绘制原始数据
            plot_weld_seam(seam_points, save_path=OUTPUT_3D_PLOT_FILE)

    print("\n程序执行完毕。")


if __name__ == '__main__':
    main()

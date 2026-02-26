# src/visualizer.py

"""
可视化与验证模块。

此模块是项目的“眼睛”，提供高质量的可视化功能，用于分析和验证生成的
机器人焊接路径。它能够清晰地展示原始数据、平滑后数据、最终生成的摆动路径
以及关键工艺点（如停留点），并确保所有3D视图都保持真实的几何比例。
"""
import matplotlib.pyplot as plt
import numpy as np
import os


def plot_weld_path(seam_points: dict, weld_path_data: list, original_points: dict, base_path: np.ndarray,
                   fill_ratio: float, save_path: str = None):
    """
    对焊缝数据和生成的路径进行高质量的3D可视化，并能对比平滑前后的效果。
    该函数确保XYZ轴的比例尺一致，以忠实反映焊缝的实际几何形状。

    Args:
        seam_points (dict): 主要显示的扫描点数据（通常是平滑后的）。
        weld_path_data (list): 包含最终生成的摆动路径点对象的列表。
        original_points (dict, optional): 原始的、未平滑的扫描点数据，用于对比。
        base_path (np.ndarray): 摆动路径所围绕的3D基准中心线。
        fill_ratio (float): 当前的填充率参数。
        save_path (str, optional): 图像保存路径。如果为None，则只显示不保存。
    """
    if not seam_points:
        print("警告：焊缝数据为空，无法进行可视化。")
        return

    # --- 数据提取 ---
    points_LT_pos = seam_points['LT'][:, :3]
    points_RT_pos = seam_points['RT'][:, :3]
    points_LB_pos = seam_points['LB'][:, :3]
    points_RB_pos = seam_points['RB'][:, :3]

    if weld_path_data:
        all_poses = np.array([item['pose'] for item in weld_path_data])
        swing_path_pos = all_poses[:, :3]
        dwell_points_indices = [i for i, item in enumerate(weld_path_data) if item['dwell_time'] > 0]
        dwell_points_pos = swing_path_pos[dwell_points_indices]
    else:
        swing_path_pos, dwell_points_pos = None, None

    # --- 图表初始化 ---
    plt.style.use('seaborn-v0_8-whitegrid')
    fig = plt.figure(figsize=(16, 12))
    ax = fig.add_subplot(111, projection='3d')

    # --- 绘制图形元素 ---

    # 如果提供了原始数据，则先绘制原始数据（灰色虚线）作为对比基准
    if original_points:
        orig_LT = original_points['LT'][:, :3]
        orig_RT = original_points['RT'][:, :3]
        orig_LB = original_points['LB'][:, :3]
        orig_RB = original_points['RB'][:, :3]
        ax.plot(orig_LT[:, 0], orig_LT[:, 1], orig_LT[:, 2], ':', color='gray', alpha=0.8, label='Original Path')
        ax.plot(orig_RT[:, 0], orig_RT[:, 1], orig_RT[:, 2], ':', color='gray', alpha=0.8)
        ax.plot(orig_LB[:, 0], orig_LB[:, 1], orig_LB[:, 2], ':', color='gray', alpha=0.8)
        ax.plot(orig_RB[:, 0], orig_RB[:, 1], orig_RB[:, 2], ':', color='gray', alpha=0.8)
        title = '3D Visualization (Smoothed vs. Original)'
    else:
        title = '3D Visualization of Weld Seam Scan Data'

    # 绘制平滑后的四条角点轨迹线
    ax.plot(points_LT_pos[:, 0], points_LT_pos[:, 1], points_LT_pos[:, 2], '-o', color='#1f77b4', markersize=3,
            label='(Smoothed) LT Path')
    ax.plot(points_RT_pos[:, 0], points_RT_pos[:, 1], points_RT_pos[:, 2], '-o', color='#ff7f0e', markersize=3,
            label='(Smoothed) RT Path')
    ax.plot(points_LB_pos[:, 0], points_LB_pos[:, 1], points_LB_pos[:, 2], '-s', color='#2ca02c', markersize=3,
            label='(Smoothed) LB Path')
    ax.plot(points_RB_pos[:, 0], points_RB_pos[:, 1], points_RB_pos[:, 2], '-s', color='#d62728', markersize=3,
            label='(Smoothed) RB Path')

    # 绘制计算出的基准中心线
    if base_path is not None and base_path.size > 0:
        ax.plot(base_path[:, 0], base_path[:, 1], base_path[:, 2], '--', color='black', linewidth=1.5,
                label='Calculated Base Curve')

    # 绘制最终的摆动焊接路径
    if swing_path_pos is not None:
        ax.plot(swing_path_pos[:, 0], swing_path_pos[:, 1], swing_path_pos[:, 2], '-', color='#9467bd', linewidth=2.0,
                label='Final Weld Path')

    # 高亮显示停留点
    if dwell_points_pos is not None and dwell_points_pos.size > 0:
        ax.scatter(dwell_points_pos[:, 0], dwell_points_pos[:, 1], dwell_points_pos[:, 2],
                   c='red', s=50, marker='o', depthshade=True, label='Dwell Points', zorder=10)

    # --- 图表格式化 ---
    ax.set_xlabel('X Axis (mm)', fontweight='bold')
    ax.set_ylabel('Y Axis (mm)', fontweight='bold')
    ax.set_zlabel('Z Axis (mm)', fontweight='bold')
    ax.set_title(title, fontweight='bold', fontsize=16)
    ax.legend(fontsize=10)
    ax.grid(True)
    ax.view_init(elev=30, azim=-120)

    # 保证XYZ三个轴的比例尺一致，以忠实反映实际几何形状
    all_points = np.vstack([points_LT_pos, points_RT_pos, points_LB_pos, points_RB_pos])
    if swing_path_pos is not None:
        all_points = np.vstack([all_points, swing_path_pos])

    x_limits = [all_points[:, 0].min(), all_points[:, 0].max()]
    y_limits = [all_points[:, 1].min(), all_points[:, 1].max()]
    z_limits = [all_points[:, 2].min(), all_points[:, 2].max()]

    x_range = x_limits[1] - x_limits[0]
    y_range = y_limits[1] - y_limits[0]
    z_range = z_limits[1] - z_limits[0]

    # 找出最大范围，并以此为基准设置所有轴的显示范围
    max_range = max(x_range, y_range, z_range)

    x_mid = (x_limits[0] + x_limits[1]) / 2
    y_mid = (y_limits[0] + y_limits[1]) / 2
    z_mid = (z_limits[0] + z_limits[1]) / 2

    ax.set_xlim(x_mid - max_range / 2, x_mid + max_range / 2)
    ax.set_ylim(y_mid - max_range / 2, y_mid + max_range / 2)
    ax.set_zlim(z_mid - max_range / 2, z_mid + max_range / 2)

    plt.tight_layout()

    # --- 保存与显示 ---
    if save_path:
        directory = os.path.dirname(save_path)
        if directory and not os.path.exists(directory):
            os.makedirs(directory, exist_ok=True)
        plt.savefig(save_path, dpi=300, bbox_inches='tight')
        print(f"3D路径图已保存至: {save_path}")

    print("正在显示交互式3D图 (可使用鼠标拖动旋转)...")
    plt.show()


def plot_pose_interpolation(seam_points_b: np.ndarray, weld_path_data: list, save_path: str = None):
    """
    创建2D图表，以分析和验证姿态插值的平滑性和准确性。
    """
    if not weld_path_data:
        return

    original_euler = seam_points_b[:, 3:6]
    interpolated_euler = np.array([item['pose'] for item in weld_path_data])[:, 3:6]

    original_indices = np.linspace(0, len(interpolated_euler) - 1, len(original_euler))
    interpolated_indices = np.arange(len(interpolated_euler))

    fig, axes = plt.subplots(3, 1, figsize=(15, 12), sharex=True, tight_layout=True)
    fig.suptitle('Verification of Pose Interpolation (Euler Angles)', fontsize=16, fontweight='bold')
    angle_names = ['Roll (Rx)', 'Pitch (Ry)', 'Yaw (Rz)']
    colors = ['#d62728', '#2ca02c', '#1f77b4']

    for i in range(3):
        ax = axes[i]
        ax.plot(original_indices, original_euler[:, i], 'o--', color=colors[i],
                label='Original Keyframe Poses (Virtual B)')
        ax.plot(interpolated_indices, interpolated_euler[:, i], '-', color=colors[i], alpha=0.7,
                label='Interpolated Pose Curve')
        ax.set_title(angle_names[i], fontsize=12)
        ax.set_ylabel('Angle (degrees)')
        ax.legend()
        ax.grid(True)

    axes[-1].set_xlabel('Point Index along Path')

    if save_path:
        plt.savefig(save_path, dpi=300, bbox_inches='tight')
        print(f"姿态分析图已保存至: {save_path}")

    print("正在显示2D姿态分析图...")
    plt.show()

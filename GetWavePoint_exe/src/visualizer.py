# src/visualizer.py

"""
可视化与验证模块。

此模块提供高质量的、信息丰富的可视化功能，用于直观地分析和验证
生成的机器人焊接路径。它能够清晰地展示原始数据、中间过程和最终结果。
"""
import matplotlib.pyplot as plt
import numpy as np
import os
import sys


from matplotlib.figure import Figure

# 新增：欧拉角转旋转矩阵（ZYX顺序，角度制）
# 修正：欧拉角转旋转矩阵（ZYX顺序，弧度制输入）
def euler_to_rotation_matrix(rx, ry, rz):
    """将欧拉角(Rx, Ry, Rz)转换为旋转矩阵
    假设旋转顺序为Z->Y->X，角度单位为弧度
    """
    # 直接使用rx, ry, rz（已为弧度制）
    Rz = np.array([[np.cos(rz), -np.sin(rz), 0],
                   [np.sin(rz), np.cos(rz), 0],
                   [0, 0, 1]])
    
    Ry = np.array([[np.cos(ry), 0, np.sin(ry)],
                   [0, 1, 0],
                   [-np.sin(ry), 0, np.cos(ry)]])
    
    Rx = np.array([[1, 0, 0],
                   [0, np.cos(rx), -np.sin(rx)],
                   [0, np.sin(rx), np.cos(rx)]])
    
    # 组合旋转矩阵 (Z->Y->X顺序)
    R = Rz @ Ry @ Rx
    return R

def plot_weld_path(seam_points: dict, swing_path: np.ndarray, base_path: np.ndarray, fill_ratio: float,
                   save_path: str = None):
    """
    使用matplotlib对四点焊缝数据和生成的路径进行高质量的3D可视化。

    此函数专注于清晰地展示原始焊缝的几何形状、计算出的路径基准线以及
    最终生成的摆动焊接路径在三维空间中的位置关系。

    Args:
        seam_points (dict): 包含原始'LT', 'RT', 'LB', 'RB'扫描点的6D位姿字典。
        swing_path (np.ndarray): 最终生成的3D摆动焊接路径的位置部分 (N, 3)。
        base_path (np.ndarray): 摆动路径所围绕的3D基准中心线。
        fill_ratio (float): 当前的填充率参数，用于在图表标题中显示。
        save_path (str, optional): 图像保存路径。如果提供，则将图表保存到文件。
    """
    # 从6D位姿数据中提取出3D位置信息用于绘图。
    points_LT_pos = seam_points['LT'][:, :3] * 1000
    points_RT_pos = seam_points['RT'][:, :3] * 1000
    points_LB_pos = seam_points['LB'][:, :3] * 1000
    points_RB_pos = seam_points['RB'][:, :3] * 1000

    # 使用一个视觉效果更佳的绘图风格。
    plt.style.use('default')
    # 创建一个较大尺寸的画布，以容纳复杂的3D图形和图例。
    fig = plt.figure(figsize=(16, 12))
    ax = fig.add_subplot(111, projection='3d')

    # --- 绘制图形元素 ---

    # 1. 绘制梯形/四边形焊缝的几何轮廓，作为视觉背景参考。
    for i, (lt, rt, lb, rb) in enumerate(zip(points_LT_pos, points_RT_pos, points_LB_pos, points_RB_pos)):
        # 为了避免图例重复，只在第一次循环时添加标签。
        label = 'Weld Groove Outline' if i == 0 else ""
        # 连接四个角点形成一个闭合的四边形，以表示焊缝的横截面。
        ax.plot([lt[0], rt[0], rb[0], lb[0], lt[0]],
                [lt[1], rt[1], rb[1], lb[1], lt[1]],
                [lt[2], rt[2], rb[2], lb[2], lt[2]],
                '--', color='lightgray', alpha=0.7, label=label)

    # 2. 绘制原始的、离散的四组扫描数据点。
    ax.plot(points_LT_pos[:, 0], points_LT_pos[:, 1], points_LT_pos[:, 2], 'v', color='#1f77b4', markersize=4, label='Left Top (LT)')
    ax.plot(points_RT_pos[:, 0], points_RT_pos[:, 1], points_RT_pos[:, 2], '^', color='#ff7f0e', markersize=4, label='Right Top (RT)')
    ax.plot(points_LB_pos[:, 0], points_LB_pos[:, 1], points_LB_pos[:, 2], 's', color='#2ca02c', markersize=4, label='Left Bottom (LB)')
    ax.plot(points_RB_pos[:, 0], points_RB_pos[:, 1], points_RB_pos[:, 2], 's', color='#d62728', markersize=4, label='Right Bottom (RB)')

    # 3. 绘制算法计算出的摆动基准中心线。
    if base_path.size > 0:
        ax.plot(base_path[:, 0], base_path[:, 1], base_path[:, 2], '--', color='black', linewidth=1.5, label='Calculated Base Curve')

    # 4. 绘制最终的焊接路径，这是最重要的输出。
    ax.plot(swing_path[:, 0], swing_path[:, 1], swing_path[:, 2], '-', color='#9467bd', linewidth=2.0, label='Final Weld Path')

    # --- 图表格式化 ---
    ax.set_xlabel('X Axis (mm)', fontweight='bold')
    ax.set_ylabel('Y Axis (mm)', fontweight='bold')
    ax.set_zlabel('Z Axis (mm)', fontweight='bold')
    ax.set_title(f'Weld Path Visualization (Fill Ratio: {fill_ratio:.2f})', fontweight='bold', fontsize=16)

    # 显示图例并设置一个更优的初始观察视角。
    ax.legend(fontsize=12)
    ax.grid(True)
    ax.view_init(elev=25, azim=-110) # 设置一个适合观察复杂曲线的初始视角

    # --- 保存和显示 ---
    if save_path:
        try:
            # 确保保存目录存在。
            directory = os.path.dirname(save_path)
            if directory:
                os.makedirs(directory, exist_ok=True)
            # 保存高分辨率图像。
            plt.savefig(save_path, dpi=300, bbox_inches='tight')
            print(f"3D路径图已保存至: {save_path}")
        except Exception as e:
            print(f"3D路径图保存失败: {e}")

    print("正在显示交互式3D路径图 (可使用鼠标拖动旋转)...")
    # 显示交互式窗口，用户可以自由旋转和缩放。
    plt.show()


def plot_smoothing_comparison(original_seam_points: dict, smoothed_seam_points: dict, save_path: str = None):
    """
    可视化平滑处理前后的对比效果。
    
    Args:
        original_seam_points (dict): 原始焊缝数据。
        smoothed_seam_points (dict): 平滑后的焊缝数据。
        save_path (str, optional): 图像保存路径。
    """
    # 从6D位姿数据中提取出3D位置信息用于绘图。
    orig_LT_pos = original_seam_points['LT'][:, :3] * 1000
    orig_RT_pos = original_seam_points['RT'][:, :3] * 1000
    orig_LB_pos = original_seam_points['LB'][:, :3] * 1000
    orig_RB_pos = original_seam_points['RB'][:, :3] * 1000
    
    smooth_LT_pos = smoothed_seam_points['LT'][:, :3] * 1000
    smooth_RT_pos = smoothed_seam_points['RT'][:, :3] * 1000
    smooth_LB_pos = smoothed_seam_points['LB'][:, :3] * 1000
    smooth_RB_pos = smoothed_seam_points['RB'][:, :3] * 1000

    # 创建子图
    fig, (ax1, ax2) = plt.subplots(1, 2, figsize=(20, 10), subplot_kw={'projection': '3d'})
    
    # 设置绘图风格
    plt.style.use('default')

    # --- 左侧子图：原始数据 ---
    ax1.set_title('Original Weld Seam Data', fontweight='bold', fontsize=14)
    
    # 绘制原始数据的顶部中心线
    orig_top_centers = (orig_LT_pos + orig_RT_pos) / 2.0
    ax1.plot(orig_top_centers[:, 0], orig_top_centers[:, 1], orig_top_centers[:, 2], 
             'o-', color='red', linewidth=2, markersize=6, label='Top Center Line')
    
    # 绘制原始数据的底部中心线
    orig_bottom_centers = (orig_LB_pos + orig_RB_pos) / 2.0
    ax1.plot(orig_bottom_centers[:, 0], orig_bottom_centers[:, 1], orig_bottom_centers[:, 2], 
             's-', color='blue', linewidth=2, markersize=6, label='Bottom Center Line')
    
    # 绘制原始扫描点
    ax1.plot(orig_LT_pos[:, 0], orig_LT_pos[:, 1], orig_LT_pos[:, 2], 'v', color='#1f77b4', markersize=4, alpha=0.7, label='LT')
    ax1.plot(orig_RT_pos[:, 0], orig_RT_pos[:, 1], orig_RT_pos[:, 2], '^', color='#ff7f0e', markersize=4, alpha=0.7, label='RT')
    ax1.plot(orig_LB_pos[:, 0], orig_LB_pos[:, 1], orig_LB_pos[:, 2], 's', color='#2ca02c', markersize=4, alpha=0.7, label='LB')
    ax1.plot(orig_RB_pos[:, 0], orig_RB_pos[:, 1], orig_RB_pos[:, 2], 's', color='#d62728', markersize=4, alpha=0.7, label='RB')
    
    ax1.set_xlabel('X Axis (mm)', fontweight='bold')
    ax1.set_ylabel('Y Axis (mm)', fontweight='bold')
    ax1.set_zlabel('Z Axis (mm)', fontweight='bold')
    ax1.legend(fontsize=10)
    ax1.grid(True)
    ax1.view_init(elev=25, azim=-110)

    # --- 右侧子图：平滑后数据 ---
    ax2.set_title('Smoothed Weld Seam Data with Tool Orientation', fontweight='bold', fontsize=14)
    
    # 绘制平滑后数据的顶部中心线
    smooth_top_centers = (smooth_LT_pos + smooth_RT_pos) / 2.0
    ax2.plot(smooth_top_centers[:, 0], smooth_top_centers[:, 1], smooth_top_centers[:, 2], 
             'o-', color='red', linewidth=2, markersize=6, label='Top Center Line')
    
    # 新增：绘制焊枪末端坐标轴
    arrow_length = 5  # 坐标轴箭头长度(mm)
    # 获取姿态数据 (Rx, Ry, Rz)
    smooth_LT_pose = smoothed_seam_points['LT'][:, 3:6]
    
    for i in range(len(smooth_top_centers)):
        # 计算LT和RT的中点
        mid_point = smooth_top_centers[i]
        # 获取当前帧的欧拉角
        rx, ry, rz = smooth_LT_pose[i]
        
        # 计算旋转矩阵
        R = euler_to_rotation_matrix(rx, ry, rz)
        
        # 提取三个坐标轴方向向量
        x_axis = R[:, 0] * arrow_length
        y_axis = R[:, 1] * arrow_length
        z_axis = R[:, 2] * arrow_length
        
        # 绘制坐标轴箭头（只在第一帧添加图例标签）
        ax2.quiver(mid_point[0], mid_point[1], mid_point[2],
                   x_axis[0], x_axis[1], x_axis[2],
                   color='red', linewidth=1.5, label='X-axis' if i == 0 else "")
        
        ax2.quiver(mid_point[0], mid_point[1], mid_point[2],
                   y_axis[0], y_axis[1], y_axis[2],
                   color='green', linewidth=1.5, label='Y-axis' if i == 0 else "")
        
        ax2.quiver(mid_point[0], mid_point[1], mid_point[2],
                   z_axis[0], z_axis[1], z_axis[2],
                   color='blue', linewidth=1.5, label='Z-axis' if i == 0 else "")
    
    # 绘制平滑后数据的底部中心线
    smooth_bottom_centers = (smooth_LB_pos + smooth_RB_pos) / 2.0
    ax2.plot(smooth_bottom_centers[:, 0], smooth_bottom_centers[:, 1], smooth_bottom_centers[:, 2], 
             's-', color='blue', linewidth=2, markersize=6, label='Bottom Center Line')
    
    # 绘制平滑后扫描点
    ax2.plot(smooth_LT_pos[:, 0], smooth_LT_pos[:, 1], smooth_LT_pos[:, 2], 'v', color='#1f77b4', markersize=4, alpha=0.7, label='LT')
    ax2.plot(smooth_RT_pos[:, 0], smooth_RT_pos[:, 1], smooth_RT_pos[:, 2], '^', color='#ff7f0e', markersize=4, alpha=0.7, label='RT')
    ax2.plot(smooth_LB_pos[:, 0], smooth_LB_pos[:, 1], smooth_LB_pos[:, 2], 's', color='#2ca02c', markersize=4, alpha=0.7, label='LB')
    ax2.plot(smooth_RB_pos[:, 0], smooth_RB_pos[:, 1], smooth_RB_pos[:, 2], 's', color='#d62728', markersize=4, alpha=0.7, label='RB')
    
    ax2.set_xlabel('X Axis (mm)', fontweight='bold')
    ax2.set_ylabel('Y Axis (mm)', fontweight='bold')
    ax2.set_zlabel('Z Axis (mm)', fontweight='bold')
    ax2.legend(fontsize=10)
    ax2.grid(True)
    ax2.view_init(elev=25, azim=-110)

    # 调整子图间距
    plt.tight_layout()

    # --- 保存和显示 ---
    if save_path:
        try:
            # 确保保存目录存在。
            directory = os.path.dirname(save_path)
            if directory:
                os.makedirs(directory, exist_ok=True)
            # 保存高分辨率图像。
            plt.savefig(save_path, dpi=300, bbox_inches='tight')
            print(f"平滑对比图已保存至: {save_path}")
        except Exception as e:
            print(f"平滑对比图保存失败: {e}")

    print("正在显示平滑处理对比图...")
    plt.show()


def plot_pose_interpolation(seam_points_b: np.ndarray, swing_path_with_pose: np.ndarray, save_path: str = None):
    """
    绘制姿态插值验证图，用于验证生成的路径中姿态的平滑性。

    Args:
        seam_points_b (np.ndarray): 虚拟底部中心关键帧，形状 (K, 6)。
        swing_path_with_pose (np.ndarray): 最终生成的摆动路径位姿点云，形状 (N, 6)。
        save_path (str, optional): 图像保存路径。如果提供，则将图表保存到文件。
    """
    # 创建一个包含两个子图的图表，用于分别显示位置和姿态信息。
    fig, (ax1, ax2) = plt.subplots(2, 1, figsize=(16, 12))

    # --- 子图1：位置插值验证 ---
    # 提取虚拟B点的位置信息。
    virtual_b_positions = seam_points_b[:, :3]
    # 提取摆动路径的位置信息。
    swing_path_positions = swing_path_with_pose[:, :3]

    # 绘制虚拟B点的位置。
    ax1.plot(virtual_b_positions[:, 0], virtual_b_positions[:, 1], 'ro-', markersize=8, linewidth=2, label='Virtual B Points (Keyframes)')
    # 绘制摆动路径的位置。
    ax1.plot(swing_path_positions[:, 0], swing_path_positions[:, 1], 'b-', linewidth=1, alpha=0.7, label='Swing Path (Interpolated)')

    ax1.set_xlabel('X Position (mm)', fontweight='bold')
    ax1.set_ylabel('Y Position (mm)', fontweight='bold')
    ax1.set_title('Position Interpolation Verification', fontweight='bold', fontsize=14)
    ax1.legend(fontsize=12)
    ax1.grid(True, alpha=0.3)
    ax1.axis('equal')

    # --- 子图2：姿态插值验证 ---
    # 提取虚拟B点的姿态信息（欧拉角）。
    virtual_b_euler = seam_points_b[:, 3:6]
    # 提取摆动路径的姿态信息（欧拉角）。
    swing_path_euler = swing_path_with_pose[:, 3:6]

    # 创建路径长度数组，用于X轴。
    path_lengths = np.linspace(0, 100, len(swing_path_euler))
    keyframe_lengths = np.linspace(0, 100, len(virtual_b_euler))

    # 绘制三个欧拉角分量。
    ax2.plot(path_lengths, swing_path_euler[:, 0], 'b-', linewidth=2, label='Swing Path RX (Interpolated)', alpha=0.8)
    ax2.plot(path_lengths, swing_path_euler[:, 1], 'g-', linewidth=2, label='Swing Path RY (Interpolated)', alpha=0.8)
    ax2.plot(path_lengths, swing_path_euler[:, 2], 'r-', linewidth=2, label='Swing Path RZ (Interpolated)', alpha=0.8)

    # 绘制关键帧的姿态点。
    ax2.plot(keyframe_lengths, virtual_b_euler[:, 0], 'bo', markersize=8, label='Virtual B RX (Keyframes)')
    ax2.plot(keyframe_lengths, virtual_b_euler[:, 1], 'go', markersize=8, label='Virtual B RY (Keyframes)')
    ax2.plot(keyframe_lengths, virtual_b_euler[:, 2], 'ro', markersize=8, label='Virtual B RZ (Keyframes)')

    ax2.set_xlabel('Path Length (%)', fontweight='bold')
    ax2.set_ylabel('Euler Angles (degrees)', fontweight='bold')
    ax2.set_title('Pose Interpolation Verification', fontweight='bold', fontsize=14)
    ax2.legend(fontsize=10, loc='upper right')
    ax2.grid(True, alpha=0.3)

    # 调整子图间距。
    plt.tight_layout()

    # --- 保存和显示 ---
    if save_path:
        try:
            # 确保保存目录存在。
            directory = os.path.dirname(save_path)
            if directory:
                os.makedirs(directory, exist_ok=True)
            # 保存高分辨率图像。
            plt.savefig(save_path, dpi=300, bbox_inches='tight')
            print(f"姿态插值验证图已保存至: {save_path}")
        except Exception as e:
            print(f"姿态插值验证图保存失败: {e}")

    print("正在显示姿态插值验证图...")
    plt.show()


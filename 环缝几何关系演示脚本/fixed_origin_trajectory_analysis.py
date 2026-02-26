import numpy as np
import matplotlib.pyplot as plt
from matplotlib.animation import FuncAnimation
from matplotlib.patches import Circle
import math

# 设置中文字体
plt.rcParams["font.family"] = ["SimHei", "WenQuanYi Micro Hei", "Heiti TC"]
plt.rcParams['axes.unicode_minus'] = False  # 解决负号显示问题

# === 参数设置 ===
# 卡盘和机械臂参数
chuck_radius = 385  # 卡盘半径（mm）
pipe_diameter = 219  # 管道直径（mm）
pipe_radius = pipe_diameter / 2  # 管道半径（mm）

# 位置参数
x_offset = 240  # 焊缝位置在世界坐标系x轴方向距离卡盘平面的偏移（mm）

# 转动参数
update_interval = 5  # 每转多少度更新一次安装信息（度）

# 模拟参数
total_angle = 360  # 总模拟角度（度）
step_angle = 1  # 步长角度（度）
angles = np.arange(0, total_angle, step_angle)  # 角度数组

# === 计算函数 ===
def calculate_world_position(chuck_angle_deg, install_angle_deg):
    """计算给定卡盘角度和安装角度下，焊缝扫描点在世界坐标系中的位置"""
    # 转换为弧度
    chuck_angle_rad = np.radians(chuck_angle_deg)
    install_angle_rad = np.radians(install_angle_deg)
    
    # 计算机械臂底部中心在世界坐标系中的位置
    arm_base_x = 0
    arm_base_y = chuck_radius * np.cos(chuck_angle_rad)
    arm_base_z = chuck_radius * np.sin(chuck_angle_rad)
    
    # 在机械臂基坐标系中，焊缝扫描点的位置是固定的
    # 基坐标系原点在机械臂底部中心
    # 假设焊缝位于距离机械臂底部中心一定距离处
    # 由于管道与卡盘同心，我们需要计算这个固定相对位置
    relative_x = x_offset  # X方向相对偏移
    relative_y = -pipe_radius  # Y方向相对偏移（指向卡盘中心）
    relative_z = 0  # Z方向相对偏移
    
    # 考虑安装信息（基坐标系绕X轴旋转install_angle_deg）
    # 应用旋转变换将相对位置转换为世界坐标系
    cos_angle = np.cos(install_angle_rad)
    sin_angle = np.sin(install_angle_rad)
    
    # 旋转变换矩阵（绕X轴）
    world_x = arm_base_x + relative_x
    world_y = arm_base_y + relative_y * cos_angle - relative_z * sin_angle
    world_z = arm_base_z + relative_y * sin_angle + relative_z * cos_angle
    
    return world_x, world_y, world_z

# === 计算所有角度下的焊缝扫描位置 ===
scan_points_x = []
scan_points_y = []
scan_points_z = []
install_angles = []
scan_positions = []  # 记录实际扫描点位置

for angle in angles:
    # 确定当前区间的安装角度（每update_interval度更新一次）
    interval_index = int(np.floor(angle / update_interval))
    install_angle = interval_index * update_interval
    
    install_angles.append(install_angle)
    
    # 计算焊缝扫描位置
    x, y, z = calculate_world_position(angle, install_angle)
    scan_points_x.append(x)
    scan_points_y.append(y)
    scan_points_z.append(z)
    
    # 记录每个区间的扫描点（仅第一个点）
    if angle % update_interval < 0.1:  # 近似判断区间起点
        scan_positions.append((angle, x, y, z))

# === 计算理想情况下焊缝在世界坐标系中的位置 ===
ideal_x = []
ideal_y = []
ideal_z = []
for angle in angles:
    angle_rad = np.radians(angle)
    ideal_x.append(x_offset)  # 固定在x_offset位置
    ideal_y.append(pipe_radius * np.cos(angle_rad))  # 理想Y坐标
    ideal_z.append(pipe_radius * np.sin(angle_rad))  # 理想Z坐标

# === 创建图形 ===
fig = plt.figure(figsize=(18, 12))

# 1. 3D视图
ax1 = fig.add_subplot(221, projection='3d')
ax1.plot(scan_points_x, scan_points_y, scan_points_z, 'b-', alpha=0.7, label='实际焊缝轨迹')
ax1.plot(ideal_x, ideal_y, ideal_z, 'r--', alpha=0.7, label='理想焊缝轨迹')

# 标记扫描点
scan_angles = [p[0] for p in scan_positions]
scan_x = [p[1] for p in scan_positions]
scan_y = [p[2] for p in scan_positions]
scan_z = [p[3] for p in scan_positions]
ax1.scatter(scan_x, scan_y, scan_z, c='g', marker='o', s=50, label='扫描点')

ax1.set_xlabel('X轴 (mm)')
ax1.set_ylabel('Y轴 (mm)')
ax1.set_zlabel('Z轴 (mm)')
ax1.set_title('世界坐标系下的焊缝轨迹 (3D视图)')
ax1.legend()
ax1.grid(True, alpha=0.3)

# 2. Y-Z平面投影
ax2 = fig.add_subplot(222)
ax2.plot(scan_points_y, scan_points_z, 'b-', alpha=0.7, label='实际焊缝轨迹')
ax2.plot(ideal_y, ideal_z, 'r--', alpha=0.7, label='理想焊缝轨迹')
ax2.scatter(scan_y, scan_z, c='g', marker='o', s=50, label='扫描点')

# 添加管道参考圆
pipe_circle = Circle((0, 0), pipe_radius, fill=False, color='k', linestyle='--', alpha=0.5, label='管道边缘')
ax2.add_patch(pipe_circle)

ax2.set_aspect('equal')
ax2.set_xlabel('Y轴 (mm)')
ax2.set_ylabel('Z轴 (mm)')
ax2.set_title('Y-Z平面投影')
ax2.legend()
ax2.grid(True, alpha=0.3)

# 3. 轨迹偏差分析
ax3 = fig.add_subplot(223)

# 计算偏差
position_deviation = np.sqrt(
    np.array(scan_points_y) **2 + np.array(scan_points_z)** 2
) - pipe_radius

ax3.plot(angles, position_deviation, 'b-', alpha=0.7, label='径向偏差')
ax3.axhline(y=0, color='k', linestyle='-', alpha=0.3)

# 标记安装信息更新位置
for angle in range(0, total_angle + 1, update_interval):
    ax3.axvline(x=angle, color='gray', linestyle='--', alpha=0.3)

ax3.set_xlabel('卡盘转动角度 (度)')
ax3.set_ylabel('径向偏差 (mm)')
ax3.set_title('焊缝轨迹径向偏差分析')
ax3.legend()
ax3.grid(True, alpha=0.3)

# 4. 安装角度变化图
ax4 = fig.add_subplot(224)
ax4.plot(angles, install_angles, 'm-', alpha=0.7, label='安装角度')

# 标记安装信息更新位置
for angle in range(0, total_angle + 1, update_interval):
    ax4.axvline(x=angle, color='gray', linestyle='--', alpha=0.3)

ax4.set_xlabel('卡盘转动角度 (度)')
ax4.set_ylabel('安装角度 (度)')
ax4.set_title('安装角度随卡盘转动的变化')
ax4.legend()
ax4.grid(True, alpha=0.3)

plt.tight_layout()
plt.subplots_adjust(top=0.92)
plt.suptitle('基坐标系原点固定时的焊缝轨迹分析\n(每5°更新安装信息，每个区间仅扫描第一个点)', fontsize=16)

# === 创建动画展示动态过程 ===
fig2, (ax_yz, ax_deviation) = plt.subplots(1, 2, figsize=(16, 8))
fig2.subplots_adjust(wspace=0.3)

# Y-Z平面动画视图
ax_yz.set_aspect('equal')
ax_yz.set_xlim(-pipe_radius*1.5, pipe_radius*1.5)
ax_yz.set_ylim(-pipe_radius*1.5, pipe_radius*1.5)
ax_yz.set_xlabel('Y轴 (mm)')
ax_yz.set_ylabel('Z轴 (mm)')
ax_yz.set_title('Y-Z平面焊缝轨迹动态展示')
ax_yz.grid(True, alpha=0.3)

# 添加参考圆
pipe_circle_ani = Circle((0, 0), pipe_radius, fill=False, color='black', linestyle='--', alpha=0.5)
ax_yz.add_patch(pipe_circle_ani)

# 轨迹线和点
path_line, = ax_yz.plot([], [], 'b-', alpha=0.7, label='已执行轨迹')
current_point, = ax_yz.plot([], [], 'bo', markersize=8, label='当前位置')
scan_point_markers, = ax_yz.plot([], [], 'go', markersize=6, label='扫描点')

# 偏差分析视图
ax_deviation.set_xlim(0, total_angle)
max_deviation = max(abs(np.min(position_deviation)), abs(np.max(position_deviation))) * 1.2
ax_deviation.set_ylim(-max_deviation, max_deviation)
ax_deviation.set_xlabel('卡盘转动角度 (度)')
ax_deviation.set_ylabel('径向偏差 (mm)')
ax_deviation.set_title('焊缝轨迹径向偏差')
ax_deviation.grid(True, alpha=0.3)
ax_deviation.axhline(y=0, color='black', linestyle='-', alpha=0.3)

# 初始化函数
paths_x = []
paths_y = []
paths_z = []
deviation_line, = ax_deviation.plot([], [], 'r-', alpha=0.7)

# 添加图例
ax_yz.legend(loc='upper right')

# 文本信息
info_text = ax_yz.text(-pipe_radius*1.4, pipe_radius*1.4, '', fontsize=10, color='black')

# 初始化动画函数
def init():
    path_line.set_data([], [])
    current_point.set_data([], [])
    scan_point_markers.set_data(scan_y, scan_z)
    deviation_line.set_data([], [])
    return [path_line, current_point, scan_point_markers, deviation_line]

# 更新动画函数
def update(frame):
    if frame >= len(angles):
        return [path_line, current_point, scan_point_markers, deviation_line]
    
    angle = angles[frame]
    install_angle = install_angles[frame]
    
    # 更新轨迹
    paths_x.append(scan_points_x[frame])
    paths_y.append(scan_points_y[frame])
    paths_z.append(scan_points_z[frame])
    
    # 更新Y-Z平面视图
    path_line.set_data(paths_y, paths_z)
    current_point.set_data([scan_points_y[frame]], [scan_points_z[frame]])
    
    # 更新偏差分析
    deviation_line.set_data(angles[:frame+1], position_deviation[:frame+1])
    
    # 更新文本信息
    current_dev = position_deviation[frame] if frame < len(position_deviation) else 0
    info_text.set_text(f'卡盘角度: {angle:.1f}°\n安装角度: {install_angle:.1f}°\n径向偏差: {current_dev:.3f}mm')
    
    return [path_line, current_point, scan_point_markers, deviation_line, info_text]

# 创建动画
ani = FuncAnimation(
    fig2, update, init_func=init, frames=len(angles), interval=50, blit=True, repeat=True
)

plt.suptitle('基坐标系原点固定时的焊缝轨迹动态分析', fontsize=14)
plt.tight_layout()
plt.subplots_adjust(top=0.92)

# 显示图形
plt.show()

# 可选：保存动画为GIF
# ani.save('fixed_origin_trajectory_analysis.gif', writer='pillow', fps=30)
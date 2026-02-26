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
rotation_interval = 30  # 每转多少度确认一次安装信息（度）

# 模拟参数
total_angle = 360  # 总模拟角度（度）
step_angle = 1  # 步长角度（度）
angles = np.arange(0, total_angle, step_angle)  # 角度数组

# === 计算函数 ===
def calculate_world_position(chuck_angle_deg):
    """计算给定卡盘角度下，焊缝扫描点在世界坐标系中的位置"""
    # 转换为弧度
    chuck_angle_rad = np.radians(chuck_angle_deg)
    
    # 计算机械臂底部中心在世界坐标系中的位置
    # 卡盘中心在原点，机械臂底部中心位于卡盘边缘
    arm_base_x = 0
    arm_base_y = chuck_radius * np.cos(chuck_angle_rad)
    arm_base_z = chuck_radius * np.sin(chuck_angle_rad)
    
    # 在机械臂基坐标系中，焊缝扫描点的位置是固定的
    # 由于机械臂安装在卡盘上，且焊缝与卡盘同心，焊缝扫描点相对于机械臂基坐标系原点的位置应该固定
    # 这里计算这个固定相对位置
    # 假设机械臂基坐标系的Y轴指向卡盘中心
    # 焊缝位于距离卡盘平面x_offset处，且与卡盘同心
    relative_y = -pipe_radius  # 相对于机械臂基坐标系Y轴负方向（指向卡盘中心）
    relative_x = x_offset  # 相对于机械臂基坐标系X轴正方向
    relative_z = 0  # 相对于机械臂基坐标系Z轴方向（假设在YZ平面内）
    
    # 由于机械臂基坐标系与机械臂一起绕世界坐标系X轴旋转了chuck_angle_deg
    # 需要将相对位置转换为世界坐标系
    # 旋转矩阵：绕X轴旋转的变换矩阵
    cos_angle = np.cos(chuck_angle_rad)
    sin_angle = np.sin(chuck_angle_rad)
    
    # 应用旋转变换
    world_x = arm_base_x + relative_x
    world_y = arm_base_y + relative_y * cos_angle - relative_z * sin_angle
    world_z = arm_base_z + relative_y * sin_angle + relative_z * cos_angle
    
    return world_x, world_y, world_z

# === 计算所有角度下的焊缝扫描位置 ===
scan_points_x = []
scan_points_y = []
scan_points_z = []

for angle in angles:
    # 计算焊缝扫描位置
    x, y, z = calculate_world_position(angle)
    scan_points_x.append(x)
    scan_points_y.append(y)
    scan_points_z.append(z)

# === 创建图形 ===
fig = plt.figure(figsize=(18, 12))

# 1. 3D视图
ax1 = fig.add_subplot(221, projection='3d')
ax1.plot(scan_points_x, scan_points_y, scan_points_z, 'b-', alpha=0.7, label='焊缝扫描轨迹')

# 添加卡盘边缘（在x=0平面）
chuck_angles = np.linspace(0, 2*np.pi, 100)
chuck_y = chuck_radius * np.cos(chuck_angles)
chuck_z = chuck_radius * np.sin(chuck_angles)
chuck_x = np.zeros_like(chuck_y)
ax1.plot(chuck_x, chuck_y, chuck_z, 'k--', alpha=0.5, label='卡盘边缘')

# 添加管道边缘（在x=x_offset平面）
pipe_angles = np.linspace(0, 2*np.pi, 100)
pipe_y = pipe_radius * np.cos(pipe_angles)
pipe_z = pipe_radius * np.sin(pipe_angles)
pipe_x = np.full_like(pipe_y, x_offset)
ax1.plot(pipe_x, pipe_y, pipe_z, 'g--', alpha=0.5, label='管道边缘')

ax1.set_xlabel('X轴 (mm)')
ax1.set_ylabel('Y轴 (mm)')
ax1.set_zlabel('Z轴 (mm)')
ax1.set_title('世界坐标系下的焊缝扫描轨迹 (3D视图)')
ax1.legend()
ax1.grid(True, alpha=0.3)

# 2. Y-Z平面投影
ax2 = fig.add_subplot(222)
ax2.plot(scan_points_y, scan_points_z, 'r-', alpha=0.7, label='焊缝扫描轨迹 (Y-Z平面)')

# 添加卡盘和管道参考圆
chuck_circle = Circle((0, 0), chuck_radius, fill=False, color='black', linestyle='--', alpha=0.5, label='卡盘边缘')
pipe_circle = Circle((0, 0), pipe_radius, fill=False, color='green', linestyle='--', alpha=0.5, label='管道边缘')
ax2.add_patch(chuck_circle)
ax2.add_patch(pipe_circle)

ax2.set_aspect('equal')
ax2.set_xlabel('Y轴 (mm)')
ax2.set_ylabel('Z轴 (mm)')
ax2.set_title('Y-Z平面投影')
ax2.legend()
ax2.grid(True, alpha=0.3)

# 3. X-Y平面投影
ax3 = fig.add_subplot(223)
ax3.plot(scan_points_x, scan_points_y, 'g-', alpha=0.7, label='焊缝扫描轨迹 (X-Y平面)')

# 添加管道在X-Y平面的投影线
ax3.axvline(x=x_offset, color='g', linestyle='--', alpha=0.5, label='管道中心线')
ax3.plot([0, x_offset], [0, 0], 'k--', alpha=0.5, label='中心连线')

ax3.set_xlabel('X轴 (mm)')
ax3.set_ylabel('Y轴 (mm)')
ax3.set_title('X-Y平面投影')
ax3.legend()
ax3.grid(True, alpha=0.3)

# 4. 焊缝位置与理想圆的偏差分析
ax4 = fig.add_subplot(224)

# 计算理想情况下焊缝在Y-Z平面的位置
ideal_y = []
ideal_z = []
for angle in angles:
    angle_rad = np.radians(angle)
    ideal_y.append(pipe_radius * np.cos(angle_rad))
    ideal_z.append(pipe_radius * np.sin(angle_rad))

# 计算偏差
y_deviation = np.array(scan_points_y) - np.array(ideal_y)
z_deviation = np.array(scan_points_z) - np.array(ideal_z)

ax4.plot(angles, y_deviation, 'b-', alpha=0.7, label='Y轴偏差')
ax4.plot(angles, z_deviation, 'g-', alpha=0.7, label='Z轴偏差')
ax4.axhline(y=0, color='black', linestyle='-', alpha=0.3)

ax4.set_xlabel('卡盘转动角度 (度)')
ax4.set_ylabel('偏差 (mm)')
ax4.set_title('焊缝位置与理想圆的偏差')
ax4.legend()
ax4.grid(True, alpha=0.3)

plt.tight_layout()
plt.subplots_adjust(top=0.92)
plt.suptitle('同心圆场景下机械臂焊缝扫描位置分析', fontsize=16)

# === 创建动画展示动态过程 ===
fig2, (ax_yz, ax_info) = plt.subplots(1, 2, figsize=(16, 8))
fig2.subplots_adjust(wspace=0.3)

# Y-Z平面动画视图
ax_yz.set_aspect('equal')
ax_yz.set_xlim(-chuck_radius*1.2, chuck_radius*1.2)
ax_yz.set_ylim(-chuck_radius*1.2, chuck_radius*1.2)
ax_yz.set_xlabel('Y轴 (mm)')
ax_yz.set_ylabel('Z轴 (mm)')
ax_yz.set_title('Y-Z平面焊缝扫描轨迹动态展示')
ax_yz.grid(True, alpha=0.3)

# 添加参考圆
chuck_circle_ani = Circle((0, 0), chuck_radius, fill=False, color='black', linestyle='--', alpha=0.5)
pipe_circle_ani = Circle((0, 0), pipe_radius, fill=False, color='green', linestyle='--', alpha=0.5)
ax_yz.add_patch(chuck_circle_ani)
ax_yz.add_patch(pipe_circle_ani)

# 轨迹线和点
path_line, = ax_yz.plot([], [], 'r-', alpha=0.7, label='已扫描轨迹')
current_point, = ax_yz.plot([], [], 'ro', markersize=8, label='当前扫描点')
arm_base_point, = ax_yz.plot([], [], 'bo', markersize=6, label='机械臂底部中心')

# 添加连线表示机械臂
arm_line, = ax_yz.plot([], [], 'b-', alpha=0.5)

# 信息显示视图
ax_info.set_xlim(0, total_angle)
ax_info.set_ylim(-chuck_radius*1.2, chuck_radius*1.2)
ax_info.set_xlabel('卡盘转动角度 (度)')
ax_info.set_ylabel('位置坐标 (mm)')
ax_info.set_title('焊缝位置随卡盘转动的变化')
ax_info.grid(True, alpha=0.3)

# 初始化函数
paths_x = []
paths_y = []
paths_z = []
info_line_y, = ax_info.plot([], [], 'b-', alpha=0.7, label='Y坐标')
info_line_z, = ax_info.plot([], [], 'g-', alpha=0.7, label='Z坐标')

# 添加图例
ax_yz.legend(loc='upper right')
ax_info.legend(loc='upper right')

# 文本信息
info_text = ax_yz.text(-chuck_radius*1.1, chuck_radius*1.1, '', fontsize=10, color='black')

# 初始化动画函数
def init():
    path_line.set_data([], [])
    current_point.set_data([], [])
    arm_base_point.set_data([], [])
    arm_line.set_data([], [])
    info_line_y.set_data([], [])
    info_line_z.set_data([], [])
    return [path_line, current_point, arm_base_point, arm_line, info_line_y, info_line_z]

# 更新动画函数
def update(frame):
    if frame >= len(angles):
        return [path_line, current_point, arm_base_point, arm_line, info_line_y, info_line_z]
    
    angle = angles[frame]
    
    # 更新轨迹
    paths_x.append(scan_points_x[frame])
    paths_y.append(scan_points_y[frame])
    paths_z.append(scan_points_z[frame])
    
    # 更新Y-Z平面视图
    path_line.set_data(paths_y, paths_z)
    current_point.set_data([scan_points_y[frame]], [scan_points_z[frame]])
    
    # 计算机械臂底部中心位置
    chuck_angle_rad = np.radians(angle)
    arm_base_y = chuck_radius * np.cos(chuck_angle_rad)
    arm_base_z = chuck_radius * np.sin(chuck_angle_rad)
    arm_base_point.set_data([arm_base_y], [arm_base_z])
    
    # 绘制机械臂连线（从底部中心到扫描点在Y-Z平面的投影）
    arm_line.set_data([arm_base_y, scan_points_y[frame]], [arm_base_z, scan_points_z[frame]])
    
    # 更新信息显示
    info_line_y.set_data(angles[:frame+1], scan_points_y[:frame+1])
    info_line_z.set_data(angles[:frame+1], scan_points_z[:frame+1])
    
    # 更新文本信息
    info_text.set_text(f'卡盘角度: {angle:.1f}°\n扫描位置: Y={scan_points_y[frame]:.1f}mm, Z={scan_points_z[frame]:.1f}mm')
    
    return [path_line, current_point, arm_base_point, arm_line, info_line_y, info_line_z, info_text]

# 创建动画
ani = FuncAnimation(
    fig2, update, init_func=init, frames=len(angles), interval=50, blit=True, repeat=True
)

plt.suptitle('同心圆场景下焊缝扫描位置动态分析', fontsize=14)
plt.tight_layout()
plt.subplots_adjust(top=0.92)

# 显示图形
plt.show()

# 可选：保存动画为GIF
# ani.save('concentric_weld_simulation.gif', writer='pillow', fps=30)
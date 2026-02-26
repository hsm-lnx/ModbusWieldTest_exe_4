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
fixed_base_rotation = 30  # 基坐标系固定绕x轴旋转角度（度）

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
    # 卡盘中心在原点，机械臂底部中心位于卡盘边缘
    arm_base_x = 0
    arm_base_y = chuck_radius * np.cos(chuck_angle_rad)
    arm_base_z = chuck_radius * np.sin(chuck_angle_rad)
    
    # 计算焊缝扫描点相对于机械臂底部中心的位置
    # 末端激光器在落后机械臂基轴90°的位置对准环缝
    # 假设机械臂底部中心到焊缝扫描点的距离固定为 L = sqrt(pipe_radius^2 + x_offset^2)
    L = np.sqrt(pipe_radius**2 + x_offset**2)
    
    # 在机械臂基坐标系中，焊缝扫描点的位置
    # 基坐标系各轴与世界坐标系平行时，激光器在落后基轴90°位置
    # 计算相对位置向量（基坐标系）
    relative_angle = np.radians(-90)  # 落后90°
    
    # 当基坐标系绕x轴旋转install_angle_deg后，需要进行旋转变换
    # 计算相对于世界坐标系的方向向量
    # 先计算在基坐标系中的方向
    dir_y_base = np.cos(relative_angle)
    dir_z_base = np.sin(relative_angle)
    
    # 绕x轴旋转安装角度后的世界坐标系方向
    dir_y_world = dir_y_base * np.cos(install_angle_rad) - dir_z_base * np.sin(install_angle_rad)
    dir_z_world = dir_y_base * np.sin(install_angle_rad) + dir_z_base * np.cos(install_angle_rad)
    
    # 计算焊缝扫描点在世界坐标系中的位置
    scan_point_x = arm_base_x + x_offset  # 假设x方向固定偏移
    scan_point_y = arm_base_y + L * dir_y_world
    scan_point_z = arm_base_z + L * dir_z_world
    
    return scan_point_x, scan_point_y, scan_point_z

# === 计算所有角度下的焊缝扫描位置 ===
scan_points_x = []
scan_points_y = []
scan_points_z = []
install_angles = []

for angle in angles:
    # 确定当前区间的安装角度
    # 先转30°，然后固定安装姿态
    if angle <= 30:
        install_angle = angle  # 前30°实时调整
    else:
        # 确定当前所在的30°区间
        interval_index = int(np.floor(angle / rotation_interval))
        install_angle = min(30, interval_index * rotation_interval)  # 固定在30°
    
    install_angles.append(install_angle)
    
    # 计算焊缝扫描位置
    x, y, z = calculate_world_position(angle, install_angle)
    scan_points_x.append(x)
    scan_points_y.append(y)
    scan_points_z.append(z)

# === 创建图形 ===
fig = plt.figure(figsize=(18, 12))

# 1. 3D视图
ax1 = fig.add_subplot(221, projection='3d')
ax1.plot(scan_points_x, scan_points_y, scan_points_z, 'b-', alpha=0.7, label='焊缝扫描轨迹')
ax1.set_xlabel('X轴 (mm)')
ax1.set_ylabel('Y轴 (mm)')
ax1.set_zlabel('Z轴 (mm)')
ax1.set_title('世界坐标系下的焊缝扫描轨迹 (3D视图)')
ax1.legend()
ax1.grid(True, alpha=0.3)

# 2. Y-Z平面投影
ax2 = fig.add_subplot(222)
ax2.plot(scan_points_y, scan_points_z, 'r-', alpha=0.7, label='焊缝扫描轨迹 (Y-Z平面)')
ax2.set_aspect('equal')
ax2.set_xlabel('Y轴 (mm)')
ax2.set_ylabel('Z轴 (mm)')
ax2.set_title('Y-Z平面投影')
ax2.legend()
ax2.grid(True, alpha=0.3)

# 添加卡盘和管道参考圆
chuck_circle = Circle((0, 0), chuck_radius, fill=False, color='blue', linestyle='--', alpha=0.5, label='卡盘边缘')
pipe_circle = Circle((0, 0), pipe_radius, fill=False, color='green', linestyle='--', alpha=0.5, label='管道边缘')
ax2.add_patch(chuck_circle)
ax2.add_patch(pipe_circle)

# 3. X-Y平面投影
ax3 = fig.add_subplot(223)
ax3.plot(scan_points_x, scan_points_y, 'g-', alpha=0.7, label='焊缝扫描轨迹 (X-Y平面)')
ax3.set_xlabel('X轴 (mm)')
ax3.set_ylabel('Y轴 (mm)')
ax3.set_title('X-Y平面投影')
ax3.legend()
ax3.grid(True, alpha=0.3)

# 4. 安装角度随卡盘转动的变化
ax4 = fig.add_subplot(224)
ax4.plot(angles, install_angles, 'm-', alpha=0.7, label='安装角度')
ax4.set_xlabel('卡盘转动角度 (度)')
ax4.set_ylabel('安装角度 (度)')
ax4.set_title('安装角度随卡盘转动的变化')
ax4.set_ylim(-5, 35)  # 设置y轴范围以便观察
ax4.legend()
ax4.grid(True, alpha=0.3)

# 添加参考线，显示30°间隔位置
for angle in range(0, total_angle + 1, rotation_interval):
    ax4.axvline(x=angle, color='gray', linestyle='--', alpha=0.3)

plt.tight_layout()
plt.subplots_adjust(top=0.92)
plt.suptitle('机械臂跟随卡盘转动时焊缝扫描位置分析\n(先转30°后固定安装姿态)', fontsize=16)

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
chuck_circle_ani = Circle((0, 0), chuck_radius, fill=False, color='blue', linestyle='--', alpha=0.5)
pipe_circle_ani = Circle((0, 0), pipe_radius, fill=False, color='green', linestyle='--', alpha=0.5)
ax_yz.add_patch(chuck_circle_ani)
ax_yz.add_patch(pipe_circle_ani)

# 轨迹线和点
path_line, = ax_yz.plot([], [], 'r-', alpha=0.7, label='已扫描轨迹')
current_point, = ax_yz.plot([], [], 'ro', markersize=8, label='当前扫描点')
arm_base_point, = ax_yz.plot([], [], 'bo', markersize=6, label='机械臂底部中心')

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

# 更新函数
lines_to_update = [path_line, current_point, arm_base_point, info_line_y, info_line_z]

# 初始化动画函数
def init():
    path_line.set_data([], [])
    current_point.set_data([], [])
    arm_base_point.set_data([], [])
    info_line_y.set_data([], [])
    info_line_z.set_data([], [])
    return lines_to_update

# 更新动画函数
def update(frame):
    if frame >= len(angles):
        return lines_to_update
    
    angle = angles[frame]
    install_angle = install_angles[frame]
    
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
    
    # 更新信息显示
    info_line_y.set_data(angles[:frame+1], scan_points_y[:frame+1])
    info_line_z.set_data(angles[:frame+1], scan_points_z[:frame+1])
    
    # 更新文本信息
    info_text.set_text(f'卡盘角度: {angle:.1f}°\n安装角度: {install_angle:.1f}°\n扫描位置: Y={scan_points_y[frame]:.1f}mm, Z={scan_points_z[frame]:.1f}mm')
    
    return lines_to_update + [info_text]

# 创建动画
ani = FuncAnimation(
    fig2, update, init_func=init, frames=len(angles), interval=50, blit=True, repeat=True
)

plt.suptitle('机械臂跟随卡盘转动时焊缝扫描位置动态分析', fontsize=14)
plt.tight_layout()
plt.subplots_adjust(top=0.92)

# 显示图形
plt.show()

# 可选：保存动画为GIF
# ani.save('weld_scan_simulation.gif', writer='pillow', fps=30)
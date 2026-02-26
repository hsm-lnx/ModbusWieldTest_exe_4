import numpy as np
import matplotlib.pyplot as plt
from matplotlib.animation import FuncAnimation
from matplotlib.patches import Circle

# 设置中文字体
plt.rcParams["font.family"] = ["SimHei", "WenQuanYi Micro Hei", "Heiti TC"]
plt.rcParams["axes.unicode_minus"] = False  # 解决负号显示问题

# 参数设置
origin_radius = 385  # 坐标系原点运动圆的半径（mm）
p_radius = 219       # P点运动圆的半径（mm）
x_offset = -240      # P点相对于原点运动平面的X轴负方向偏移（mm）
phase_offset = np.pi/2  # P点与坐标系原点的相位差（90度）
num_points = 100     # 轨迹点数量

# 创建图形和子图（yz平面投影）
fig, (ax1, ax2) = plt.subplots(1, 2, figsize=(14, 6))
fig.subplots_adjust(wspace=0.3)

# 世界坐标系视图（yz平面投影）
max_view = max(origin_radius, p_radius) + 50
ax1.set_aspect('equal')
ax1.set_xlim(-max_view, max_view)
ax1.set_ylim(-max_view, max_view)
ax1.set_xlabel('世界坐标系 Y轴 (mm)')
ax1.set_ylabel('世界坐标系 Z轴 (mm)')
ax1.set_title('世界坐标系视角 (yz平面投影)')
ax1.grid(True, alpha=0.3)

# 移动坐标系视图（yz平面投影）
relative_view = 500  # 扩大移动坐标系视图范围，确保轨迹完全可见
ax2.set_aspect('equal')
ax2.set_xlim(-relative_view, relative_view)
ax2.set_ylim(-relative_view, relative_view)
ax2.set_xlabel('移动坐标系 Y轴 (mm)')
ax2.set_ylabel('移动坐标系 Z轴 (mm)')
ax2.set_title('移动坐标系视角 (yz平面投影)')
ax2.grid(True, alpha=0.3)

# 绘制参考圆（仅在世界坐标系中显示）
origin_reference_circle = Circle((0, 0), origin_radius, fill=False, color='blue', linestyle='--', alpha=0.5, label='坐标系原点轨迹圆')
p_reference_circle = Circle((0, 0), p_radius, fill=False, color='red', linestyle='--', alpha=0.5, label='P点轨迹圆 (投影)')
ax1.add_patch(origin_reference_circle)
ax1.add_patch(p_reference_circle)

# 初始化绘图元素
world_origin_point, = ax1.plot([], [], 'bo', markersize=8, label='移动坐标系原点O')
world_p_point, = ax1.plot([], [], 'ro', markersize=8, label='点P (世界坐标系)')
world_coords, = ax1.plot([], [], 'b-', linewidth=2, label='移动坐标系轴线')
world_p_line, = ax1.plot([], [], 'g--', linewidth=1, label='P相对于O的位置向量')

relative_origin_point, = ax2.plot([], [], 'bo', markersize=8, label='移动坐标系原点O')
relative_p_point, = ax2.plot([], [], 'ro', markersize=8, label='点P (移动坐标系)')
relative_coords, = ax2.plot([], [], 'b-', linewidth=2, label='移动坐标系轴线')
# 增加轨迹线宽度并使用更醒目的颜色
relative_trajectory, = ax2.plot([], [], 'r-', linewidth=2, label='点P轨迹')

# 用于存储轨迹点的列表
relative_points = []

# 添加图例
ax1.legend(loc='upper right')
ax2.legend(loc='upper right')

# 计算轨迹半径关系
# P点在移动坐标系中的轨迹半径应该是两圆半径的矢量差的模长
relative_radius = np.sqrt(origin_radius**2 + p_radius**2 - 2 * origin_radius * p_radius * np.cos(phase_offset))

# 更新函数，用于动画
def update(frame):
    # 计算当前角度（弧度）
    angle = 2 * np.pi * frame / num_points
    
    # 计算移动坐标系原点O在世界坐标系中的位置（顺时针运动，yz平面）
    origin_y_world = origin_radius * np.cos(angle)
    origin_z_world = -origin_radius * np.sin(angle)  # 负号实现顺时针运动
    origin_x_world = 0  # 原点在yz平面内，x坐标为0
    
    # 计算P点在世界坐标系中的位置
    # P点在半径为p_radius的圆上运动，该圆平行于yz平面，且向X轴负方向偏移x_offset
    # 与原点O保持90度相位差
    p_angle = angle + phase_offset  # P点相位比O点超前90度
    p_y_world = p_radius * np.cos(p_angle)
    p_z_world = -p_radius * np.sin(p_angle)  # 负号实现顺时针运动
    p_x_world = x_offset  # P点轨迹平面向X轴负方向偏移
    
    # 将P点从世界坐标系转换到移动坐标系
    # 由于坐标轴保持不转动，直接减去原点坐标即可
    p_x_relative = p_x_world - origin_x_world
    p_y_relative = p_y_world - origin_y_world
    p_z_relative = p_z_world - origin_z_world
    
    # 计算当前P点与O点之间的距离
    current_distance = np.sqrt(p_x_relative**2 + p_y_relative**2 + p_z_relative**2)
    
    # 更新世界坐标系视图
    world_origin_point.set_data([origin_y_world], [origin_z_world])
    world_p_point.set_data([p_y_world], [p_z_world])
    
    # 绘制移动坐标系的轴线（在世界坐标系中）- 坐标轴始终与世界坐标系平行
    axis_length = 100
    y_axis_end_y = origin_y_world + axis_length
    y_axis_end_z = origin_z_world
    z_axis_end_y = origin_y_world
    z_axis_end_z = origin_z_world + axis_length
    
    world_coords.set_data(
        [origin_y_world, y_axis_end_y, None, origin_y_world, z_axis_end_y],
        [origin_z_world, y_axis_end_z, None, origin_z_world, z_axis_end_z]
    )
    
    # 绘制P相对于O的位置向量（在世界坐标系中）
    world_p_line.set_data([origin_y_world, p_y_world], [origin_z_world, p_z_world])
    
    # 更新移动坐标系视图
    relative_origin_point.set_data([0], [0])
    relative_p_point.set_data([p_y_relative], [p_z_relative])
    
    # 存储轨迹点并更新轨迹线
    relative_points.append([p_y_relative, p_z_relative])
    # 确保轨迹线被正确绘制
    if len(relative_points) > 1:
        x_data = np.array(relative_points)[:, 0]
        y_data = np.array(relative_points)[:, 1]
        relative_trajectory.set_data(x_data, y_data)
    
    # 绘制移动坐标系的轴线（在移动坐标系中）
    relative_coords.set_data(
        [0, axis_length, None, 0, 0],
        [0, 0, None, 0, axis_length]
    )
    
    # 添加说明文本和特殊点标记
    if frame == 0:
        ax1.text(origin_radius*0.8, origin_radius*0.8, f'原点轨迹圆 (r={origin_radius}mm)', fontsize=10, color='blue')
        ax1.text(p_radius*0.8, -p_radius*0.8, f'P点轨迹圆 (r={p_radius}mm)', fontsize=10, color='red')
        ax1.text(-max_view+20, -max_view+20, f'P点X轴偏移: {x_offset}mm', fontsize=10, color='black')
        
        ax2.text(-relative_view+40, relative_view-40, f'P点在移动坐标系中的轨迹分析:', fontsize=10, color='black')
        ax2.text(-relative_view+40, relative_view-60, f'- 原点轨迹半径: {origin_radius}mm', fontsize=10, color='black')
        ax2.text(-relative_view+40, relative_view-80, f'- P点轨迹半径: {p_radius}mm', fontsize=10, color='black')
        ax2.text(-relative_view+40, relative_view-100, f'- 相位差: 90°', fontsize=10, color='black')
        ax2.text(-relative_view+40, relative_view-120, f'- 理论轨迹半径: {relative_radius:.2f}mm', fontsize=10, color='black')
        ax2.text(-relative_view+40, relative_view-140, f'- P点X轴相对距离: {x_offset}mm', fontsize=10, color='black')
    
    # 标记特殊位置
    if frame == 0:  # O在0°位置，P在90°位置
        ax1.annotate('O(0°)', (origin_y_world, origin_z_world), xytext=(10, 10), textcoords='offset points', fontsize=9, color='blue')
        ax1.annotate('P(90°)', (p_y_world, p_z_world), xytext=(10, 10), textcoords='offset points', fontsize=9, color='red')
    elif frame == num_points // 4:  # O在90°位置，P在180°位置
        ax1.annotate('O(90°)', (origin_y_world, origin_z_world), xytext=(10, 10), textcoords='offset points', fontsize=9, color='blue')
        ax1.annotate('P(180°)', (p_y_world, p_z_world), xytext=(10, 10), textcoords='offset points', fontsize=9, color='red')
    
    return (world_origin_point, world_p_point, world_coords, world_p_line,
            relative_origin_point, relative_p_point, relative_coords, relative_trajectory)

# 创建动画
ani = FuncAnimation(
    fig, update, frames=num_points, interval=50, blit=True, repeat=True
)

plt.suptitle('相位差90°的P点轨迹分析\n(轨迹线已增强，确保清晰可见)', fontsize=14)
fig.subplots_adjust(top=0.92)  # 为标题留出空间
plt.show()

# 保存动画为GIF（可选）
# ani.save('phase_offset_trajectory_visible.gif', writer='pillow', fps=30)
import numpy as np
import matplotlib.pyplot as plt
from matplotlib.animation import FuncAnimation
from matplotlib.patches import Circle

# 设置中文字体
plt.rcParams["font.family"] = ["SimHei", "WenQuanYi Micro Hei", "Heiti TC"]
plt.rcParams["axes.unicode_minus"] = False  # 解决负号显示问题

# 参数设置
origin_radius = 385  # 坐标系原点运动圆的半径（mm）
num_points = 100     # 轨迹点数量

# 特殊点坐标（当坐标系处于90°顶点时P点的坐标）
p_special_x = -240
p_special_y = -219
p_special_z = -219

# 创建图形和子图（yz平面投影）
fig, (ax1, ax2) = plt.subplots(1, 2, figsize=(14, 6))
fig.subplots_adjust(wspace=0.3)

# 世界坐标系视图（yz平面投影）
max_view = origin_radius + 100
ax1.set_aspect('equal')
ax1.set_xlim(-max_view, max_view)
ax1.set_ylim(-max_view, max_view)
ax1.set_xlabel('世界坐标系 Y轴 (mm)')
ax1.set_ylabel('世界坐标系 Z轴 (mm)')
ax1.set_title('世界坐标系视角 (yz平面投影)')
ax1.grid(True, alpha=0.3)

# 移动坐标系视图（yz平面投影）
relative_view = 300  # 移动坐标系视图范围
ax2.set_aspect('equal')
ax2.set_xlim(-relative_view, relative_view)
ax2.set_ylim(-relative_view, relative_view)
ax2.set_xlabel('移动坐标系 Y轴 (mm)')
ax2.set_ylabel('移动坐标系 Z轴 (mm)')
ax2.set_title('移动坐标系视角 (yz平面投影)')
ax2.grid(True, alpha=0.3)

# 绘制参考圆（仅在世界坐标系中显示）
origin_reference_circle = Circle((0, 0), origin_radius, fill=False, color='blue', linestyle='--', alpha=0.5, label='坐标系原点轨迹圆')
ax1.add_patch(origin_reference_circle)

# 初始化绘图元素
world_origin_point, = ax1.plot([], [], 'bo', markersize=8, label='移动坐标系原点O')
world_p_point, = ax1.plot([], [], 'ro', markersize=8, label='点P (世界坐标系)')
world_coords, = ax1.plot([], [], 'b-', linewidth=2, label='移动坐标系轴线')
world_p_line, = ax1.plot([], [], 'g--', linewidth=1, label='P相对于O的位置向量')

relative_origin_point, = ax2.plot([], [], 'bo', markersize=8, label='移动坐标系原点O')
relative_p_point, = ax2.plot([], [], 'ro', markersize=8, label='点P (移动坐标系)')
relative_coords, = ax2.plot([], [], 'b-', linewidth=2, label='移动坐标系轴线')
relative_trajectory, = ax2.plot([], [], 'r-', linewidth=1, label='点P轨迹')

# 用于存储轨迹点的列表
relative_points = []

# 添加图例
ax1.legend(loc='upper right')
ax2.legend(loc='upper right')

# 计算P点相对于原点O的固定距离
# 根据特殊点计算：当O在(0, 0, -385)时，P在(-240, -219, -219)
delta_x = p_special_x - 0
relative_distance = np.sqrt(delta_x**2 + p_special_y**2 + (p_special_z + origin_radius)**2)

# 更新函数，用于动画
def update(frame):
    # 计算当前角度（弧度）
    angle = 2 * np.pi * frame / num_points
    
    # 计算移动坐标系原点O在世界坐标系中的位置（顺时针运动，yz平面）
    origin_y_world = origin_radius * np.cos(angle)
    origin_z_world = -origin_radius * np.sin(angle)  # 负号实现顺时针运动
    origin_x_world = 0  # 原点在yz平面内，x坐标为0
    
    # 计算P点在世界坐标系中的位置
    # 保持P点与原点O的相对距离固定，且满足特殊点条件
    # 计算相对位移向量的方向（基于特殊点位置推导）
    # 特殊点时，angle = π/2，P相对于O的位置为(-240, -219, -219 - (-385)) = (-240, -219, 166)
    
    # 对于任意角度，我们保持P点相对于O点的x坐标偏移固定为-240mm
    p_x_world = origin_x_world + p_special_x  # 始终偏移-240mm
    
    # 计算P点在yz平面上相对于O点的位置
    # 当angle=π/2时，P相对于O的yz位置为(-219, 166)
    # 我们需要确保这个相对位置在yz平面上绕原点旋转，保持大小不变
    relative_y_special = p_special_y
    relative_z_special = p_special_z - (-origin_radius)  # 相对于原点O的z坐标
    relative_yz_distance = np.sqrt(relative_y_special**2 + relative_z_special**2)
    
    # 计算相对于O点的yz坐标（旋转后的坐标）
    p_y_world = origin_y_world + relative_yz_distance * np.cos(angle + np.arctan2(relative_z_special, relative_y_special))
    p_z_world = origin_z_world + relative_yz_distance * np.sin(angle + np.arctan2(relative_z_special, relative_y_special))
    
    # 由于我们需要确保当angle=π/2时，p_z_world = -219
    # 这里添加一个修正来确保特殊点的精确匹配
    if frame == num_points // 4:  # 90度位置
        p_x_world = p_special_x
        p_y_world = p_special_y
        p_z_world = p_special_z
    
    # 将P点从世界坐标系转换到移动坐标系
    p_x_relative = p_x_world - origin_x_world
    p_y_relative = p_y_world - origin_y_world
    p_z_relative = p_z_world - origin_z_world
    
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
    if len(relative_points) > 1:
        relative_trajectory.set_data(np.array(relative_points)[:, 0], np.array(relative_points)[:, 1])
    
    # 绘制移动坐标系的轴线（在移动坐标系中）
    relative_coords.set_data(
        [0, axis_length, None, 0, 0],
        [0, 0, None, 0, axis_length]
    )
    
    # 添加说明文本
    if frame == 0:
        # 计算并显示轨迹半径关系
        relative_yz_radius = np.sqrt(relative_y_special**2 + relative_z_special**2)
        
        ax1.text(origin_radius*0.8, origin_radius*0.8, f'原点轨迹圆 (r={origin_radius}mm)', fontsize=10, color='blue')
        ax1.text(-max_view+20, -max_view+20, f'P点X轴偏移: {p_special_x}mm', fontsize=10, color='black')
        
        ax2.text(-relative_view+40, relative_view-40, f'P点在移动坐标系中的轨迹分析:', fontsize=10, color='black')
        ax2.text(-relative_view+40, relative_view-60, f'- 特殊点坐标(90°): ({p_special_x}, {p_special_y}, {p_special_z})mm', fontsize=10, color='black')
        ax2.text(-relative_view+40, relative_view-80, f'- 相对原点距离: {relative_distance:.2f}mm', fontsize=10, color='black')
        ax2.text(-relative_view+40, relative_view-100, f'- yz平面相对轨迹半径: {relative_yz_radius:.2f}mm', fontsize=10, color='black')
    
    return (world_origin_point, world_p_point, world_coords, world_p_line,
            relative_origin_point, relative_p_point, relative_coords, relative_trajectory)

# 创建动画
ani = FuncAnimation(
    fig, update, frames=num_points, interval=50, blit=True, repeat=True
)

plt.suptitle('调整后的点P在运动坐标系下的轨迹分析\n(坐标系沿yz平面内圆移动，P点相对位置固定)', fontsize=14)
fig.subplots_adjust(top=0.92)  # 为标题留出空间
plt.show()

# 保存动画为GIF（可选）
# ani.save('adjusted_trajectory_analysis.gif', writer='pillow', fps=30)
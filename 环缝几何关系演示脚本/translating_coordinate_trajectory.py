import numpy as np
import matplotlib.pyplot as plt
from matplotlib.animation import FuncAnimation
from matplotlib.patches import Circle

# 设置中文字体
plt.rcParams["font.family"] = ["SimHei", "WenQuanYi Micro Hei", "Heiti TC"]
plt.rcParams["axes.unicode_minus"] = False  # 解决负号显示问题

# 参数设置
radius = 218  # 原点运动圆的半径（mm）
num_points = 100  # 轨迹点数量

# P点相对于移动坐标系原点的固定位置（P不在xy平面内）
x_p_relative = 100  # 相对x坐标（mm）
y_p_relative = 50   # 相对y坐标（mm）
z_p_relative = 80   # 相对z坐标（mm）- 不为0，所以P不在xy平面内

# 创建图形和子图（yz平面投影）
fig, (ax1, ax2) = plt.subplots(1, 2, figsize=(14, 6))
fig.subplots_adjust(wspace=0.3)

# 世界坐标系视图（yz平面投影）
ax1.set_aspect('equal')
ax1.set_xlim(-300, 300)
ax1.set_ylim(-300, 300)
ax1.set_xlabel('世界坐标系 Y轴 (mm)')
ax1.set_ylabel('世界坐标系 Z轴 (mm)')
ax1.set_title('世界坐标系视角 (yz平面投影)')
ax1.grid(True, alpha=0.3)

# 移动坐标系视图（yz平面投影）
ax2.set_aspect('equal')
ax2.set_xlim(-150, 150)
ax2.set_ylim(-150, 150)
ax2.set_xlabel('移动坐标系 Y轴 (mm)')
ax2.set_ylabel('移动坐标系 Z轴 (mm)')
ax2.set_title('移动坐标系视角 (yz平面投影)')
ax2.grid(True, alpha=0.3)

# 绘制参考圆（仅在世界坐标系中显示）
reference_circle = Circle((0, 0), radius, fill=False, color='gray', linestyle='--', alpha=0.5)
ax1.add_patch(reference_circle)

# 初始化绘图元素
world_origin_point, = ax1.plot([], [], 'bo', markersize=8, label='移动坐标系原点O')
world_p_point, = ax1.plot([], [], 'ro', markersize=8, label='点P (世界坐标系)')
world_coords, = ax1.plot([], [], 'b-', linewidth=2, label='移动坐标系轴线')
world_p_line, = ax1.plot([], [], 'g--', linewidth=1, label='P相对于O的位置向量')

relative_origin_point, = ax2.plot([], [], 'bo', markersize=8, label='移动坐标系原点O')
relative_p_point, = ax2.plot([], [], 'ro', markersize=8, label='点P (移动坐标系)')
relative_coords, = ax2.plot([], [], 'b-', linewidth=2, label='移动坐标系轴线')

# 添加图例
ax1.legend(loc='upper right')
ax2.legend(loc='upper right')

# 更新函数，用于动画
def update(frame):
    # 计算当前角度（弧度）
    angle = 2 * np.pi * frame / num_points
    
    # 计算移动坐标系原点O在世界坐标系中的位置（顺时针运动）
    origin_y_world = radius * np.cos(angle)
    origin_z_world = -radius * np.sin(angle)  # 负号实现顺时针运动
    
    # 计算点P在世界坐标系中的位置
    point_p_y_world = origin_y_world + y_p_relative
    point_p_z_world = origin_z_world + z_p_relative
    
    # 更新世界坐标系视图
    world_origin_point.set_data([origin_y_world], [origin_z_world])
    world_p_point.set_data([point_p_y_world], [point_p_z_world])
    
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
    world_p_line.set_data([origin_y_world, point_p_y_world], [origin_z_world, point_p_z_world])
    
    # 更新移动坐标系视图
    # 在移动坐标系中，原点始终在(0,0)，点P始终在(y_p_relative, z_p_relative)
    relative_origin_point.set_data([0], [0])
    relative_p_point.set_data([y_p_relative], [z_p_relative])
    
    # 绘制移动坐标系的轴线（在移动坐标系中）
    relative_coords.set_data(
        [0, axis_length, None, 0, 0],
        [0, 0, None, 0, axis_length]
    )
    
    # 添加角度标签
    if frame == 0:
        ax1.text(radius*0.8, radius*0.8, '参考圆轨迹', fontsize=10, color='gray')
        ax2.text(y_p_relative+10, z_p_relative+10, f'P({y_p_relative}, {z_p_relative})', fontsize=10, color='red')
    
    return (world_origin_point, world_p_point, world_coords, world_p_line, 
            relative_origin_point, relative_p_point, relative_coords)

# 创建动画
ani = FuncAnimation(
    fig, update, frames=num_points, interval=50, blit=True, repeat=True
)

plt.suptitle('点P在不同坐标系视角下的位置 (坐标系沿yz平面内圆顺时针平移，坐标轴始终与世界坐标系平行)', fontsize=14)
plt.tight_layout()
plt.show()

# 保存动画为GIF（可选）
# ani.save('translating_coordinate_trajectory.gif', writer='pillow', fps=30)
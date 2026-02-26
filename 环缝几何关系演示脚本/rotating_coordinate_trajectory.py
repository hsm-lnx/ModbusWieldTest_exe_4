import numpy as np
import matplotlib.pyplot as plt
from matplotlib.animation import FuncAnimation
from matplotlib.patches import Circle

# 设置中文字体
plt.rcParams["font.family"] = ["SimHei", "WenQuanYi Micro Hei", "Heiti TC"]
plt.rcParams["axes.unicode_minus"] = False  # 解决负号显示问题

# 参数设置
radius = 385  # 原点运动圆的半径（mm）
num_points = 100  # 轨迹点数量

# P点相对于移动坐标系原点的固定位置（P不在yz平面内）
x_p_relative = 100  # 相对x坐标（mm）
y_p_relative = 50   # 相对y坐标（mm）
z_p_relative = 80   # 相对z坐标（mm）- 不为0

# 创建图形和子图（yz平面投影）
fig, (ax1, ax2) = plt.subplots(1, 2, figsize=(14, 6))
fig.subplots_adjust(wspace=0.3)

# 世界坐标系视图（yz平面投影）
ax1.set_aspect('equal')
ax1.set_xlim(-450, 450)
ax1.set_ylim(-450, 450)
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
relative_trajectory, = ax2.plot([], [], 'r-', linewidth=1, label='点P轨迹')

# 用于存储轨迹点的列表
relative_points = []

# 添加图例
ax1.legend(loc='upper right')
ax2.legend(loc='upper right')

# 更新函数，用于动画
def update(frame):
    # 计算当前角度（弧度）
    angle = 2 * np.pi * frame / num_points
    
    # 计算移动坐标系原点O在世界坐标系中的位置（顺时针运动，yz平面）
    origin_y_world = radius * np.cos(angle)
    origin_z_world = -radius * np.sin(angle)  # 负号实现顺时针运动
    
    # 计算从原点O到圆心的向量（z轴方向）
    center_vector = np.array([0, -origin_y_world, -origin_z_world])
    center_vector_normalized = center_vector / np.linalg.norm(center_vector)
    
    # 由于x轴保持不转动，我们只需要计算y轴和z轴的方向
    # z轴方向：从原点指向圆心的反方向（即向外）
    z_axis_world = center_vector_normalized
    
    # x轴方向：固定为(1,0,0)
    x_axis_world = np.array([1, 0, 0])
    
    # y轴方向：通过叉乘得到，维持右手坐标系
    y_axis_world = np.cross(z_axis_world, x_axis_world)
    y_axis_world = y_axis_world / np.linalg.norm(y_axis_world)
    
    # 构建旋转矩阵（世界坐标系到移动坐标系的变换）
    rotation_matrix = np.array([x_axis_world, y_axis_world, z_axis_world]).T
    
    # P点在移动坐标系中的位置（固定）
    p_local = np.array([x_p_relative, y_p_relative, z_p_relative])
    
    # 将P点从移动坐标系转换到世界坐标系
    # 1. 应用旋转
    p_world_rotated = rotation_matrix @ p_local
    # 2. 应用平移
    p_world = p_world_rotated + np.array([0, origin_y_world, origin_z_world])  # x坐标始终为0（yz平面）
    
    # 更新世界坐标系视图
    world_origin_point.set_data([origin_y_world], [origin_z_world])
    world_p_point.set_data([p_world[1]], [p_world[2]])
    
    # 绘制移动坐标系的轴线（在世界坐标系中）
    axis_length = 100
    # x轴
    x_axis_end = np.array([0, origin_y_world, origin_z_world]) + x_axis_world * axis_length
    # y轴
    y_axis_end = np.array([0, origin_y_world, origin_z_world]) + y_axis_world * axis_length
    # z轴
    z_axis_end = np.array([0, origin_y_world, origin_z_world]) + z_axis_world * axis_length
    
    world_coords.set_data(
        [origin_y_world, x_axis_end[1], None, origin_y_world, y_axis_end[1], None, origin_y_world, z_axis_end[1]],
        [origin_z_world, x_axis_end[2], None, origin_z_world, y_axis_end[2], None, origin_z_world, z_axis_end[2]]
    )
    
    # 绘制P相对于O的位置向量（在世界坐标系中）
    world_p_line.set_data([origin_y_world, p_world[1]], [origin_z_world, p_world[2]])
    
    # 更新移动坐标系视图
    # 在移动坐标系中，原点始终在(0,0)
    relative_origin_point.set_data([0], [0])
    
    # 将世界坐标系中的P点转换回移动坐标系（yz平面投影）
    # 由于我们只关心yz平面投影，只需要计算y和z分量
    p_in_relative = p_local
    
    # 存储轨迹点并更新轨迹线
    relative_points.append([p_in_relative[1], p_in_relative[2]])
    if len(relative_points) > 1:
        relative_trajectory.set_data(np.array(relative_points)[:, 0], np.array(relative_points)[:, 1])
    
    # 更新点P在移动坐标系中的位置
    relative_p_point.set_data([p_in_relative[1]], [p_in_relative[2]])
    
    # 绘制移动坐标系的轴线（在移动坐标系中）
    relative_coords.set_data(
        [0, 0, None, 0, axis_length, None, 0, 0],
        [0, axis_length, None, 0, 0, None, 0, -axis_length]  # z轴向外为负（因为视图是投影）
    )
    
    # 添加说明文本
    if frame == 0:
        ax1.text(radius*0.8, radius*0.8, '参考圆轨迹 (r=385mm)', fontsize=10, color='gray')
        ax2.text(-120, 120, '点P在移动坐标系中的轨迹', fontsize=10, color='red')
    
    return (world_origin_point, world_p_point, world_coords, world_p_line,
            relative_origin_point, relative_p_point, relative_coords, relative_trajectory)

# 创建动画
ani = FuncAnimation(
    fig, update, frames=num_points, interval=50, blit=True, repeat=True
)

plt.suptitle('点P在不同坐标系视角下的位置 (坐标系沿yz平面内圆运动，z轴始终指向圆心向外)', fontsize=14)
plt.tight_layout()
plt.show()

# 保存动画为GIF（可选）
# ani.save('rotating_coordinate_trajectory.gif', writer='pillow', fps=30)
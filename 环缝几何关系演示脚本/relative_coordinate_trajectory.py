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

# P点相对于移动坐标系原点的固定位置（P不在任何坐标平面内）
x_p_relative = 100  # 相对x坐标（mm）- 不为0
y_p_relative = 50   # 相对y坐标（mm）- 不为0
z_p_relative = 80   # 相对z坐标（mm）- 不为0

# 创建图形和子图
fig = plt.figure(figsize=(15, 10))
ax1 = fig.add_subplot(121, projection='3d')
ax2 = fig.add_subplot(122)
fig.subplots_adjust(wspace=0.3)

# 世界坐标系视图
ax1.set_aspect('equal')
ax1.set_xlim(-300, 300)
ax1.set_ylim(-300, 300)
ax1.set_xlabel('世界坐标系 Y轴 (mm)')
ax1.set_ylabel('世界坐标系 Z轴 (mm)')
ax1.set_title('世界坐标系视角')
ax1.grid(True, alpha=0.3)

# 移动坐标系视图
ax2.set_aspect('equal')
ax2.set_xlim(-150, 150)
ax2.set_ylim(-150, 150)
ax2.set_xlabel('移动坐标系 Y轴 (mm)')
ax2.set_ylabel('移动坐标系 Z轴 (mm)')
ax2.set_title('移动坐标系视角')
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

# 用于动画返回的对象列表
world_objects = [world_origin_point, world_p_point, world_coords, world_p_line]
relative_objects = [relative_origin_point, relative_p_point, relative_coords, relative_trajectory]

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
    origin_x_world = 0  # 原点在yz平面内，x坐标为0
    
    # 计算从原点O到圆心的向量（z轴方向）
    center_vector = np.array([0 - origin_x_world, 0 - origin_y_world, 0 - origin_z_world])
    center_vector_normalized = center_vector / np.linalg.norm(center_vector)
    
    # 计算坐标系旋转矩阵（使z轴指向圆心）
    # 初始z轴方向（0,0,1）
    initial_z = np.array([0, 0, 1])
    # 计算旋转轴和角度
    rotation_axis = np.cross(initial_z, center_vector_normalized)
    rotation_angle = np.arccos(np.dot(initial_z, center_vector_normalized))
    
    # 罗德里格斯旋转公式
    def rodrigues_rotation(axis, angle):
        axis = axis / np.linalg.norm(axis)
        a = np.cos(angle / 2)
        b, c, d = -axis * np.sin(angle / 2)
        return np.array([
            [a*a + b*b - c*c - d*d, 2*(b*c - a*d), 2*(b*d + a*c)],
            [2*(b*c + a*d), a*a + c*c - b*b - d*d, 2*(c*d - a*b)],
            [2*(b*d - a*c), 2*(c*d + a*b), a*a + d*d - b*b - c*c]
        ])
    
    # 应用旋转
    rotation_matrix = rodrigues_rotation(rotation_axis, rotation_angle)
    
    # P点在世界坐标系中的初始位置（固定）
    p_world_initial = np.array([x_p_relative, y_p_relative, z_p_relative])
    
    # 将P点从变化坐标系转换到世界坐标系
    # 1. 应用旋转
    p_world_rotated = rotation_matrix @ p_world_initial
    # 2. 应用平移
    p_world = p_world_rotated + np.array([origin_x_world, origin_y_world, origin_z_world])
    
    # 将世界坐标系中的P点转换回变化坐标系
    p_local = rotation_matrix.T @ (p_world - np.array([origin_x_world, origin_y_world, origin_z_world]))
    
    # 更新世界坐标系视图
    world_origin_point.set_data([origin_y_world], [origin_z_world])
    world_origin_point.set_3d_properties(origin_x_world)
    world_p_point.set_data([p_world[1]], [p_world[2]])
    world_p_point.set_3d_properties(p_world[0])
    
    # 更新世界坐标系中的连线
    world_p_line.set_data([origin_y_world, p_world[1]], [origin_z_world, p_world[2]])
    world_p_line.set_3d_properties([origin_x_world, p_world[0]])
    
    # 绘制坐标系轴线
    axis_length = 100
    # x轴
    x_axis = rotation_matrix @ np.array([axis_length, 0, 0])
    # y轴
    y_axis = rotation_matrix @ np.array([0, axis_length, 0])
    # z轴
    z_axis = rotation_matrix @ np.array([0, 0, axis_length])
    
    # 更新轴线数据
    world_coords.set_data(
        [origin_y_world, origin_y_world + x_axis[1], None, origin_y_world, origin_y_world + y_axis[1], None, origin_y_world, origin_y_world + z_axis[1]],
        [origin_z_world, origin_z_world + x_axis[2], None, origin_z_world, origin_z_world + y_axis[2], None, origin_z_world, origin_z_world + z_axis[2]]
    )
    world_coords.set_3d_properties(
        [origin_x_world, origin_x_world + x_axis[0], None, origin_x_world, origin_x_world + y_axis[0], None, origin_x_world, origin_x_world + z_axis[0]]
    )
    
    # 更新变化坐标系视图中的原点
    relative_origin_point.set_data([0], [0])
    
    # 更新变化坐标系视图
    relative_points.append([p_local[1], p_local[2]])  # y-z平面投影
    if len(relative_points) > 1:
        relative_trajectory.set_data(np.array(relative_points)[:, 0], np.array(relative_points)[:, 1])
    relative_p_point.set_data([p_local[1]], [p_local[2]])
    
    return (*world_objects, *relative_objects)

# 创建动画
ani = FuncAnimation(
    fig, update, frames=num_points, interval=50, blit=True, repeat=True
)

# 添加标题并调整布局
fig.suptitle('点P在变化坐标系中的轨迹 (z轴始终与圆弧半径共线)', fontsize=14)
fig.subplots_adjust(top=0.92)  # 为suptitle留出空间

# 注释掉保存动画的代码，避免与显示冲突
# ani.save('relative_coordinate_trajectory.gif', writer='pillow', fps=30)  # 可选：取消注释以保存GIF

# 显示图像（确保这是程序的最后一个操作）
plt.show()
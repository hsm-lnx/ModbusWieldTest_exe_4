import numpy as np
import matplotlib.pyplot as plt
from matplotlib.animation import FuncAnimation
from mpl_toolkits.mplot3d import Axes3D

# 设置中文字体
plt.rcParams["font.family"] = ["SimHei", "WenQuanYi Micro Hei", "Heiti TC"]

# 创建图形和3D坐标轴
fig = plt.figure(figsize=(10, 8))
ax = fig.add_subplot(111, projection='3d')

# 圆环参数设置
R = 385.0  # 圆环半径，单位：mm
num_frames = 100  # 动画帧数
z_axis_angle_deg = 30  # z轴与径向的夹角（度）
z_axis_angle_rad = np.radians(z_axis_angle_deg)  # 转换为弧度

# 初始化绘图元素
ring_line, = ax.plot([], [], [], 'b-', linewidth=2, label='圆环 (yz平面)')
origin_point, = ax.plot([], [], [], 'ro', markersize=8, label='运动坐标系原点')
x_axis_line, = ax.plot([], [], [], 'r-', linewidth=2, label='x轴 (垂直于圆面，方向不变)')
y_axis_line, = ax.plot([], [], [], 'g-', linewidth=2, label='y轴 (跟随变化)')
z_axis_line, = ax.plot([], [], [], 'b-', linewidth=2, label=f'z轴 (与径向夹角{z_axis_angle_deg}°)')
vector_line, = ax.plot([], [], [], 'm-', linewidth=3, label='从原点到圆心的向量')
center_point, = ax.plot([], [], [], 'ko', markersize=10, label='圆环圆心')
vector_end_point, = ax.plot([], [], [], 'mo', markersize=6, label='向量末端')
radial_line, = ax.plot([], [], [], 'c--', linewidth=1, label='径向方向')  # 新增径向方向指示线

# 设置坐标轴标签和标题
ax.set_xlabel('X (mm)')
ax.set_ylabel('Y (mm)')
ax.set_zlabel('Z (mm)')
ax.set_title(f'坐标系在圆环上运动时向量端点位置演示 (z轴与径向夹角{z_axis_angle_deg}°)')

# 设置坐标轴范围，确保显示整个圆环
max_range = R * 1.5
ax.set_xlim([-max_range, max_range])
ax.set_ylim([-max_range, max_range])
ax.set_zlim([-max_range, max_range])

# 添加图例
ax.legend()

# 初始化函数：绘制静止的圆环和圆心
def init():
    # 绘制完整的圆环（在yz平面）
    theta_ring = np.linspace(0, 2*np.pi, 100)
    x_ring = np.zeros_like(theta_ring)  # x坐标始终为0
    y_ring = R * np.cos(theta_ring)
    z_ring = R * np.sin(theta_ring)
    ring_line.set_data(x_ring, y_ring)
    ring_line.set_3d_properties(z_ring)
    
    # 绘制圆环圆心
    center_point.set_data([0], [0])
    center_point.set_3d_properties([0])
    
    # 初始化其他元素为空
    origin_point.set_data([], [])
    origin_point.set_3d_properties([])
    x_axis_line.set_data([], [])
    x_axis_line.set_3d_properties([])
    y_axis_line.set_data([], [])
    y_axis_line.set_3d_properties([])
    z_axis_line.set_data([], [])
    z_axis_line.set_3d_properties([])
    vector_line.set_data([], [])
    vector_line.set_3d_properties([])
    vector_end_point.set_data([], [])
    vector_end_point.set_3d_properties([])
    radial_line.set_data([], [])
    radial_line.set_3d_properties([])
    
    return (ring_line, origin_point, x_axis_line, y_axis_line, z_axis_line, 
            vector_line, center_point, vector_end_point, radial_line)

# 更新函数：每帧更新运动坐标系和向量位置
def update(frame):
    # 计算当前角度（0到2π之间变化）
    theta = (frame / num_frames) * 2 * np.pi
    
    # 计算运动坐标系原点在世界坐标系中的位置
    # 圆环在yz平面，所以x坐标始终为0
    origin_x = 0
    origin_y = R * np.cos(theta)
    origin_z = R * np.sin(theta)
    
    # 定义运动坐标系的轴向量（在世界坐标系中）
    # x轴指向垂直于圆面，方向不变（沿世界坐标系x轴）
    x_axis_x = 1
    x_axis_y = 0
    x_axis_z = 0
    
    # 计算径向向量（从圆心指向当前点）
    radial_x = 0  # 因为圆环在yz平面
    radial_y = np.cos(theta)
    radial_z = np.sin(theta)
    
    # 计算垂直于径向和x轴的向量（用于构造与径向成30°的z轴）
    # 使用叉乘计算垂直于径向和x轴的单位向量
    # cross_product = radial × x_axis
    cross_x = radial_y * x_axis_z - radial_z * x_axis_y  # cos(theta)*0 - sin(theta)*0 = 0
    cross_y = radial_z * x_axis_x - radial_x * x_axis_z  # sin(theta)*1 - 0*0 = sin(theta)
    cross_z = radial_x * x_axis_y - radial_y * x_axis_x  # 0*0 - cos(theta)*1 = -cos(theta)
    # 归一化叉乘结果
    cross_magnitude = np.sqrt(cross_x**2 + cross_y**2 + cross_z**2)
    cross_x /= cross_magnitude
    cross_y /= cross_magnitude
    cross_z /= cross_magnitude
    
    # 构造与径向成30°的z轴向量
    # 使用球面坐标系：径向分量 + 垂直分量 * sin(angle)
    z_axis_x = radial_x * np.cos(z_axis_angle_rad) + cross_x * np.sin(z_axis_angle_rad)
    z_axis_y = radial_y * np.cos(z_axis_angle_rad) + cross_y * np.sin(z_axis_angle_rad)
    z_axis_z = radial_z * np.cos(z_axis_angle_rad) + cross_z * np.sin(z_axis_angle_rad)
    # 归一化z轴向量
    z_axis_magnitude = np.sqrt(z_axis_x**2 + z_axis_y**2 + z_axis_z**2)
    z_axis_x /= z_axis_magnitude
    z_axis_y /= z_axis_magnitude
    z_axis_z /= z_axis_magnitude
    
    # y轴由z轴和x轴的叉乘得到，以保持右手系
    # y = z × x
    y_axis_x = z_axis_y * x_axis_z - z_axis_z * x_axis_y
    y_axis_y = z_axis_z * x_axis_x - z_axis_x * x_axis_z
    y_axis_z = z_axis_x * x_axis_y - z_axis_y * x_axis_x
    # 归一化y轴向量
    y_axis_magnitude = np.sqrt(y_axis_x**2 + y_axis_y**2 + y_axis_z**2)
    y_axis_x /= y_axis_magnitude
    y_axis_y /= y_axis_magnitude
    y_axis_z /= y_axis_magnitude
    
    # 绘制运动坐标系原点
    origin_point.set_data([origin_x], [origin_y])
    origin_point.set_3d_properties([origin_z])
    
    # 绘制坐标轴（长度为R/2）
    axis_length = R / 2
    
    # x轴
    x_axis_end_x = origin_x + x_axis_x * axis_length
    x_axis_end_y = origin_y + x_axis_y * axis_length
    x_axis_end_z = origin_z + x_axis_z * axis_length
    x_axis_line.set_data([origin_x, x_axis_end_x], [origin_y, x_axis_end_y])
    x_axis_line.set_3d_properties([origin_z, x_axis_end_z])
    
    # y轴
    y_axis_end_x = origin_x + y_axis_x * axis_length
    y_axis_end_y = origin_y + y_axis_y * axis_length
    y_axis_end_z = origin_z + y_axis_z * axis_length
    y_axis_line.set_data([origin_x, y_axis_end_x], [origin_y, y_axis_end_y])
    y_axis_line.set_3d_properties([origin_z, y_axis_end_z])
    
    # z轴
    z_axis_end_x = origin_x + z_axis_x * axis_length
    z_axis_end_y = origin_y + z_axis_y * axis_length
    z_axis_end_z = origin_z + z_axis_z * axis_length
    z_axis_line.set_data([origin_x, z_axis_end_x], [origin_y, z_axis_end_y])
    z_axis_line.set_3d_properties([origin_z, z_axis_end_z])
    
    # 绘制径向指示线
    radial_end_x = origin_x + radial_x * axis_length
    radial_end_y = origin_y + radial_y * axis_length
    radial_end_z = origin_z + radial_z * axis_length
    radial_line.set_data([origin_x, radial_end_x], [origin_y, radial_end_y])
    radial_line.set_3d_properties([origin_z, radial_end_z])
    
    # 计算在运动坐标系中从原点指向圆心的向量
    # 由于圆心在世界坐标系原点，我们可以这样计算：
    vector_world = np.array([-origin_x, -origin_y, -origin_z])
    
    # 运动坐标系到世界坐标系的变换矩阵（旋转矩阵）
    R_matrix = np.array([
        [x_axis_x, y_axis_x, z_axis_x],
        [x_axis_y, y_axis_y, z_axis_y],
        [x_axis_z, y_axis_z, z_axis_z]
    ])
    
    # 将世界坐标系中的向量转换为运动坐标系中的向量
    R_matrix_inv = R_matrix.T
    vector_local = np.dot(R_matrix_inv, vector_world)
    
    # 在运动过程中保持vector_local不变，将其转换回世界坐标系
    vector_world_verification = np.dot(R_matrix, vector_local)
    vector_end_x = origin_x + vector_world_verification[0]
    vector_end_y = origin_y + vector_world_verification[1]
    vector_end_z = origin_z + vector_world_verification[2]
    
    # 绘制向量
    vector_line.set_data([origin_x, vector_end_x], [origin_y, vector_end_y])
    vector_line.set_3d_properties([origin_z, vector_end_z])
    
    # 绘制向量末端点
    vector_end_point.set_data([vector_end_x], [vector_end_y])
    vector_end_point.set_3d_properties([vector_end_z])
    
    return (ring_line, origin_point, x_axis_line, y_axis_line, z_axis_line, 
            vector_line, center_point, vector_end_point, radial_line)

# 创建动画
ani = FuncAnimation(fig, update, frames=num_frames, init_func=init,
                    interval=50, blit=True, repeat=True)

# 显示动画
plt.tight_layout()
plt.show()

# 可选：保存动画为GIF
# ani.save('coordinate_system_animation.gif', writer='pillow', fps=30)
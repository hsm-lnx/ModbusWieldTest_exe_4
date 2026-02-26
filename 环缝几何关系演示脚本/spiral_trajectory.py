import numpy as np
import matplotlib.pyplot as plt
from matplotlib import cm
from mpl_toolkits.mplot3d import Axes3D

# 设置中文字体
plt.rcParams["font.family"] = ["SimHei", "WenQuanYi Micro Hei", "Heiti TC"]
plt.rcParams["axes.unicode_minus"] = False  # 解决负号显示问题

# 参数设置
radius = 218  # 原点运动圆的半径（mm）
num_points = 360  # 轨迹点数量
angles = np.linspace(0, 2*np.pi, num_points)  # 角度数组（弧度）

# P点相对于原点的固定位置（P不在xy平面内，z坐标不为0）
x_p = 100  # x坐标（mm）
y_p = 50   # y坐标（mm）
z_p = 80   # z坐标（mm）- 不为0，所以P不在xy平面内

# 计算原点O的轨迹（在yz平面内顺时针运动的圆）
# 顺时针运动意味着角度增加时y和z的变化与标准逆时针方向相反
origin_y = radius * np.cos(angles)
origin_z = -radius * np.sin(angles)  # 负号实现顺时针运动
origin_x = np.zeros_like(angles)  # 原点始终在yz平面内，x坐标为0

# 计算点P的轨迹（相对于参考坐标系）
point_P_x = origin_x + x_p  # P点的x坐标 = 原点x坐标 + 相对x坐标
point_P_y = origin_y + y_p  # P点的y坐标 = 原点y坐标 + 相对y坐标
point_P_z = origin_z + z_p  # P点的z坐标 = 原点z坐标 + 相对z坐标

# 创建图形
fig = plt.figure(figsize=(12, 10))
ax = fig.add_subplot(111, projection='3d')

# 绘制原点O的轨迹（蓝色虚线）
ax.plot(origin_x, origin_y, origin_z, 'b--', label='原点O的轨迹（yz平面内顺时针圆）')

# 绘制点P的轨迹（红色实线）
ax.plot(point_P_x, point_P_y, point_P_z, 'r-', linewidth=2, label='点P的轨迹（空间螺旋线）')

# 标记初始位置
ax.scatter(origin_x[0], origin_y[0], origin_z[0], c='blue', s=100, marker='o', label='原点O初始位置')
ax.scatter(point_P_x[0], point_P_y[0], point_P_z[0], c='red', s=100, marker='o', label='点P初始位置')

# 绘制初始状态下P相对于O的位置关系
ax.plot([origin_x[0], point_P_x[0]], 
        [origin_y[0], point_P_y[0]], 
        [origin_z[0], point_P_z[0]], 
        'g-', linestyle='dashed', label='P相对于O的位置向量')

# 标记末端位置
ax.scatter(origin_x[-1], origin_y[-1], origin_z[-1], c='cyan', s=80, marker='^', label='原点O末端位置')
ax.scatter(point_P_x[-1], point_P_y[-1], point_P_z[-1], c='magenta', s=80, marker='^', label='点P末端位置')

# 绘制坐标轴
ax.plot([-200, 300], [0, 0], [0, 0], 'k-', alpha=0.5)
ax.plot([0, 0], [-300, 300], [0, 0], 'k-', alpha=0.5)
ax.plot([0, 0], [0, 0], [-300, 300], 'k-', alpha=0.5)

# 添加坐标轴标签
ax.set_xlabel('X轴 (mm)')
ax.set_ylabel('Y轴 (mm)')
ax.set_zlabel('Z轴 (mm)')

# 设置坐标轴范围一致，以便更好地观察3D效果
max_range = max(np.ptp(point_P_x), np.ptp(point_P_y), np.ptp(point_P_z)) * 0.6
mid_x = np.mean(point_P_x)
mid_y = np.mean(point_P_y)
mid_z = np.mean(point_P_z)
ax.set_xlim(mid_x - max_range, mid_x + max_range)
ax.set_ylim(mid_y - max_range, mid_y + max_range)
ax.set_zlim(mid_z - max_range, mid_z + max_range)

# 添加标题和图例
ax.set_title('点P的空间螺旋线轨迹（原点沿yz平面内圆顺时针运动）')
ax.legend(loc='upper right')

# 添加网格线
ax.grid(True, alpha=0.3)

# 调整视角以便更好地观察yz平面内的运动
ax.view_init(elev=30, azim=45)

# 显示图形
plt.tight_layout()
plt.show()
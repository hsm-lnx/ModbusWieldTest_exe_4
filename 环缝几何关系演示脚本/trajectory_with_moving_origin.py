import numpy as np
import matplotlib.pyplot as plt
from mpl_toolkits.mplot3d import Axes3D

# 设置中文字体支持
plt.rcParams["font.family"] = ["SimHei", "WenQuanYi Micro Hei", "Heiti TC"]
plt.rcParams["axes.unicode_minus"] = False  # 解决负号显示问题

# 创建3D图形
fig = plt.figure(figsize=(12, 10))
ax = fig.add_subplot(111, projection='3d')

# 设置坐标轴范围和标签
ax.set_xlim(-400, 400)
ax.set_ylim(-400, 400)
ax.set_zlim(-200, 200)
ax.set_xlabel('X轴 (mm)')
ax.set_ylabel('Y轴 (mm)')
ax.set_zlabel('Z轴 (mm)')
ax.set_title('坐标系原点沿圆周运动时定点的轨迹')

# 参数设置
R = 218  # 原点运动的圆半径(mm)
angles = np.linspace(0, 4 * np.pi, 500)  # 0到720度，500个点

# 点P在动坐标系中的相对位置(mm)
x_p, y_p, z_p = 50, 30, 80  # 可调整这个值观察不同效果

# 计算动坐标系原点O'的轨迹
O_prime_x = R * np.cos(angles)
O_prime_y = R * np.sin(angles)
O_prime_z = np.zeros_like(angles)  # 原点在xy平面内运动

# 计算点P在参考坐标系中的轨迹
P_x = O_prime_x + x_p
P_y = O_prime_y + y_p
P_z = O_prime_z + z_p

# 绘制轨迹
# 1. 绘制动坐标系原点的轨迹（蓝色）
ax.plot(O_prime_x, O_prime_y, O_prime_z, 'b--', linewidth=2, label='坐标系原点O\'的轨迹')

# 2. 绘制点P的轨迹（红色）
ax.plot(P_x, P_y, P_z, 'r-', linewidth=3, label='点P的轨迹')

# 3. 标记初始位置
ax.scatter(O_prime_x[0], O_prime_y[0], O_prime_z[0], color='blue', s=100, label='O\'初始位置')
ax.scatter(P_x[0], P_y[0], P_z[0], color='red', s=100, label='P初始位置')

# 4. 标记一些中间位置并绘制连线，展示相对位置关系
for i in range(0, len(angles), 50):
    # 绘制从O'到P的连线，表示相对位置
    ax.plot([O_prime_x[i], P_x[i]], 
            [O_prime_y[i], P_y[i]], 
            [O_prime_z[i], P_z[i]], 
            'g-', alpha=0.6)
    
    # 标记O'和P的位置
    ax.scatter(O_prime_x[i], O_prime_y[i], O_prime_z[i], color='blue', s=30)
    ax.scatter(P_x[i], P_y[i], P_z[i], color='red', s=30)

# 5. 绘制参考坐标系原点
ax.scatter(0, 0, 0, color='black', s=150, marker='o', label='参考坐标系原点O')

# 添加图例
ax.legend(loc='upper right')

# 添加说明文本
textstr = f"相对位置: P在O'坐标系中的坐标为({x_p}, {y_p}, {z_p})mm\n"
textstr += f"运动半径: 坐标系原点O'沿半径{R}mm的圆运动"
plt.figtext(0.5, 0.01, textstr, ha='center', fontsize=11, bbox=dict(facecolor='white', alpha=0.8))

# 调整视角
ax.view_init(elev=30, azim=45)

# 显示网格
ax.grid(True, alpha=0.3)

# 保存图形（可选）
# plt.savefig('moving_origin_trajectory.png', dpi=300, bbox_inches='tight')

# 显示图形
plt.tight_layout()
plt.show()
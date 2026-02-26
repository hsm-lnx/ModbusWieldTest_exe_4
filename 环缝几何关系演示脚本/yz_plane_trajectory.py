import numpy as np
import matplotlib.pyplot as plt
from matplotlib.patches import Circle

# 设置中文字体支持
plt.rcParams["font.family"] = ["SimHei", "WenQuanYi Micro Hei", "Heiti TC"]
plt.rcParams["axes.unicode_minus"] = False  # 解决负号显示问题

# 创建图形和坐标轴
fig, ax = plt.subplots(figsize=(8, 8))

# 设置坐标轴范围和标签
ax.set_xlim(-150, 150)
ax.set_ylim(-150, 150)
ax.set_aspect('equal')  # 保持坐标轴比例相等
ax.set_xlabel('Y轴')
ax.set_ylabel('Z轴')
ax.set_title('点在YZ平面内的旋转轨迹（坐标系绕X轴旋转）')

# 绘制网格线
ax.grid(True, linestyle='--', alpha=0.7)

# 定义初始点坐标（假设原始点坐标为(0, 100, 0)）
original_y = 100.0
original_z = 0.0

# 计算不同旋转角度下的点坐标
angles = np.linspace(0, 2 * np.pi, 100)  # 0到360度，100个点

y_coords = []
z_coords = []

for angle in angles:
    # 应用旋转矩阵计算新的Y和Z坐标
    new_y = original_y * np.cos(angle) - original_z * np.sin(angle)
    new_z = original_y * np.sin(angle) + original_z * np.cos(angle)
    
    y_coords.append(new_y)
    z_coords.append(new_z)

# 绘制轨迹
ax.plot(y_coords, z_coords, 'b-', linewidth=2, label='旋转轨迹')

# 绘制初始点
ax.plot(original_y, original_z, 'ro', markersize=8, label='初始点')

# 绘制终点（与初始点相同，形成闭合圆）
ax.plot(y_coords[-1], z_coords[-1], 'go', markersize=6, label='终点')

# 绘制一些中间点并标注角度
for i in range(0, len(angles), 20):
    angle_deg = np.degrees(angles[i])
    ax.plot(y_coords[i], z_coords[i], 'mo', markersize=5)
    ax.annotate(f'{angle_deg:.0f}°', 
                xy=(y_coords[i], z_coords[i]), 
                xytext=(10, 10), 
                textcoords='offset points', 
                fontsize=9, 
                arrowprops=dict(arrowstyle='->', connectionstyle='arc3,rad=.2'))

# 添加数学公式说明
formula_text = r"""旋转矩阵公式：
$y' = y·cos(θ) - z·sin(θ)$
$z' = y·sin(θ) + z·cos(θ)$"""
plt.figtext(0.5, 0.01, formula_text, ha='center', fontsize=10, bbox=dict(facecolor='white', alpha=0.8))

# 添加图例
plt.legend(loc='upper right')

# 保存图形（可选）
# plt.savefig('yz_plane_rotation_trajectory.png', dpi=300, bbox_inches='tight')

# 显示图形
plt.tight_layout()
plt.show()
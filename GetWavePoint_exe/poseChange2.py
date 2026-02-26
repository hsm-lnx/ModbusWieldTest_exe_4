import math
import numpy as np
import matplotlib.pyplot as plt
from pylab import mpl

# 设置显示中文字体
mpl.rcParams["font.sans-serif"] = ["SimHei"]
mpl.rcParams['axes.unicode_minus'] = False  # 解决负号显示问题

class Pose: #对应robot.state.Pose
    def __init__(self, x=0.0, y=0.0, z=0.0, rx=0.0, ry=0.0, rz=0.0):
        self.x = x
        self.y = y
        self.z = z
        self.rx = rx  # 绕X轴旋转角度 (度)
        self.ry = ry  # 绕Y轴旋转角度 (度)
        self.rz = rz  # 绕Z轴旋转角度 (度)

    def __repr__(self):
        """返回位姿的字符串表示"""
        return f"Pose(x={self.x:.2f}, y={self.y:.2f}, z={self.z:.2f}, rx={self.rx:.2f}, ry={self.ry:.2f}, rz={self.rz:.2f})"

def euler_to_rotation_matrix(rx, ry, rz, order='zyx'):  #对应pix2World eulerToRotationMatrix
    # 将角度转换为弧度
    rx_rad = np.radians(rx)
    ry_rad = np.radians(ry)
    rz_rad = np.radians(rz)

    # 绕X轴的旋转矩阵
    Rx = np.array([
        [1, 0, 0],
        [0, np.cos(rx_rad), -np.sin(rx_rad)],
        [0, np.sin(rx_rad), np.cos(rx_rad)]
    ])

    # 绕Y轴的旋转矩阵
    Ry = np.array([
        [np.cos(ry_rad), 0, np.sin(ry_rad)],
        [0, 1, 0],
        [-np.sin(ry_rad), 0, np.cos(ry_rad)]
    ])

    # 绕Z轴的旋转矩阵
    Rz = np.array([
        [np.cos(rz_rad), -np.sin(rz_rad), 0],
        [np.sin(rz_rad), np.cos(rz_rad), 0],
        [0, 0, 1]
    ])

    # 按指定顺序组合旋转矩阵 (Rz * Ry * Rx)
    if order == 'zyx':
        R = Rz @ Ry @ Rx  # 矩阵乘法
    else:
        raise ValueError("仅支持'zyx'旋转顺序")
    return R

def rotation_matrix_to_euler(R, order='zyx'):   #对应pix2World rotationMatrixToEuler
    if order != 'zyx':
        raise ValueError("仅支持'zyx'旋转顺序")

    # 处理万向锁情况 (当cos(ry)接近0时)
    if abs(R[2, 0]) > 0.9999:
        # 万向锁情况
        rz = 0.0
        if R[2, 0] < 0:  # ry = 90°
            ry = 90.0
            rx = np.degrees(np.arctan2(-R[0, 1], -R[0, 2]))
        else:  # ry = -90°
            ry = -90.0
            rx = np.degrees(np.arctan2(R[0, 1], R[0, 2]))
    else:
        # 一般情况
        ry = -np.degrees(np.arcsin(R[2, 0]))
        rx = np.degrees(np.arctan2(R[2, 1], R[2, 2]))
        rz = np.degrees(np.arctan2(R[1, 0], R[0, 0]))
    return rx, ry, rz

def givens_rotation_to_z(vector):     #对应pix2World rotationMatrixToZAxis
    v = vector / np.linalg.norm(vector)

    # 选择参考向量用于构建坐标系
    # 避免使用与目标向量接近的参考向量
    if abs(v[0]) < 0.6 and abs(v[1]) < 0.6:
        ref = np.array([0, 0, 1])  # 如果向量不接近Z轴，使用Z轴作为参考
    else:
        ref = np.array([1, 0, 0])  # 否则使用X轴作为参考

    # 构建正交坐标系:
    # 1. 新Z轴 = 归一化后的输入向量
    # 2. 新Y轴 = (新Z轴 × 参考向量) 然后归一化
    # 3. 新X轴 = (新Y轴 × 新Z轴) 自动归一化和正交
    y_axis = np.cross(v, ref)
    y_axis /= np.linalg.norm(y_axis)  # 归一化
    x_axis = np.cross(y_axis, v)     # 自动归一化

    # 构建旋转矩阵: 列向量分别为X, Y, Z轴
    return np.vstack((x_axis, y_axis, v)).T

def vector_rotation_metric(original_vec, new_vec):
    """
    计算两个向量之间的旋转度量-点积
    """
    # 归一化向量 实际上本身就是单位向量，再次归一化
    original_vec = original_vec / np.linalg.norm(original_vec)
    new_vec = new_vec / np.linalg.norm(new_vec)

    # 计算点积
    dot_product = np.dot(original_vec, new_vec)

    # 转换为角度
    return dot_product

def find_optimal_rz_adjust(R_temp, R2_current, steps=int(360/1)):
    """
    遍历360°角，步长360/step，找到令投影最大的z_adjust
    这里z轴已固定，不影响度量变化，仅需计算x y轴
    """
    best_rz_adjust = 0
    max_total_dot = float('inf')
    R_final_temp = np.copy(R_temp)

    # 提取原始坐标轴向量-即旋转矩阵对应列
    rx,ry,rz = rotation_matrix_to_euler(R2_current, order='zyx')

    # 尝试不同的rz_adjust值
    for i in range(steps):
        # 候选rz_adjust值 (-180°到180°之间)
        candidate = (i / steps) * 360 - 180

        # 绕Z轴的旋转矩阵
        rz_rad = np.radians(candidate)
        Rz = np.array([
            [np.cos(rz_rad), -np.sin(rz_rad), 0],
            [np.sin(rz_rad), np.cos(rz_rad), 0],
            [0, 0, 1]
        ])

        # 应用Z轴旋转调整
        R_final = R_temp @ Rz
        rx_new, ry_new, rz_new = rotation_matrix_to_euler(R_final, order='zyx')

        # 计算各轴的变化度量
        total_dot = abs(rx_new-rx) + 0.5*abs(ry_new-ry)+0.5*abs(rz_new-rz)  #+ 0.1 * z_change

        # 更新最优解
        if total_dot < max_total_dot:
            max_total_dot = total_dot
            best_rz_adjust = candidate
            R_final_temp = R_final
    rx_new, ry_new, rz_new = rotation_matrix_to_euler(R_final_temp)
    best_angles = (rx_new, ry_new, rz_new)

    return best_rz_adjust, max_total_dot, best_angles

def transform_to_point_at(P1, P2, center_local=(0, 0, 100)):    #对应pix2World calculateNewOrientation
    """
    变换P2使其Z轴指向P1坐标系中的中心点
    参数:
        P1: 第一个工具坐标系位姿
        P2: 第二个工具坐标系位姿
        center_local: 在P1坐标系中的中心点位置 (x, y, z)
    返回:
        P2_new: 变换后的P2位姿
        C: 中心点在基坐标系中的位置
    """
    # 计算P1的旋转矩阵
    R1 = euler_to_rotation_matrix(P1.rx, P1.ry, P1.rz)

    # 中心点在P1坐标系中的位置
    C_local = np.array(center_local)

    # 将中心点转换到基坐标系: C = R1 * C_local + P1.position
    C = R1 @ C_local + np.array([P1.x, P1.y, P1.z])

    # 计算从P2位置指向中心点C的向量 (基坐标系中)
    vec_base = C - np.array([P2.x, P2.y, P2.z])

    # 获取P2当前的旋转矩阵 (将点从P2坐标系变换到基坐标系)
    R2_current = euler_to_rotation_matrix(P2.rx, P2.ry, P2.rz)

    # 关键修正：将基坐标系中的向量转换到P2坐标系中
    vec_R2 = R2_current.T @ vec_base

    # 计算将P2坐标系的Z轴对齐到此向量的旋转矩阵
    R_align = givens_rotation_to_z(vec_R2)

    # 计算新的旋转矩阵: 当前旋转与对齐旋转的组合
    R_temp = R2_current @ R_align

    # 寻找最优的rz_adjust值，最小化轴向量变化
    rz_adjust, max_total_dot, new_angles = find_optimal_rz_adjust(R_temp, R2_current)

    # 获取最终欧拉角
    rx_new, ry_new, rz_new = new_angles

    # 创建新位姿 (位置不变，方向更新)
    P2_new = Pose(P2.x, P2.y, P2.z, rx_new, ry_new, rz_new)

    print(f"最优rz_adjust = {rz_adjust:.2f}°, 总向量投影 = {max_total_dot:.2f}°")

    return P2_new, C

def plot_coordinate_system(ax, pose, color, label, scale=50):
    """
    在3D坐标系中绘制位姿

    参数:
        ax: matplotlib 3D坐标轴对象
        pose: 要绘制的位姿
        color: 坐标系颜色
        label: 坐标系标签
        scale: 坐标轴长度
    """
    # 获取旋转矩阵和位置
    R = euler_to_rotation_matrix(pose.rx, pose.ry, pose.rz)
    pos = np.array([pose.x, pose.y, pose.z])

    # 计算坐标轴方向向量
    x_axis = R @ np.array([scale, 0, 0])
    y_axis = R @ np.array([0, scale, 0])
    z_axis = R @ np.array([0, 0, scale])

    # 绘制坐标轴 (使用不同线型和线宽)
    ax.quiver(*pos, *x_axis, color=color, linewidth=1.5, linestyle='-', label=f'{label} X轴')
    ax.quiver(*pos, *y_axis, color=color, linewidth=1.5, linestyle='--', label=f'{label} Y轴')
    ax.quiver(*pos, *z_axis, color=color, linewidth=3.0, linestyle='-', label=f'{label} Z轴')

    # 在Z轴末端添加标签 (突出显示Z轴)
    z_end = pos + z_axis
    offset = z_axis * 0.15  # 偏移量使标签不重叠
    ax.text(*(z_end + offset), f"Z:{label}", color=color, fontsize=10, fontweight='bold')

    # 在原点附近添加坐标系标签
    ax.text(*(pos - np.array([0, 0, 10])), f"{label}坐标系", color=color, fontsize=9)

def visualize_poses(P1, P2, P2_new, C, title):
    """
    可视化原始和变换后的位姿配置

    参数:
        P1, P2: 原始位姿
        P2_new: 变换后的P2位姿
        C: 中心点坐标
        title: 图表标题
    """
    fig = plt.figure(figsize=(16, 8))
    fig.suptitle(title, fontsize=18, fontweight='bold')

    # ====================== 原始配置图 ======================
    ax1 = fig.add_subplot(121, projection='3d')
    ax1.set_title('原始配置', fontsize=14)

    # 绘制坐标系
    plot_coordinate_system(ax1, Pose(0,0,0), 'black', '基座')  # 基坐标系
    plot_coordinate_system(ax1, P1, 'blue', 'P1')              # P1坐标系
    plot_coordinate_system(ax1, P2, 'red', 'P2')               # P2坐标系

    # 绘制中心点和指向中心的向量
    ax1.scatter(*C, s=200, c='purple', marker='*', label='中心点C')
    ax1.plot([P2.x, C[0]], [P2.y, C[1]], [P2.z, C[2]],
             'm--', linewidth=1.5, label='指向中心点的向量')

    # 绘制原始P2的Z轴方向
    R2 = euler_to_rotation_matrix(P2.rx, P2.ry, P2.rz)
    z_axis_orig = R2 @ np.array([0, 0, 150]) + np.array([P2.x, P2.y, P2.z])
    ax1.plot([P2.x, z_axis_orig[0]], [P2.y, z_axis_orig[1]], [P2.z, z_axis_orig[2]],
             'r-', linewidth=2.0, alpha=0.7, label='P2的Z轴方向')

    # 设置坐标轴属性
    setup_axes(ax1)

    # 添加说明文本
    ax1.text2D(0.05, 0.95, "原始状态: P2的Z轴未指向中心点C", transform=ax1.transAxes,
               fontsize=11, bbox=dict(facecolor='white', alpha=0.8))

    # ====================== 变换后配置图 ======================
    ax2 = fig.add_subplot(122, projection='3d')
    ax2.set_title('变换后配置', fontsize=14)

    # 绘制坐标系
    plot_coordinate_system(ax2, Pose(0,0,0), 'black', '基座')   # 基坐标系
    plot_coordinate_system(ax2, P1, 'blue', 'P1')               # P1坐标系
    plot_coordinate_system(ax2, P2_new, 'green', 'P2_new')      # 变换后的P2坐标系

    # 绘制中心点
    ax2.scatter(*C, s=200, c='purple', marker='*', label='中心点C')

    # 绘制从P2_new到中心点的向量
    ax2.plot([P2_new.x, C[0]], [P2_new.y, C[1]], [P2_new.z, C[2]],
             'm--', linewidth=1.5, label='指向中心点的向量')

    # 高亮显示P2_new的Z轴 (延伸以展示指向关系)
    R_new = euler_to_rotation_matrix(P2_new.rx, P2_new.ry, P2_new.rz)
    z_axis_new = R_new @ np.array([0, 0, 150]) + np.array([P2_new.x, P2_new.y, P2_new.z])
    ax2.plot([P2_new.x, z_axis_new[0]], [P2_new.y, z_axis_new[1]], [P2_new.z, z_axis_new[2]],
             'c-', linewidth=2.5, alpha=0.7, label='P2_new的Z轴方向')

    # 添加从Z轴末端到中心点的连线（验证指向准确性）
    ax2.plot([z_axis_new[0], C[0]], [z_axis_new[1], C[1]], [z_axis_new[2], C[2]],
             'y:', linewidth=1.0, label='Z轴指向验证')

    # 设置坐标轴属性
    setup_axes(ax2)

    # 添加说明文本
    ax2.text2D(0.05, 0.95, "变换后: P2_new的Z轴指向中心点C", transform=ax2.transAxes,
               fontsize=11, bbox=dict(facecolor='white', alpha=0.8))

    # 调整布局并显示
    plt.tight_layout(rect=[0, 0.03, 1, 0.95])
    plt.subplots_adjust(bottom=0.1)
    plt.show()

def setup_axes(ax):
    """
    配置3D坐标轴的显示属性

    参数:
        ax: matplotlib 3D坐标轴对象
    """
    # 设置坐标轴标签
    ax.set_xlabel('X轴', fontweight='bold', fontsize=12)
    ax.set_ylabel('Y轴', fontweight='bold', fontsize=12)
    ax.set_zlabel('Z轴', fontweight='bold', fontsize=12)

    # 设置坐标轴范围
    max_range = 60
    ax.set_xlim(-600, max_range)
    ax.set_ylim(-600, max_range)
    ax.set_zlim(-600, max_range)

    # 设置视角
    ax.view_init(elev=25, azim=-40)

    # 设置网格和背景
    ax.grid(True, linestyle='--', alpha=0.7)
    ax.xaxis.pane.fill = False
    ax.yaxis.pane.fill = False
    ax.zaxis.pane.fill = False
    ax.xaxis.pane.set_edgecolor('w')
    ax.yaxis.pane.set_edgecolor('w')
    ax.zaxis.pane.set_edgecolor('w')

    # 添加浅色背景平面
    ax.xaxis.pane.set_alpha(0.1)
    ax.yaxis.pane.set_alpha(0.1)
    ax.zaxis.pane.set_alpha(0.1)

    # 创建无重复标签的图例
    handles, labels = ax.get_legend_handles_labels()
    unique_labels = dict(zip(labels, handles))
    ax.legend(unique_labels.values(), unique_labels.keys(), loc='upper right', fontsize=9)

# ====================== 示例使用 ======================
if __name__ == "__main__":
    # 定义初始位姿 输入弧度，便于从机械臂获取输入用于测试
    P1 = Pose(x=-269.46, y=-85.86, z=-320.41, rx=2.36, ry=-0.78, rz=2.73)
    P2 = Pose(x=-292.437, y=-97.538, z=-362.443, rx=P1.rx, ry=P1.ry, rz=P1.rz)
    P1.rx = P1.rx/math.pi*180
    P1.ry = P1.ry/math.pi*180
    P1.rz = P1.rz/math.pi*180
    P2.rx = P2.rx/math.pi*180
    P2.ry = P2.ry/math.pi*180
    P2.rz = P2.rz/math.pi*180

    print("原始P1位姿:", P1)
    print("原始P2位姿:", P2)

    # 变换P2使其Z轴指向中心点
    P2_new, center_point = transform_to_point_at(P1, P2, center_local=(0, 0, 100))

    print("中心点坐标(基坐标系):", center_point)

    # 计算变换后的Z轴方向向量
    R_new = euler_to_rotation_matrix(P2_new.rx, P2_new.ry, P2_new.rz)
    z_direction = R_new @ np.array([0, 0, 1])

    # 计算从P2_new指向中心点的向量
    vec_to_center = center_point - np.array([P2_new.x, P2_new.y, P2_new.z])
    vec_to_center_norm = vec_to_center / np.linalg.norm(vec_to_center)

    # 计算两个向量的夹角（验证准确性）
    angle = 0.000
    if not np.allclose(z_direction, vec_to_center_norm, atol=1e-6):
        angle = np.degrees(np.arccos(np.clip(np.dot(z_direction, vec_to_center_norm), -1.0, 1.0)))
    print(f"\n验证结果：变换后Z轴与指向中心点向量的夹角 = {angle:.4f}°")

    # 可视化结果
    print("\n生成可视化图表...")
    visualize_poses(P1, P2, P2_new, center_point, "工具坐标系位姿转换：Z轴指向中心点")

    P2_new.rx /=180/math.pi
    P2_new.ry /=180/math.pi
    P2_new.rz /=180/math.pi
    print("\n变换后P2位姿:", P2_new)
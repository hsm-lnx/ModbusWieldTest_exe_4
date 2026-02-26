# src/path_generator.py

"""
焊接路径生成核心算法模块。

此模块是项目的“大脑”，负责根据处理后的焊缝几何信息（由四点定义），
生成一条平滑、自适应的6D机器人焊接路径。它能够处理由装配误差导致的
焊缝底部错位问题，并能在路径中精确编码工艺参数，如两侧独立的边缘停留时间。
"""
import numpy as np
from scipy.spatial.transform import Rotation as R, Slerp


def _calculate_virtual_b_points(points_lb: np.ndarray, points_rb: np.ndarray) -> np.ndarray:
    """
    (内部辅助函数) 根据左右底部点，计算出一条虚拟的底部中心线。
    这条中心线作为姿态插值的基准，通过球面线性插值(Slerp)确保姿态平滑过渡，
    有效解决了因焊缝底部错位可能导致的姿态突变问题。

    Args:
        points_lb (np.ndarray): 左侧底部点序列 (N, 6)，单位为毫米/度。
        points_rb (np.ndarray): 右侧底部点序列 (N, 6)，单位为毫米/度。

    Returns:
        np.ndarray: 虚拟底部中心线的位姿序列 (N, 6)，单位为毫米/度。
    """
    virtual_b_poses = []
    for i in range(len(points_lb)):
        pos_lb, pos_rb = points_lb[i, :3], points_rb[i, :3]
        # 将欧拉角转换为旋转对象，以便进行插值
        rot_lb, rot_rb = R.from_euler('xyz', [points_lb[i, 3:6], points_rb[i, 3:6]], degrees=True)

        # 位置取算术平均值
        virtual_pos = (pos_lb + pos_rb) / 2.0

        # 姿态使用Slerp进行球面线性插值，这是处理旋转最稳健的方法，可避免万向节锁
        slerp = Slerp([0, 1], R.concatenate([rot_lb, rot_rb]))
        virtual_rot = slerp(0.5)
        virtual_euler = virtual_rot.as_euler('xyz', degrees=True)

        virtual_b_poses.append(np.concatenate([virtual_pos, virtual_euler]))
    return np.array(virtual_b_poses)


def generate_sine_wave_path(seam_points: dict, frequency: float, vertical_fill_ratio: float,
                            points_per_cycle: int, dwell_time_right_s: float = 0.0,
                            dwell_time_left_s: float = 0.0) -> tuple[list, np.ndarray, np.ndarray]:
    """
    沿着3D焊缝生成一条智能、自适应且连续的正弦摆动路径，并编码停留时间。

    Args:
        seam_points (dict): 包含'LT', 'RT', 'LB', 'RB'四组扫描点的字典。
        frequency (float): 摆动频率（每毫米路径长度内的周期数）。
        vertical_fill_ratio (float): 焊缝的垂直填充率 (0.0=底部, 1.0=顶部)。
        points_per_cycle (int): 每个摆动周期的点数，必须是4的倍数。
        dwell_time_right_s (float): 在摆动右侧边缘的停留时间（秒）。
        dwell_time_left_s (float): 在摆动左侧边缘的停留时间（秒）。

    Returns:
        tuple: 一个包含三个元素的元组：
            - [0] (list): 最终生成的路径数据列表。
            - [1] (np.ndarray): 摆动路径所围绕的基准中心线的位置点云。
            - [2] (np.ndarray): 用于姿态插值的虚拟底部中心关键帧。
    """
    if points_per_cycle % 4 != 0:
        raise ValueError("points_per_cycle 必须是4的倍数，以确保能精确标记边缘点。")

    fill_ratio = max(0.0, min(1.0, vertical_fill_ratio))
    points_LT, points_RT = seam_points['LT'], seam_points['RT']
    points_LB, points_RB = seam_points['LB'], seam_points['RB']
    points_B_virtual = _calculate_virtual_b_points(points_LB, points_RB)

    weld_path_data = []
    base_path_positions = []

    right_dwell_index = points_per_cycle // 4
    left_dwell_index = points_per_cycle * 3 // 4

    # 引入全局点计数器，以确保摆动轨迹在段与段之间相位连续，避免路径断点
    global_point_index = 0

    # 遍历每一段由相邻扫描点定义的焊缝
    for i in range(len(points_B_virtual) - 1):
        start_pose, end_pose = points_B_virtual[i], points_B_virtual[i + 1]
        key_rotations = R.from_euler('xyz', [start_pose[3:6], end_pose[3:6]], degrees=True)
        slerp = Slerp([0, 1], key_rotations)

        segment_length = np.linalg.norm(end_pose[:3] - start_pose[:3])
        num_cycles_in_segment = segment_length * frequency
        total_points_in_segment = int(round(num_cycles_in_segment * points_per_cycle))

        if total_points_in_segment == 0:
            continue

        # 在当前段内生成摆动点
        for j in range(total_points_in_segment):
            t = j / total_points_in_segment

            # 线性插值计算当前位置的焊缝四个角点
            interp_lt_pos = points_LT[i, :3] + t * (points_LT[i + 1, :3] - points_LT[i, :3])
            interp_rt_pos = points_RT[i, :3] + t * (points_RT[i + 1, :3] - points_RT[i, :3])
            interp_lb_pos = points_LB[i, :3] + t * (points_LB[i + 1, :3] - points_LB[i, :3])
            interp_rb_pos = points_RB[i, :3] + t * (points_RB[i + 1, :3] - points_RB[i, :3])

            # 根据填充率计算摆动中心线的位置
            interp_b_mid_pos = (interp_lb_pos + interp_rb_pos) / 2.0
            interp_t_mid_pos = (interp_lt_pos + interp_rt_pos) / 2.0
            current_base_point_pos = interp_b_mid_pos + fill_ratio * (interp_t_mid_pos - interp_b_mid_pos)
            base_path_positions.append(current_base_point_pos)

            # 动态计算摆动幅度和方向
            top_width = np.linalg.norm(interp_rt_pos - interp_lt_pos)
            effective_ratio_for_amplitude = 0.3 if fill_ratio < 0.3 else fill_ratio
            dynamic_amplitude = (effective_ratio_for_amplitude * top_width) / 2.0
            move_direction = end_pose[:3] - start_pose[:3]
            move_direction_normalized = move_direction / np.linalg.norm(move_direction)
            current_swing_vec = interp_rt_pos - interp_lt_pos
            # 使用向量投影确保摆动方向严格垂直于焊缝前进方向
            proj = np.dot(current_swing_vec, move_direction_normalized) * move_direction_normalized
            orthogonal_swing_vec = current_swing_vec - proj
            orthogonal_swing_vec_normalized = orthogonal_swing_vec / np.linalg.norm(orthogonal_swing_vec)

            # 使用全局计数器计算相位，确保连续性
            phase = 2 * np.pi * (global_point_index / points_per_cycle)
            sine_offset = dynamic_amplitude * np.sin(phase)
            final_point_pos = current_base_point_pos + sine_offset * orthogonal_swing_vec_normalized

            # 根据在周期内的位置分配停留时间
            current_dwell_time = 0.0
            point_index_in_cycle = global_point_index % points_per_cycle
            if point_index_in_cycle == right_dwell_index:
                current_dwell_time = dwell_time_right_s
            elif point_index_in_cycle == left_dwell_index:
                current_dwell_time = dwell_time_left_s

            # 插值计算当前点的姿态
            interp_rotation = slerp(t)
            interp_euler = interp_rotation.as_euler('xyz', degrees=True)

            final_point_pose = np.concatenate((final_point_pos, interp_euler))
            weld_path_data.append({
                "pose": final_point_pose.tolist(),
                "dwell_time": current_dwell_time
            })

            global_point_index += 1

    # 添加最后一个路径点以确保路径在几何上闭合到终点
    final_pose_euler = points_B_virtual[-1, 3:6]
    final_point_pos = (points_LB[-1, :3] + points_RB[-1, :3]) / 2.0 + fill_ratio * \
                      (((points_LT[-1, :3] + points_RT[-1, :3]) / 2.0) - (
                              (points_LB[-1, :3] + points_RB[-1, :3]) / 2.0))
    weld_path_data.append({
        "pose": np.concatenate((final_point_pos, final_pose_euler)).tolist(),
        "dwell_time": 0.0
    })
    base_path_positions.append(final_point_pos)

    return weld_path_data, np.array(base_path_positions), points_B_virtual

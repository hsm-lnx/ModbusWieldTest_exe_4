# src/path_generator.py

"""
焊接路径生成核心算法模块。

此模块负责根据焊缝的几何信息（由四点定义），生成一条平滑、自适应的
6D机器人焊接路径。它能够处理由装配误差导致的焊缝底部错位问题。
"""
import numpy as np
import os
from scipy.spatial.transform import Rotation as R, Slerp
from src.data_loader import save_weld_path_to_json


def _calculate_virtual_b_points(points_lb: np.ndarray, points_rb: np.ndarray, points_lt: np.ndarray, points_rt: np.ndarray, adjust_direction: str = 'none') -> np.ndarray:
    """
    (内部辅助函数) 根据左右底部点，计算出一条虚拟的底部中心线。

    支持三种位置模式：
    - 'none': LB和RB的中点(默认)
    - 'left': LB到LT的0.4倍距离处
    - 'right': RB到RT的0.4倍距离处

    Args:
        points_lb (np.ndarray): 左侧底部(LB)点云，形状 (N, 6)
        points_rb (np.ndarray): 右侧底部(RB)点云，形状 (N, 6)
        points_lt (np.ndarray): 左侧顶部(LT)点云，形状 (N, 6)
        points_rt (np.ndarray): 右侧顶部(RT)点云，形状 (N, 6)
        adjust_direction (str): 调整方向，可选值: 'none'|'left'|'right'

    Returns:
        np.ndarray: 虚拟底部中心线的位姿点云，形状 (N, 6)
    """
    virtual_b_poses = []
    for i in range(len(points_lb)):
        pos_lb, pos_rb = points_lb[i, :3], points_rb[i, :3]
        pos_lt, pos_rt = points_lt[i, :3], points_rt[i, :3]  # 获取LT和RT点位置
        # 将欧拉角转换为Rotation对象，方便进行后续的四元数运算。
        rot_lb, rot_rb = R.from_euler('ZYX', [points_lb[i, 3:6], points_rb[i, 3:6]], degrees=True)

        # 计算位置的中点。
        # 计算位置：根据adjust_point决定是中点还是LB到LT的0.3倍距离
        if adjust_direction == 'left':
            virtual_pos = pos_lb + 0.8 * (pos_lt - pos_lb)  
            # LB到LT的0.4倍
        elif adjust_direction == 'right':
            virtual_pos = pos_rb + 0.8 * (pos_rt - pos_rb)  
            # RB到RT的0.4倍
        else:
            virtual_pos = (pos_lb + pos_rb) / 2.0  
            # 默认中点

        # 创建一个Slerp插值器，用于在两个姿态之间找到最短、最平滑的旋转路径。
        slerp = Slerp([0, 1], R.concatenate([rot_lb, rot_rb]))
        # 通过在0.5位置进行插值，获得两个姿态的中间姿态。
        virtual_rot = slerp(0.5)
        # 将计算出的姿态转换回欧拉角，以便存储和使用。
        virtual_euler = virtual_rot.as_euler('ZYX', degrees=True)

        # 合并位置和姿态，形成一个完整的6D位姿点。
        virtual_b_poses.append(np.concatenate([virtual_pos, virtual_euler]))

    return np.array(virtual_b_poses)


def generate_sine_wave_path(seam_points: dict, frequency: float, vertical_fill_ratio: float, density: int = 10, adjust_direction: str = 'none',route_num: str = '') -> \
        tuple[np.ndarray, np.ndarray, np.ndarray]:
    """
    沿着3D错位焊缝生成一条智能的、自适应的正弦摆动路径。

    此函数是项目的核心。它接收由四点定义的焊缝几何信息，并根据给定的“垂直填充率”
    参数，自动计算出摆动路径的中心线（基准线）和摆动幅度。同时，它通过对计算出的
    “虚拟底部中心线”的姿态进行球面线性插值(Slerp)，来确保每个路径点姿态的平滑性。

    Args:
        seam_points (dict): 包含'LT', 'RT', 'LB', 'RB'四组扫描点的字典。
        frequency (float): 摆动频率，即每单位长度内正弦波的周期数。
        vertical_fill_ratio (float): 焊缝的垂直填充率，一个从0.0到1.0的数值。
                                     0.0代表在焊缝根部摆动，1.0代表在盖面处摆动。
        density (int): 路径点生成密度。在每两个原始扫描点之间插入的计算点数量。

    Returns:
        tuple[np.ndarray, np.ndarray, np.ndarray]: 一个包含三个元素的元组：
            - [0]: 最终生成的摆动路径位姿点云 (N, 6)，格式为[x,y,z,rx,ry,rz]。
            - [1]: 摆动路径所围绕的基准中心线的位置点云 (M, 3)，主要用于可视化。
            - [2]: 用于姿态插值的虚拟底部中心关键帧 (K, 6)，用于可视化验证。
    """
    # 规范化填充率，确保其值在[0.0, 1.0]的闭区间内。
    fill_ratio = max(0.0, min(1.0, vertical_fill_ratio))

    # 从输入字典中获取各组位姿点。
    points_LT = seam_points['LT']
    points_RT = seam_points['RT']
    points_LB = seam_points['LB']
    points_RB = seam_points['RB']

    # 步骤1：计算虚拟底部中心线，作为后续所有姿态规划的基准。
    points_B_virtual = _calculate_virtual_b_points(
        points_lb=points_LB,
        points_rb=points_RB,
        points_lt=points_LT,  # 新增LT点参数
        points_rt=points_RT,  # 新增RT点参数
        adjust_direction=adjust_direction
    )

    # 初始化用于存储最终路径点和基准线的列表。
    swing_path_with_pose = []
    base_path_positions = []
    total_distance = 0.0  # 用于精确计算正弦波相位。

    # 步骤2：遍历所有焊缝分段（即每两个相邻的扫描截面之间）。
    for i in range(len(points_B_virtual) - 1):
        # 计算当前段的长度
        segment_length = np.linalg.norm(points_B_virtual[i + 1, :3] - points_B_virtual[i, :3])
        
        # 基于频率计算当前段需要的点数，每个周期使用9个点，但避免相邻周期重复
        points_per_cycle = 9  # 每个周期9个点
        total_cycles_in_segment = segment_length * frequency
        
        # 计算点数时，考虑周期重叠问题
        if total_cycles_in_segment >= 1.0:
            # 对于完整周期数大于等于1的情况，每个完整周期只算8个点(最后一个点与下一个周期第一个点重合)
            num_full_cycles = int(total_cycles_in_segment)
            fractional_part = total_cycles_in_segment - num_full_cycles
            # 完整周期使用8个点，加上部分周期的点数（根据比例计算）
            num_points_in_segment = max(2, num_full_cycles * 8 + max(1, int(fractional_part * points_per_cycle)))
        else:
            # 对于小于一个完整周期的情况，根据比例计算点数
            num_points_in_segment = max(2, max(1, int(total_cycles_in_segment * points_per_cycle)))

        # --- 姿态插值准备 ---
        # 提取当前段起止点的姿态(欧拉角)，这些姿态来自虚拟底部中心线。
        start_euler = points_B_virtual[i, 3:6]
        end_euler = points_B_virtual[i + 1, 3:6]
        # 创建Slerp插值器，用于在本段内生成平滑的过渡姿态。
        key_rotations = R.from_euler('ZYX', [start_euler, end_euler], degrees=True)
        slerp = Slerp([0, 1], key_rotations)

        # 步骤3：在分段内进行基于频率的插值，生成平滑路径。
        for j in range(num_points_in_segment):
            # t 是当前插值点在分段内的位置比例 (从 0.0 到 1.0)。
            t = j / (num_points_in_segment - 1) if num_points_in_segment > 1 else 0

            # --- 位置计算 ---
            # 1. 对所有四类原始扫描点的位置进行线性插值。
            interp_lt_pos = points_LT[i, :3] + t * (points_LT[i + 1, :3] - points_LT[i, :3])
            interp_rt_pos = points_RT[i, :3] + t * (points_RT[i + 1, :3] - points_RT[i, :3])
            interp_lb_pos = points_LB[i, :3] + t * (points_LB[i + 1, :3] - points_LB[i, :3])
            interp_rb_pos = points_RB[i, :3] + t * (points_RB[i + 1, :3] - points_RB[i, :3])

            # 2. 计算当前插值点的虚拟底部中心和顶部中心。
            interp_b_mid_pos = (interp_lb_pos + interp_rb_pos) / 2.0
            interp_t_mid_pos = (interp_lt_pos + interp_rt_pos) / 2.0

            # 3. 根据填充率，计算摆动路径的“基准点”位置。
            # 这是路径的中心，它会在焊缝的根部和盖面之间移动。
            current_base_point_pos = interp_b_mid_pos + fill_ratio * (interp_t_mid_pos - interp_b_mid_pos)
            base_path_positions.append(current_base_point_pos)

            # 4. 动态计算摆动幅度和方向。
            # 摆动幅度与焊缝开口宽度和填充率相关。
            top_width = np.linalg.norm(interp_rt_pos - interp_lt_pos)
            # 当填充率较低时，使用一个较小的固定比例来避免过小的摆幅。
            effective_ratio_for_amplitude = 0.3 if fill_ratio < 0.3 and fill_ratio > 0 else fill_ratio
            dynamic_amplitude = (effective_ratio_for_amplitude * top_width) / 2.0

            # 摆动方向被定义为垂直于机器人前进方向的、沿着焊缝开口的向量。
            move_direction = points_B_virtual[i + 1, :3] - points_B_virtual[i, :3]
            if np.linalg.norm(move_direction) > 1e-6:
                move_direction_normalized = move_direction / np.linalg.norm(move_direction)
                current_swing_vec = interp_rt_pos - interp_lt_pos # 顶部向量
                # 使用投影法找到垂直于前进方向的分量。
                proj = np.dot(current_swing_vec, move_direction_normalized) * move_direction_normalized
                orthogonal_swing_vec = current_swing_vec - proj
                if np.linalg.norm(orthogonal_swing_vec) > 1e-6:
                    orthogonal_swing_vec_normalized = orthogonal_swing_vec / np.linalg.norm(orthogonal_swing_vec)
                else:
                    orthogonal_swing_vec_normalized = np.array([0, 0, 1])  # 默认方向
            else:
                orthogonal_swing_vec_normalized = np.array([0, 0, 1])  # 默认方向

            # 5. 计算最终的摆动点位置。
            # 计算沿路径的总距离，用于正弦函数的相位角。
            dist_along_path = total_distance + t * segment_length
            # 计算正弦偏移量。
            sine_offset = dynamic_amplitude * np.sin(2 * np.pi * frequency * dist_along_path)
            # 将正弦偏移量应用到基准点上，得到最终的路径点位置。
            final_point_pos = current_base_point_pos + sine_offset * orthogonal_swing_vec_normalized

            # --- 姿态计算 ---
            # 使用Slerp插值器和比例因子t来获得当前点的平滑旋转姿态。
            interp_rotation = slerp(t)
            # 将旋转对象转换为欧拉角，以便输出。
            interp_euler = interp_rotation.as_euler('ZYX', degrees=True)

            # --- 合并 ---
            # 将计算出的最终位置和姿态合并为一个6D位姿点。
            final_point_with_pose = np.concatenate((final_point_pos, interp_euler))
            swing_path_with_pose.append(final_point_with_pose)

        # 在处理完一个分段后，更新已走过的总距离。
        total_distance += segment_length

    # 步骤4：确保路径不为空
    if not swing_path_with_pose and points_B_virtual.size > 0:
        # 添加最后一个路径点，以确保路径的平滑结束和闭合。
        final_pose_euler = points_B_virtual[-1, 3:6]
        final_point_pos = (points_LB[-1, :3] + points_RB[-1, :3]) / 2.0  # 使用底部中心作为终点位置
        swing_path_with_pose.append(np.concatenate((final_point_pos, final_pose_euler)))
        base_path_positions.append(final_point_pos)

    # 添加保存文件的逻辑
    output_json_file = f"generated_weld_path/{route_num}.json"  # 可根据需要调整路径
    save_weld_path_to_json(np.array(swing_path_with_pose), output_json_file)
    print(f"已保存正弦波路径到 {output_json_file}")
    
    return np.array(swing_path_with_pose), np.array(base_path_positions), points_B_virtual


def match_fill_ratio(value):
    """将浮点数转换为字符串并匹配模式"""
    # 格式化为两位小数字符串
    str_value = f"{value:.2f}"
    
    # 定义映射关系
    patterns = {
        "0.08": "standard",
        "0.60": "standard", 
        "0.30": "swapped",
        "0.90": "swapped"
    }
    
    return patterns.get(str_value, "standard")


def generate_zigzag_path(seam_points: dict, frequency: float, vertical_fill_ratio: float,
                         dwell_points: int = 3, density: int = 10, adjust_direction: str = 'none',wield_side: str = 'midstrait',route_num: str = '') -> tuple[np.ndarray, np.ndarray, np.ndarray]:
    """
    生成带有边缘停留的折返摆动路径
    轨迹模式：
        G_{i-1} → F_{i+1} → F_i → G_{i+1} → G_i → F_{i+2} → F_{i+1} → G_{i+2} → ...

    其中：
        G = 波谷
        F = 波峰
        i = 周期索引

    Args:
        为便于调用，这里放了两个实际上用不到的传参
    """
    fill_ratio = max(0.0, min(1.0, vertical_fill_ratio))

    # 获取输入点
    points_LT = seam_points['LT']
    points_RT = seam_points['RT']
    points_LB = seam_points['LB']
    points_RB = seam_points['RB']

    # 计算虚拟底部中心线
    points_B_virtual = _calculate_virtual_b_points(        
        points_lb=points_LB,
        points_rb=points_RB,
        points_lt=points_LT,  # 新增LT点参数
        points_rt=points_RT,  # 新增RT点参数
        adjust_direction=adjust_direction)

    # 初始化存储
    swing_path_with_pose = []
    base_path_positions = []

    # 计算总长度和分段向量
    segment_vectors = []
    total_length = 0.0
    for i in range(len(points_B_virtual) - 1):
        vec = points_B_virtual[i + 1, :3] - points_B_virtual[i, :3]
        length = np.linalg.norm(vec)
        segment_vectors.append((vec, length))
        total_length += length

    # 计算总周期数
    total_cycles = total_length * frequency

    # 生成关键点列表 (每个点包含位置和姿态信息)
    key_points = []  # 每个元素: (s, base_point, G_pos, F_pos, segment_idx, t)

    # 计算每个关键点
    for seg_idx in range(len(segment_vectors)):
        move_vector, seg_length = segment_vectors[seg_idx]
        move_direction = move_vector / seg_length

        # 计算本分段内的关键点数量
        num_key_points = max(1, int(seg_length * frequency))

        for k in range(num_key_points):
            t = k / num_key_points

            # 计算当前点在分段中的位置
            s_local = t * seg_length
            s_global = sum(sl for _, sl in segment_vectors[:seg_idx]) + s_local

            # 插值四组点
            interp_lt = points_LT[seg_idx, :3] + t * (points_LT[seg_idx + 1, :3] - points_LT[seg_idx, :3])
            interp_rt = points_RT[seg_idx, :3] + t * (points_RT[seg_idx + 1, :3] - points_RT[seg_idx, :3])
            interp_lb = points_LB[seg_idx, :3] + t * (points_LB[seg_idx + 1, :3] - points_LB[seg_idx, :3])
            interp_rb = points_RB[seg_idx, :3] + t * (points_RB[seg_idx + 1, :3] - points_RB[seg_idx, :3])

            # 计算基准点
            b_mid = (interp_lb + interp_rb) / 2.0
            t_mid = (interp_lt + interp_rt) / 2.0
            base_point = b_mid + fill_ratio * (t_mid - b_mid)

            # 计算摆动方向
            top_vector = interp_rt - interp_lt
            proj = np.dot(top_vector, move_direction) * move_direction
            swing_vector = top_vector - proj
            if np.linalg.norm(swing_vector) < 1e-6:
                swing_dir = np.array([0, 0, 0])
            else:
                swing_dir = swing_vector / np.linalg.norm(swing_vector)

            # 计算摆幅
            top_width = np.linalg.norm(interp_rt - interp_lt)
            effective_ratio = 0.3 if fill_ratio < 0.3 and fill_ratio > 0 else fill_ratio
            amplitude = (effective_ratio * top_width) / 2.0

            # 波谷和波峰位置
            G_pos = base_point - amplitude * swing_dir
            F_pos = base_point + amplitude * swing_dir

            # 姿态插值
            start_euler = points_B_virtual[seg_idx, 3:6]
            end_euler = points_B_virtual[seg_idx + 1, 3:6] if seg_idx + 1 < len(points_B_virtual) else start_euler
            key_rotations = R.from_euler('ZYX', [start_euler, end_euler], degrees=True)
            slerp = Slerp([0, 1], key_rotations)
            interp_rot = slerp(t)
            interp_euler = interp_rot.as_euler('ZYX', degrees=True)

            key_points.append({
                's': s_global,
                'base_point': base_point,
                'G_pos': G_pos,
                'F_pos': F_pos,
                'segment_idx': seg_idx,
                't': t,
                'euler': interp_euler
            })

    # 如果没有关键点，直接返回空路径
    if not key_points:
        return np.array([]), np.array([]), points_B_virtual

    # 按弧长排序关键点
    key_points.sort(key=lambda x: x['s'])

    # 生成路径序列 - 修复多次折返问题
    path_sequence = []

    # 确保至少有一个关键点
    if len(key_points) > 0:
        # 添加起始点 (第一个波谷)
        path_sequence.append(('G', 0))

    # 生成完整路径序列 - 修复问题
    # 模式: G_{i-1} → F_{i+1} → F_i → G_{i+1} → G_i → F_{i+2} → F_{i+1} → G_{i+2} → ...
    if wield_side == 'midstrait':
        for i in range(len(key_points)):
            if i + 1 < len(key_points):
                pattern = match_fill_ratio(vertical_fill_ratio)
                if pattern == "standard":
                    # 添加一组四个点实现折返
                    path_sequence.append(('F', i + 1))  # F_{i+1}
                    path_sequence.append(('F', i))      # F_i
                    path_sequence.append(('G', i + 1))  # G_{i+1}
                    path_sequence.append(('G', i))      # G_i
                elif pattern == "swapped":
                    # F与G对调：G→G→F→F
                    path_sequence.append(('G', i + 1))  # G_{i+1}
                    path_sequence.append(('G', i))      # G_i
                    path_sequence.append(('F', i + 1))  # F_{i+1}
                    path_sequence.append(('F', i))      # F_i
                else:
                    # 默认情况：保持原始顺序
                    path_sequence.append(('F', i + 1))  # F_{i+1}
                    path_sequence.append(('F', i))      # F_i
                    path_sequence.append(('G', i + 1))  # G_{i+1}
                    path_sequence.append(('G', i))      # G_i
    elif wield_side == 'lftstrait':
        for i in range(len(key_points)):
            if i + 2 < len(key_points):
                # 添加一组四个点实现折返
                path_sequence.append(('F', i+1))  # F_{i+1}
                path_sequence.append(('F', i))      # F_i
                path_sequence.append(('G', i+1))  # G_{i+1}
               

 
    elif wield_side == 'rgtstrait':
        for i in range(len(key_points)):
            if i + 2 < len(key_points):
                # 添加一组四个点实现折返
                path_sequence.append(('G', i+1))  # G_{i+1}
                path_sequence.append(('G', i))      # G_i
                path_sequence.append(('F', i+1))  # F_{i+1}


    # 生成最终路径点 - 直接输出关键点，不再插值
    for point_type, idx in path_sequence:
        point_data = key_points[idx]
        pos = point_data['G_pos'] if point_type == 'G' else point_data['F_pos']

        # 添加当前关键点
        swing_path_with_pose.append(np.concatenate([pos, point_data['euler']]))
        base_path_positions.append(point_data['base_point'])

    # 添加最后一个点确保完整覆盖
    if key_points:
        last_point = key_points[-1]
        swing_path_with_pose.append(np.concatenate([last_point['G_pos'], last_point['euler']]))
        base_path_positions.append(last_point['base_point'])

    # 添加保存文件的逻辑
    output_json_file = f"generated_weld_path/{route_num}.json"  # 可根据需要调整路径
    save_weld_path_to_json(np.array(swing_path_with_pose), output_json_file)
    print(f"已保存锯齿波路径到 {output_json_file}")

    return np.array(swing_path_with_pose), np.array(base_path_positions), points_B_virtual


def average_frames_to_single(frames_data: dict, vertical_fill_ratio: float, density: int, round_wave: str) -> tuple[np.ndarray, np.ndarray, np.ndarray]:

    """
    将一系列帧数据的位置和姿态进行平均处理，归纳为一帧数据，然后生成摆动路径。

    Args:
        frames_data (dict): 包含多帧数据的字典，格式与`seam_points`相同，
                            应包含'LT', 'RT', 'LB', 'RB'等键，每个键对应一个形状为(N, 6)的数组。
        frequency (float): 摆动频率，即每单位长度内正弦波的周期数。
        vertical_fill_ratio (float): 焊缝的垂直填充率，一个从0.0到1.0的数值。
                                     0.0代表在焊缝根部摆动，1.0代表在盖面处摆动。
        density (int): 密度参数，每帧数据生成的路径点数。

    Returns:
        tuple[np.ndarray, np.ndarray, np.ndarray]: 一个包含三个元素的元组：
            - [0]: 最终生成的摆动路径位姿点云 (N, 6)，格式为[x,y,z,rx,ry,rz]。
            - [1]: 摆动路径所围绕的基准中心线的位置点云 (M, 3)，主要用于可视化。
            - [2]: 平均后的单帧数据点 (4, 6)，包含LT, RT, LB, RB四个点。
    """
    # 规范化填充率
    fill_ratio = max(0.0, min(1.0, vertical_fill_ratio))

    # 计算平均后的单帧数据
    avg_frame = {}
    for point_type in ['LT', 'RT', 'LB', 'RB']:
        if point_type not in frames_data or len(frames_data[point_type]) == 0:
            raise ValueError(f"缺少有效数据: {point_type}")

        points = frames_data[point_type]
        # 计算位置的算术平均值
        avg_position = np.mean(points[:, :3], axis=0)

        # 计算姿态的球面平均值（使用四元数）
        rotations = R.from_euler('ZYX', points[:, 3:6], degrees=True)
        avg_rotation = rotations.mean()
        avg_euler = avg_rotation.as_euler('ZYX', degrees=True)

        # 组合平均后的位置和姿态
        avg_frame[point_type] = np.concatenate([avg_position, avg_euler])

    # 将平均帧转换为数组形式，便于后续处理
    avg_points = np.array([
        avg_frame['LT'],
        avg_frame['RT'],
        avg_frame['LB'],
        avg_frame['RB']
    ])

    # 创建在y轴方向前后2mm的两个帧
    # 前2mm帧（y+2mm）
    front_frame = {}
    # 后2mm帧（y-2mm）
    back_frame = {}
    
    for point_type in ['LT', 'RT', 'LB', 'RB']:
        # 复制平均帧的位置和姿态
        front_position = avg_frame[point_type][:3].copy()
        back_position = avg_frame[point_type][:3].copy()
        
        # 在前帧的y轴方向加2mm
        front_position[1] += 0.003
        # 在后帧的y轴方向减2mm
        back_position[1] -= 0.003
        
        # 组合新的位置和原始姿态
        front_frame[point_type] = np.concatenate([front_position, avg_frame[point_type][3:]])
        back_frame[point_type] = np.concatenate([back_position, avg_frame[point_type][3:]])

    #中间、前后三帧上分别找摆动点
    # 使用相似三角形原理找到对应的两个点
    # 中间点
    lb_to_lt = avg_frame['LT'][:3] - avg_frame['LB'][:3]
    point_a = avg_frame['LB'][:3] + fill_ratio * lb_to_lt
    # 从RB到RT的边上找到点B
    rb_to_rt = avg_frame['RT'][:3] - avg_frame['RB'][:3]
    point_b = avg_frame['RB'][:3] + fill_ratio * rb_to_rt
    # 计算基准点（两点连线的中点）
    base_point = (point_a + point_b) / 2.0

    # 前2mm帧上的点
    lb_to_lt1 = front_frame['LT'][:3] - front_frame['LB'][:3]
    point_a1 = front_frame['LB'][:3] + fill_ratio * lb_to_lt1
    # 从RB到RT的边上找到点B
    rb_to_rt1 = front_frame['RT'][:3] - front_frame['RB'][:3]
    point_b1 = front_frame['RB'][:3] + fill_ratio * rb_to_rt1
    # 计算基准点（两点连线的中点）
    base_point1 = (point_a1 + point_b1) / 2.0

    # 后2mm帧上的点
    lb_to_lt2 = back_frame['LT'][:3] - back_frame['LB'][:3]
    point_a2 = back_frame['LB'][:3] + fill_ratio * lb_to_lt2
    # 从RB到RT的边上找到点B
    rb_to_rt2 = back_frame['RT'][:3] - back_frame['RB'][:3]
    point_b2 = back_frame['RB'][:3] + fill_ratio * rb_to_rt2
    # 计算基准点（两点连线的中点）
    base_point2 = (point_a2 + point_b2) / 2.0

    # 初始化用于存储最终路径点和基准线的列表
    swing_path_with_pose = []
    base_path_positions = []

    # 计算总帧数
    num_frames = len(frames_data['LT']) if 'LT' in frames_data else 0
    total_points_needed = num_frames * density

    # 生成摆动路径 - 简单地在point_a和point_b之间来回切换
    if round_wave == '8':
        for i in range(total_points_needed):
            if i + 1 < total_points_needed:
                swing_path_with_pose.append(np.concatenate([point_a1, avg_frame['LT'][3:6]]))
                swing_path_with_pose.append(np.concatenate([point_a2, avg_frame['LT'][3:6]]))
                swing_path_with_pose.append(np.concatenate([point_b1, avg_frame['LT'][3:6]]))
                swing_path_with_pose.append(np.concatenate([point_b2, avg_frame['LT'][3:6]]))

                base_path_positions.append(base_point1)
                base_path_positions.append(base_point)
                base_path_positions.append(base_point2)
    elif round_wave == 's':
        for i in range(total_points_needed):
            if i + 1 < total_points_needed:
                swing_path_with_pose.append(np.concatenate([point_a, avg_frame['LT'][3:6]]))
                swing_path_with_pose.append(np.concatenate([point_b, avg_frame['LT'][3:6]]))
                base_path_positions.append(base_point)
    elif round_wave == 'lrl':
        for i in range(total_points_needed):
            if i + 1 < total_points_needed:
                swing_path_with_pose.append(np.concatenate([point_a1, avg_frame['LT'][3:6]]))
                swing_path_with_pose.append(np.concatenate([base_point2, avg_frame['LT'][3:6]]))
                swing_path_with_pose.append(np.concatenate([point_b1, avg_frame['LT'][3:6]]))
                swing_path_with_pose.append(np.concatenate([base_point2, avg_frame['LT'][3:6]]))
                base_path_positions.append(base_point1)
                base_path_positions.append(base_point)
                base_path_positions.append(base_point2)
    elif round_wave == 'rlr':
        for i in range(total_points_needed):
            if i + 1 < total_points_needed:
                swing_path_with_pose.append(np.concatenate([point_a2, avg_frame['LT'][3:6]]))
                swing_path_with_pose.append(np.concatenate([base_point1, avg_frame['LT'][3:6]]))
                swing_path_with_pose.append(np.concatenate([point_b2, avg_frame['LT'][3:6]]))
                swing_path_with_pose.append(np.concatenate([base_point1, avg_frame['LT'][3:6]]))
                base_path_positions.append(base_point2)
                base_path_positions.append(base_point)
                base_path_positions.append(base_point1)

    # 返回结果
    return np.array(swing_path_with_pose), np.array(base_path_positions), avg_points


def generate_figure_eight_path(frames_data: dict, vertical_fill_ratio: float, density: int, repeat_count: int = 1) -> tuple[np.ndarray, np.ndarray, list[np.ndarray]]:
    """
    将传入的轨迹帧序列凝练成两帧数据，然后在两帧数据对应的四个关键点上做8字形运动，最后不断重复生成执行轨迹。

    Args:
        frames_data (dict): 包含多帧数据的字典，格式与`seam_points`相同，
                            应包含'LT', 'RT', 'LB', 'RB'等键，每个键对应一个形状为(N, 6)的数组。
        vertical_fill_ratio (float): 焊缝的垂直填充率，一个从0.0到1.0的数值。
        density (int): 密度参数，每帧数据生成的路径点数。
        repeat_count (int): 轨迹重复次数，默认为1。

    Returns:
        tuple[np.ndarray, np.ndarray, list[np.ndarray]]: 一个包含三个元素的元组：
            - [0]: 最终生成的8字形运动路径位姿点云 (N, 6)，格式为[x,y,z,rx,ry,rz]。
            - [1]: 8字形路径所围绕的基准中心线的位置点云 (M, 3)，主要用于可视化。
            - [2]: 凝练后的两帧数据点列表，每帧包含LT, RT, LB, RB四个点。
    """
    # 规范化填充率
    fill_ratio = max(0.0, min(1.0, vertical_fill_ratio))

    # 获取总帧数
    num_frames = len(frames_data['LT']) if 'LT' in frames_data else 0
    if num_frames < 2:
        raise ValueError("至少需要2帧数据才能凝练成两帧")

    # 将帧数据分成两部分
    mid_index = num_frames // 2
    frames_part1 = {k: v[:mid_index] for k, v in frames_data.items()}
    frames_part2 = {k: v[mid_index:] for k, v in frames_data.items()}

    # 计算两部分的平均帧数据
    avg_frames = []
    for frames in [frames_part1, frames_part2]:
        avg_frame = {}
        for point_type in ['LT', 'RT', 'LB', 'RB']:
            if point_type not in frames or len(frames[point_type]) == 0:
                raise ValueError(f"缺少有效数据: {point_type}")

            points = frames[point_type]
            # 计算位置的算术平均值
            avg_position = np.mean(points[:, :3], axis=0)

            # 计算姿态的球面平均值（使用四元数）
            rotations = R.from_euler('ZYX', points[:, 3:6], degrees=True)
            avg_rotation = rotations.mean()
            avg_euler = avg_rotation.as_euler('ZYX', degrees=True)

            # 组合平均后的位置和姿态
            avg_frame[point_type] = np.concatenate([avg_position, avg_euler])

        # 将平均帧转换为数组形式，便于后续处理
        avg_points = np.array([
            avg_frame['LT'],
            avg_frame['RT'],
            avg_frame['LB'],
            avg_frame['RB']
        ])
        avg_frames.append(avg_points)

    # 为两帧数据分别计算对应的点A和点B
    path_points = []
    base_points = []

    for avg_frame in avg_frames:
        # 从LB到LT的边上找到点A
        lb_to_lt = avg_frame[0, :3] - avg_frame[2, :3]
        point_a = avg_frame[2, :3] + fill_ratio * lb_to_lt

        # 从RB到RT的边上找到点B
        rb_to_rt = avg_frame[1, :3] - avg_frame[3, :3]
        point_b = avg_frame[3, :3] + fill_ratio * rb_to_rt

        path_points.extend([point_a, point_b])
        # 计算基准点（两点连线的中点）
        base_point = (point_a + point_b) / 2.0
        base_points.append(base_point)

    # 生成8字形运动轨迹
    figure_eight_path = []
    figure_eight_base = []

    # 计算每段轨迹的点数
    points_per_segment = density

    for _ in range(repeat_count):
        # 第一段：从第一帧的A点到第二帧的B点
        for i in range(points_per_segment):
            t = i / (points_per_segment - 1) if points_per_segment > 1 else 0
            x = path_points[0][0] * (1 - t) + path_points[3][0] * t
            y = path_points[0][1] * (1 - t) + path_points[3][1] * t
            z = path_points[0][2] * (1 - t) + path_points[3][2] * t
            position = np.array([x, y, z])
            # 使用第一帧的姿态
            pose = np.concatenate([position, avg_frames[0][0, 3:6]])
            figure_eight_path.append(pose)
            # 基准点使用两帧基准点的平均值
            base = (base_points[0] * (1 - t) + base_points[1] * t)
            figure_eight_base.append(base)

        # 第二段：从第二帧的B点到第二帧的A点
        for i in range(points_per_segment):
            t = i / (points_per_segment - 1) if points_per_segment > 1 else 0
            x = path_points[3][0] * (1 - t) + path_points[2][0] * t
            y = path_points[3][1] * (1 - t) + path_points[2][1] * t
            z = path_points[3][2] * (1 - t) + path_points[2][2] * t
            position = np.array([x, y, z])
            # 使用第二帧的姿态
            pose = np.concatenate([position, avg_frames[1][0, 3:6]])
            figure_eight_path.append(pose)
            base = (base_points[1] * (1 - t) + base_points[1] * t)  # 保持第二帧的基准点
            figure_eight_base.append(base)

        # 第三段：从第二帧的A点到第一帧的B点
        for i in range(points_per_segment):
            t = i / (points_per_segment - 1) if points_per_segment > 1 else 0
            x = path_points[2][0] * (1 - t) + path_points[1][0] * t
            y = path_points[2][1] * (1 - t) + path_points[1][1] * t
            z = path_points[2][2] * (1 - t) + path_points[1][2] * t
            position = np.array([x, y, z])
            # 使用第二帧的姿态
            pose = np.concatenate([position, avg_frames[1][0, 3:6]])
            figure_eight_path.append(pose)
            base = (base_points[1] * (1 - t) + base_points[0] * t)
            figure_eight_base.append(base)

        # 第四段：从第一帧的B点回到第一帧的A点
        for i in range(points_per_segment):
            t = i / (points_per_segment - 1) if points_per_segment > 1 else 0
            x = path_points[1][0] * (1 - t) + path_points[0][0] * t
            y = path_points[1][1] * (1 - t) + path_points[0][1] * t
            z = path_points[1][2] * (1 - t) + path_points[0][2] * t
            position = np.array([x, y, z])
            # 使用第一帧的姿态
            pose = np.concatenate([position, avg_frames[0][0, 3:6]])
            figure_eight_path.append(pose)
            base = (base_points[0] * (1 - t) + base_points[0] * t)  # 保持第一帧的基准点
            figure_eight_base.append(base)

    return np.array(figure_eight_path), np.array(figure_eight_base), avg_frames


# 环缝跟踪
def generate_circular_seam_path(seam_points: dict, frequency: float, vertical_fill_ratio: float, 
                              chuck_speed: float, pipe_radius: float, accumulated_Angle: float, targetAngle: float=0.0, adjust_direction: str = 'none', robot_volume: float = 0.0) -> tuple[np.ndarray, np.ndarray, np.ndarray]:
    """
    生成环缝焊接路径，处理卡盘转动时的焊缝跟踪
    
    Args:
        seam_points (dict): 包含'LT', 'RT', 'LB', 'RB'四组扫描点的字典
        frequency (float): 摆动频率，即每单位长度内的周期数
        vertical_fill_ratio (float): 焊缝的垂直填充率，0.0到1.0之间的数值
        chuck_speed (float): 卡盘转速，单位为转/分钟(r/min)
        pipe_radius (float): 管道半径（米）
        accumulated_Angle (float): 累积角度（度），0表示在卡盘正上方90°位置
        targetAngle (float): 目标角度（度）
        adjust_direction (str): 调整方向，可选值: 'none'|'left'|'right'
    
    Returns:
        tuple[np.ndarray, np.ndarray, np.ndarray, list]: 
            - [0]: 最终生成的摆动路径位姿点云 (N, 6)
            - [1]: 摆动路径所围绕的基准中心线的位置点云 (M, 3)
            - [2]: 用于姿态插值的虚拟底部中心关键帧 (K, 6)
            - [3]: 各段路径文件路径列表
    """
    fill_ratio = max(0.0, min(1.0, vertical_fill_ratio))
    
    # 获取输入点
    points_LT = seam_points['LT']
    points_RT = seam_points['RT']
    points_LB = seam_points['LB']
    points_RB = seam_points['RB']

    phase_diff_data = seam_points.get('phase_diff', None)
    
    # 如果phase_diff_data为None，创建默认的相位差数组（全为0）
    if phase_diff_data is None:
        phase_diff_data = np.zeros(len(points_LB))
    
    # 计算虚拟底部中心线
    points_B_virtual = _calculate_virtual_b_points(
        points_lb=points_LB,
        points_rb=points_RB,
        points_lt=points_LT,
        points_rt=points_RT,
        adjust_direction=adjust_direction
    )
    
    # 初始化存储
    swing_path_with_pose = []
    base_path_positions = []
    segment_files = []  # 存储各段路径文件路径
    
    # 确保输出目录存在
    output_dir = "d:/Qtfiles/ModbusWieldTest_exe_4/generated_round_weld_path"
    os.makedirs(output_dir, exist_ok=True)
    # 清空目录中的所有JSON文件
    try:
        for filename in os.listdir(output_dir):
            file_path = os.path.join(output_dir, filename)
            if os.path.isfile(file_path) and filename.endswith(".json"):
                os.remove(file_path)
                print(f"已删除旧文件: {file_path}")
    except Exception as e:
        print(f"清空目录时出错: {str(e)}")
        
    # 对于环缝，每个原始点代表5°的区间
    degrees_per_segment = 5.0
    
    # 遍历所有原始扫描点（每个点代表5°区间）
    for i in range(len(points_B_virtual)):
        # 使用当前点及其前后点进行三点拟合圆
        if i > 0 and i < len(points_B_virtual) - 1:
            # 将米转换为毫米进行计算，提高精度
            p1_mm = points_B_virtual[i-1, :3] * 1000
            p2_mm = points_B_virtual[i, :3] * 1000
            p3_mm = points_B_virtual[i+1, :3] * 1000
            
            try:
                # 计算圆心和半径（毫米单位）
                v1 = p2_mm - p1_mm
                v2 = p3_mm - p1_mm
                
                # 计算法向量和平面方程
                n = np.cross(v1, v2)
                n_len = np.linalg.norm(n)
                if n_len < 1e-3:  # 三点近似共线（毫米级阈值）
                    # 使用原始公式计算弧长（米）
                    arc_length = 2 * np.pi * pipe_radius * degrees_per_segment / 360.0
                else:
                    n = n / n_len
                    
                    # 计算圆心（毫米）
                    mid1 = (p1_mm + p2_mm) / 2.0
                    mid2 = (p1_mm + p3_mm) / 2.0
                    
                    a = v1
                    b = v2
                    c = mid2 - mid1
                    
                    # 解线性方程组
                    A = np.array([a, b]).reshape(2, 3)
                    ATA = A.T @ A
                    ATc = A.T @ c
                    
                    # 检查矩阵是否可逆
                    if np.linalg.det(ATA) > 1e-6:  # 毫米级行列式阈值
                        ts = np.linalg.solve(ATA, ATc)
                        # 修正圆心计算逻辑，确保垂直平分线正确
                        perpendicular_a = np.cross(n, a)
                        perpendicular_a = perpendicular_a / np.linalg.norm(perpendicular_a)
                        center_mm = mid1 + ts[0] * perpendicular_a * np.linalg.norm(a) / 2.0
                        
                        # 计算半径和圆心角
                        radius_mm = np.linalg.norm(p1_mm - center_mm)
                        vec1 = p1_mm - center_mm
                        vec2 = p3_mm - center_mm
                        # 使用安全的点积计算，避免数值误差导致的NaN
                        dot_product = np.clip(np.dot(vec1, vec2) / (np.linalg.norm(vec1) * np.linalg.norm(vec2)), -1.0, 1.0)
                        angle = np.arccos(dot_product)
                        
                        # 计算弧长（毫米）并转换回米
                        arc_length_mm = radius_mm * angle / 2.0  # 修正：原公式可能错误，这里计算的是p1到p3的半弧长
                        arc_length = arc_length_mm / 1000.0  # 转换回米
                    else:
                        # 矩阵不可逆，使用原始公式计算弧长
                        arc_length = 2 * np.pi * pipe_radius * degrees_per_segment / 360.0
            except:
                # 出现异常时使用原始公式计算弧长
                arc_length = 2 * np.pi * pipe_radius * degrees_per_segment / 360.0
        else:
            # 起点或终点，使用原始公式计算弧长
            arc_length = 2 * np.pi * pipe_radius * degrees_per_segment / 360.0

        # 如果计算的弧长过小或过大（可能是异常点），使用原始公式作为后备
        if arc_length < 1e-6 or arc_length > 2 * np.pi * pipe_radius * degrees_per_segment / 360.0 * 2:
            arc_length = 2 * np.pi * pipe_radius * degrees_per_segment / 360.0

        # 计算当前段的角度范围
        # 根据targetDir的正负决定角度增减方向
        angle_step = degrees_per_segment * np.sign(targetAngle) if targetAngle != 0 else 0.0
        segment_start_angle = accumulated_Angle + i * angle_step - phase_diff_data[i]
        segment_end_angle = segment_start_angle + angle_step - phase_diff_data[i]
        
        # 复制当前姿态用于5°区间内的所有插入点
        current_pose = points_B_virtual[i]
        current_LT = points_LT[i]
        current_RT = points_RT[i]
        current_LB = points_LB[i]
        current_RB = points_RB[i]
        
        # 计算基准点位置
        b_mid = (current_LB[:3] + current_RB[:3]) / 2.0
        t_mid = (current_LT[:3] + current_RT[:3]) / 2.0
        base_point = b_mid + fill_ratio * (t_mid - b_mid)
        
        # 计算摆动方向和幅度
        top_vector = current_RT[:3] - current_LT[:3]
        
        # 在环缝焊接中，摆动方向应该是沿着切线方向
        # 获取当前点位置
        current_position = points_B_virtual[i, :3]
        
        # 初始化切线方向
        tangent_direction = None
        
        # 如果有前后点，可以用三点法更准确地计算切线方向
        if i > 0 and i < len(points_B_virtual) - 1:
            # 中间点：使用前后点计算切线方向（三点法）
            prev_position = points_B_virtual[i-1, :3]
            next_position = points_B_virtual[i+1, :3]
            
            # 将坐标从米转换为毫米，提高计算精度
            current_position_mm = current_position * 1000
            prev_position_mm = prev_position * 1000
            next_position_mm = next_position * 1000
            
            # 计算前向和后向向量（毫米单位）
            forward_vector_mm = next_position_mm - current_position_mm
            backward_vector_mm = current_position_mm - prev_position_mm
            
            # 归一化向量
            forward_length = np.linalg.norm(forward_vector_mm)
            backward_length = np.linalg.norm(backward_vector_mm)
            
            if forward_length > 1e-6 and backward_length > 1e-6:  # 阈值调整为毫米级
                forward_vector_mm = forward_vector_mm / forward_length
                backward_vector_mm = backward_vector_mm / backward_length
                
                # 平均前后向量作为切线方向（三点法）
                tangent_direction_mm = (forward_vector_mm + backward_vector_mm) / 2.0
                tangent_length = np.linalg.norm(tangent_direction_mm)
                if tangent_length > 1e-6:  # 阈值调整为毫米级
                    tangent_direction_mm = tangent_direction_mm / tangent_length
                else:
                    # 退化情况，使用向前向量
                    tangent_direction_mm = forward_vector_mm
            elif forward_length > 1e-6:
                tangent_direction_mm = forward_vector_mm
            else:
                tangent_direction_mm = backward_vector_mm
            
            # 使用乘以0.001替代除以1000.0，精度损失更小
            # 并确保向量仍然归一化
            tangent_direction = tangent_direction_mm * 0.001
            tangent_length = np.linalg.norm(tangent_direction)
            if tangent_length > 1e-6:
                tangent_direction = tangent_direction / tangent_length
        else:
            # 起点或终点：优先使用角度拟合切向向量
            # 考虑焊枪相位比机械臂基座落后90°
            if i == 0:
                # 起点：使用accumulated_Angle - 90°计算焊枪相位
                gun_angle = accumulated_Angle - phase_diff_data[i]
            else:
                # 终点：使用accumulated_Angle + targetAngle - 90°计算焊枪相位
                gun_angle = accumulated_Angle + targetAngle - phase_diff_data[i]

            gun_angle = gun_angle % 360.0
            # 转换为弧度
            gun_angle_rad = np.radians(gun_angle)
            
            # 在yz平面上计算切线方向向量
            # 切线方向在yz平面内，垂直于径向
            # 根据设备坐标系：Y轴向右，Z轴向上，卡盘右侧水平为0°
            # 当焊枪在卡盘0°(Y轴正方向)时，切线方向为Z轴正方向
            # 当焊枪在卡盘90°(Z轴正方向)时，切线方向为Y轴负方向
            direction_factor = np.sign(targetAngle) if targetAngle != 0 else 0.0
            tangent_direction = np.array([
                0.0,  # x分量为0，因为在yz平面内
                -np.sin(gun_angle_rad) * direction_factor,  # y分量：-sin(θ)
                np.cos(gun_angle_rad) * direction_factor    # z分量：cos(θ)
            ])
            
            # 确保向量归一化
            tangent_length = np.linalg.norm(tangent_direction)
            if tangent_length > 1e-6:
                tangent_direction = tangent_direction / tangent_length
            else:
                tangent_direction = np.array([1, 0, 0])  # 默认方向
        
        # 使用切线方向作为摆动方向
        move_direction = tangent_direction
        
        # 将向量从米转换为毫米进行计算，提高精度
        top_vector_mm = top_vector * 1000
        move_direction_mm = move_direction.copy()  # 方向向量无需单位转换
        
        # 投影top_vector_mm到move_direction_mm上
        proj_mm = np.dot(top_vector_mm, move_direction_mm) * move_direction_mm
        swing_vector_mm = top_vector_mm - proj_mm
        
        if np.linalg.norm(swing_vector_mm) < 1e-3:  # 阈值调整为毫米级
            swing_dir_mm = top_vector_mm / np.linalg.norm(top_vector_mm)  # 默认方向
        else:
            swing_dir_mm = swing_vector_mm / np.linalg.norm(swing_vector_mm)
        
        # 计算摆幅（毫米单位）
        top_width_mm = np.linalg.norm(swing_vector_mm)
        amplitude_mm = (fill_ratio * top_width_mm) / 2.0
        
        # 转换回米单位
        swing_dir = swing_dir_mm.copy()  # 方向向量无需单位转换
        amplitude = amplitude_mm * 0.001
        
        # 初始化当前段的路径
        segment_path = []
        
        # 计算切线方向的单位向量
        tangent_dir = move_direction  # 移动方向即为切线方向
        
        # 将base_point从米转换为毫米进行计算
        SCALE_FACTOR_M_TO_MM = 1000.0
        SCALE_FACTOR_MM_TO_M = 0.001
        
        base_point_mm = base_point * SCALE_FACTOR_M_TO_MM
        amplitude_mm = amplitude * SCALE_FACTOR_M_TO_MM
        
        # 计算前后3mm的位置（直接使用毫米）
        front_offset_mm = 3.0 * tangent_dir  # 3毫米偏移
        back_offset_mm = -3.0 * tangent_dir  # -3毫米偏移
        
        # 计算前后平行位点（毫米单位）
        Fi_mm = base_point_mm + amplitude_mm * swing_dir + back_offset_mm
        Fi_plus_1_mm = base_point_mm + amplitude_mm * swing_dir + front_offset_mm
        Gi_mm = base_point_mm - amplitude_mm * swing_dir + back_offset_mm
        Gi_plus_1_mm = base_point_mm - amplitude_mm * swing_dir + front_offset_mm
        midi_mm = base_point_mm + back_offset_mm
        midi_plus_1_mm = base_point_mm + front_offset_mm
        midi_t_mm = base_point_mm +  amplitude_mm * swing_dir
        midi_b_mm = base_point_mm -  amplitude_mm * swing_dir
        
        # 转换回米单位
        Fi = Fi_mm * SCALE_FACTOR_MM_TO_M
        Fi_plus_1 = Fi_plus_1_mm * SCALE_FACTOR_MM_TO_M
        Gi = Gi_mm * SCALE_FACTOR_MM_TO_M
        Gi_plus_1 = Gi_plus_1_mm * SCALE_FACTOR_MM_TO_M
        midi = midi_mm * SCALE_FACTOR_MM_TO_M
        midi_plus_1 = midi_plus_1_mm * SCALE_FACTOR_MM_TO_M
        midi_t = midi_t_mm * SCALE_FACTOR_MM_TO_M
        midi_b = midi_b_mm * SCALE_FACTOR_MM_TO_M
        
        # 确定当前段应该使用的摆动模式
        # 将角度标准化到[0, 360]范围以匹配discwidget.cpp中的区域划分
        normalized_start_angle = segment_start_angle % 360
        normalized_end_angle = segment_end_angle % 360
            
        
        # 如果fill_ratio为0，则不需要插入点
        if fill_ratio == 0:
            # 只添加基准点         
            segment_point = np.concatenate([base_point, current_pose[3:6]])
            swing_path_with_pose.append(segment_point)
            segment_path.append(segment_point)
            base_path_positions.append(base_point)
            
        elif fill_ratio < 0.8:
            segment_point = np.concatenate([midi_t, current_pose[3:6]])
            swing_path_with_pose.append(segment_point)
            segment_path.append(segment_point)
            base_path_positions.append(base_point)
            
            segment_point = np.concatenate([base_point, current_pose[3:6]])
            swing_path_with_pose.append(segment_point)
            segment_path.append(segment_point)
            base_path_positions.append(base_point)
            
            segment_point = np.concatenate([midi_b, current_pose[3:6]])
            swing_path_with_pose.append(segment_point)
            segment_path.append(segment_point)
            base_path_positions.append(base_point)
            
            segment_point = np.concatenate([base_point, current_pose[3:6]])
            swing_path_with_pose.append(segment_point)
            segment_path.append(segment_point)
            base_path_positions.append(base_point)
            
        else:
            # fill_ratio > 0.1的情况，需要在切线方向前后相距4mm插入平行焊缝位点
            
            # 检查是否需要在本区间内切换摆动模式
            use_figure_eight = False
            use_triangle = False
            
            # 根据discwidget.cpp中的区域划分判断摆动模式
            eight_count = 0
            triangle_count = 0
            
            # 采样判断
            for angle_sample in np.linspace(normalized_start_angle, normalized_end_angle, 5):
                # 判断角度所属区域
                # 8字形摆动区域：1、6-8、9、14-16
                if (45 <= angle_sample < 90) or \
                (270 <= angle_sample < 300) or \
                (90 <= angle_sample < 135) or \
                (240 <= angle_sample < 270):
                    eight_count += 1
                else:
                    # 三角形摆动区域：2-5、10-13
                    triangle_count += 1

            if eight_count >= triangle_count:
                use_figure_eight = True
            else:
                use_triangle = True
            # 根据频率和弧长计算当前区间内的摆动周期数
            # frequency: 每单位长度内的周期数
            # 改进版本：同时考虑卡盘转速和机械臂末端线速度
            if chuck_speed > 0 and pipe_radius > 0:
                # 转换单位：将毫米/s转换为米/s
                robot_speed_m_per_s = robot_volume / 1000.0  # mm/s -> m/s
                
                # 计算卡盘运行该区间所需时间（秒）
                # 卡盘转速：转/分钟 -> 转/秒
                chuck_speed_rps = chuck_speed / 60.0  # r/min -> r/s
                # 5度区间占整个圆周的比例
                angle_ratio = 5.0 / 360.0
                # 卡盘运行该区间的时间（秒）
                segment_time = angle_ratio / chuck_speed_rps
                
                # 计算8字或三角形摆动轨迹的单个周期长度
                if use_figure_eight:
                    # 8字形摆动：计算Fi_plus_1->Fi->Gi_plus_1->Gi的总距离
                    fi_fi_plus1_dist = np.linalg.norm(Fi - Fi_plus_1)
                    fi_g_iplus1_dist = np.linalg.norm(Gi_plus_1 - Fi)
                    g_iplus1_gi_dist = np.linalg.norm(Gi - Gi_plus_1)
                    gi_f_iplus1_dist = np.linalg.norm(Fi_plus_1 - Gi)
                    cycle_length = fi_fi_plus1_dist + fi_g_iplus1_dist + g_iplus1_gi_dist + gi_f_iplus1_dist
                elif use_triangle:
                    # 三角形摆动：计算Fi->midi_plus_1->Gi->Fi的总距离
                    fi_midi_dist = np.linalg.norm(midi_plus_1 - Fi)
                    midi_gi_dist = np.linalg.norm(Gi - midi_plus_1)
                    gi_fi_dist = np.linalg.norm(Fi - Gi)
                    cycle_length = 2*(fi_midi_dist + midi_gi_dist)
                
                # 确保cycle_length不为0
                cycle_length = max(cycle_length, 1e-6)  # 防止除零错误
                
                # 计算在segment_time时间内，以robot_speed_m_per_s速度能完成的周期数
                # 同时结合frequency（单位距离的周期数）来调整
                cycles_in_segment = (segment_time * robot_speed_m_per_s) / cycle_length
                cycles_in_segment = int(cycles_in_segment) 

            else:
                # 回退到原始计算方法
                cycles_in_segment = 1

            # 确保至少有一个完整的摆动周期
            cycles_in_segment = 1
            # 根据摆动模式设置每个周期的点数
            if use_figure_eight:
                points_per_cycle = 4  # 8字形摆动每个周期4个点: Fi_plus_1->Fi_1->Gi_plus_1->Gi_1
            elif use_triangle:
                points_per_cycle = 4  # 三角形摆动每个周期3个点: Fi->midi_plus_1->Gi->midi_plus_1           
            
            # 在5°区间内生成摆动路径点
            if use_figure_eight:
                # 重复cycles_in_segment次摆动周期，直接使用关键点
                for _ in range(cycles_in_segment):
                    # 直接添加8字形的4个关键点
                    point_with_pose = np.concatenate([Fi_plus_1, current_pose[3:6]])
                    swing_path_with_pose.append(point_with_pose)
                    segment_path.append(point_with_pose)
                    base_path_positions.append(base_point)
                    
                    # 使用Fi代替Fi_1（原代码中未定义Fi_1）
                    point_with_pose = np.concatenate([Fi, current_pose[3:6]])
                    swing_path_with_pose.append(point_with_pose)
                    segment_path.append(point_with_pose)
                    base_path_positions.append(base_point)
                    
                    point_with_pose = np.concatenate([Gi_plus_1, current_pose[3:6]])
                    swing_path_with_pose.append(point_with_pose)
                    segment_path.append(point_with_pose)
                    base_path_positions.append(base_point)
                    
                    # 使用Gi代替Gi_1（原代码中未定义Gi_1）
                    point_with_pose = np.concatenate([Gi, current_pose[3:6]])
                    swing_path_with_pose.append(point_with_pose)
                    segment_path.append(point_with_pose)
                    base_path_positions.append(base_point)
            elif use_triangle:
                # 三角形摆动，直接使用关键点
                for _ in range(cycles_in_segment):
                    # 直接添加三角形的3个关键点
                    point_with_pose = np.concatenate([Fi, current_pose[3:6]])
                    swing_path_with_pose.append(point_with_pose)
                    segment_path.append(point_with_pose)
                    base_path_positions.append(base_point)
                    
                    point_with_pose = np.concatenate([midi_plus_1, current_pose[3:6]])
                    swing_path_with_pose.append(point_with_pose)
                    segment_path.append(point_with_pose)
                    base_path_positions.append(base_point)
                    
                    point_with_pose = np.concatenate([Gi, current_pose[3:6]])
                    swing_path_with_pose.append(point_with_pose)
                    segment_path.append(point_with_pose)
                    base_path_positions.append(base_point)

                    point_with_pose = np.concatenate([midi_plus_1, current_pose[3:6]])
                    swing_path_with_pose.append(point_with_pose)
                    segment_path.append(point_with_pose)
                    base_path_positions.append(base_point)
            else:
                # 保持原有点作为默认情况
                final_point_pos = base_point
                point_with_pose = np.concatenate([final_point_pos, current_pose[3:6]])
                swing_path_with_pose.append(point_with_pose)
                segment_path.append(point_with_pose)
                base_path_positions.append(base_point)
        
        # 将当前5°区间的路径保存为单独文件
        segment_file_path = os.path.join(output_dir, f"{i}.json")
        segment_files.append(segment_file_path)
        
        # 使用data_loader.py中的save_weld_path_to_json函数保存JSON文件
        # 将segment_path列表转换为NumPy数组后传入
        save_weld_path_to_json(np.array(segment_path), segment_file_path)
        print(f"已保存 {segment_file_path}，包含 {len(segment_path)} 个点")
    
    # 调整返回值为三个，与其他生成函数保持一致
    return np.array(swing_path_with_pose), np.array(base_path_positions), points_B_virtual


# 在generate_circular_seam_path函数中添加坐标转换功能

# 首先定义一个坐标转换辅助函数
def transform_to_robot_base(coordinates, angle_degrees):
    """
    将以卡盘中心为原点的坐标系中的点转换到以机械臂底部中心为原点的坐标系
    
    Args:
        coordinates: 卡盘中心坐标系下的点坐标 [x, y, z]（米单位）
        angle_degrees: 当前卡盘旋转角度（度）
        
    Returns:
        机械臂底部中心坐标系下的点坐标 [x, y, z]（米单位）
    """
    # 从robot.cpp中提取的长度参数
    L_m = 0.385  # 单位：米
    L_mm = L_m * 1000.0  # 转换为毫米单位：385毫米
    
    # 将输入坐标从米转换为毫米以提高计算精度
    coordinates_mm = coordinates * 1000.0
    
    # 转换角度为弧度
    angle_rad = np.radians(angle_degrees)
    
    # 计算卡盘中心相对于机械臂底部中心的位置（毫米单位）
    # 根据robot.cpp中的公式：x=0, y=L*sin(angleRad), z=-L*cos(angleRad)
    chuck_center_x_mm = 0.0
    chuck_center_y_mm = L_mm * np.sin(angle_rad)
    chuck_center_z_mm = -L_mm * np.cos(angle_rad)
    
    # 执行坐标转换：机械臂底部中心坐标系的点 = 卡盘中心坐标系的点 + 卡盘中心相对于机械臂底部中心的位置
    robot_base_x_mm = coordinates_mm[0] + chuck_center_x_mm
    robot_base_y_mm = coordinates_mm[1] + chuck_center_y_mm
    robot_base_z_mm = coordinates_mm[2] + chuck_center_z_mm
    
    # 将结果从毫米转换回米单位（使用乘法代替除法，精度更稳定）
    SCALE_FACTOR_MM_TO_M = 0.001  # 毫米到米的转换因子
    robot_base_x = robot_base_x_mm * SCALE_FACTOR_MM_TO_M
    robot_base_y = robot_base_y_mm * SCALE_FACTOR_MM_TO_M
    robot_base_z = robot_base_z_mm * SCALE_FACTOR_MM_TO_M
    
    return np.array([robot_base_x, robot_base_y, robot_base_z])
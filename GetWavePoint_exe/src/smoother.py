# src/smoother.py

"""
焊缝数据平滑处理模块。

此模块负责对原始的四点焊缝扫描数据进行平滑处理，以第一个识别点为标准，
确保后续的"LB"、"RB"、"LT"、"RT"组合在垂直于基准线方向上不要来回变化，
相邻两个组合之间差距控制在指定范围内。
"""
import numpy as np
from typing import Dict

from scipy.interpolate import CubicSpline

from scipy.interpolate import UnivariateSpline
from scipy.ndimage import gaussian_filter1d
from scipy import stats
from scipy.ndimage import median_filter
from scipy.signal import find_peaks


def calculate_perpendicular_direction(seam_points: Dict[str, np.ndarray], index: int) -> np.ndarray:
    points_LT = seam_points['LT']
    points_RT = seam_points['RT']
    points_LB = seam_points['LB']
    points_RB = seam_points['RB']

    top_center = (points_LT[index, :3] + points_RT[index, :3]) / 2.0
    bottom_center = (points_LB[index, :3] + points_RB[index, :3]) / 2.0

    perpendicular_direction = top_center - bottom_center
    return perpendicular_direction / np.linalg.norm(perpendicular_direction)

def calculate_curvature(points):
    # 计算轨迹曲率作为sigma调整依据
    dx = np.gradient(points[:,0])
    dy = np.gradient(points[:,1])
    ddx = np.gradient(dx)
    ddy = np.gradient(dy)
    curvature = np.abs(dx*ddy - dy*ddx) / (dx**2 + dy**2)**1.5
    return curvature

def remove_outliers(points, z_threshold=2.2):
    z_scores = stats.zscore(points)
    return points[(np.abs(z_scores) < z_threshold).all(axis=1)]

# def smooth_seam_points(seam_points: Dict[str, np.ndarray], max_deviation: float = 0.00005) -> Dict[str, np.ndarray]:
#     points_LT = seam_points['LT'].copy()
#     points_RT = seam_points['RT'].copy()
#     points_LB = seam_points['LB'].copy()
#     points_RB = seam_points['RB'].copy()

#     num_points = len(points_LT)
#     #上下平滑
#     for i in range(num_points - 1):
#         # 计算当前线段和下一线段
#         left_segment = points_LT[i + 1, :3] - points_LT[i, :3]
#         right_segment = points_RT[i + 1, :3] - points_RT[i, :3]
#         leftb_segment = points_LB[i + 1, :3] - points_LB[i, :3]
#         rightb_segment = points_RB[i + 1, :3] - points_RB[i, :3]

#         # 计算当前方向向量
#         current_top_center = (points_LT[i, :3] + points_RT[i, :3]) / 2.0
#         current_bottom_center = (points_LB[i, :3] + points_RB[i, :3]) / 2.0
#         current_direction = current_top_center - current_bottom_center
#         current_direction = current_direction / np.linalg.norm(current_direction)

#         # 计算投影
#         left_projection = np.dot(left_segment, current_direction)
#         right_projection = np.dot(right_segment, current_direction)
#         leftb_projection = np.dot(leftb_segment, current_direction)
#         rightb_projection = np.dot(rightb_segment, current_direction)

#         # 计算投影差值
#         left_diff = abs(left_projection) - max_deviation
#         right_diff = abs(right_projection) - max_deviation
#         leftb_diff = abs(leftb_projection) - max_deviation
#         rightb_diff = abs(rightb_projection) - max_deviation

#         if left_diff > 0:  # 左侧投影差值超过最大允许偏差
#             # 计算需要调整的偏移量
#             left_adjustment = left_diff * np.sign(left_projection)
#             left_adjustment_vector = left_adjustment * current_direction
#             # 调整下一组左侧顶部点（LT）
#             points_LT[i + 1, :3] -= left_adjustment_vector
#             print(f"扫描点 {i + 1} 左上侧: 投影差值 {abs(left_projection):.3f}m, 调整 {left_adjustment:.3f}m")

#         if right_diff > 0:  # 右侧投影差值超过最大允许偏差
#             # 计算需要调整的偏移量
#             right_adjustment = right_diff * np.sign(right_projection)
#             right_adjustment_vector = right_adjustment * current_direction
#             # 调整下一组右侧顶部点（RT）
#             points_RT[i + 1, :3] -= right_adjustment_vector
#             print(f"扫描点 {i + 1} 右上侧: 投影差值 {abs(right_projection):.3f}m, 调整 {right_adjustment:.3f}m")

#         if leftb_diff > 0:  # 左侧投影差值超过最大允许偏差
#             # 计算需要调整的偏移量
#             leftb_adjustment = leftb_diff * np.sign(leftb_projection)
#             leftb_adjustment_vector = leftb_adjustment * current_direction
#             # 调整下一组左侧顶部点（LT）
#             points_LB[i + 1, :3] -= leftb_adjustment_vector
#             print(f"扫描点 {i + 1} 左下侧: 投影差值 {abs(leftb_projection):.3f}m, 调整 {leftb_adjustment:.3f}m")

#         if rightb_diff > 0:  # 右侧投影差值超过最大允许偏差
#             # 计算需要调整的偏移量
#             rightb_adjustment = rightb_diff * np.sign(rightb_projection)
#             rightb_adjustment_vector = rightb_adjustment * current_direction
#             # 调整下一组右侧顶部点（RT）
#             points_RB[i + 1, :3] -= rightb_adjustment_vector
#             print(f"扫描点 {i + 1} 右下侧: 投影差值 {abs(rightb_projection):.3f}m, 调整 {rightb_adjustment:.3f}m")

#     points_LT[:, 2] += 0.0005
#     points_RT[:, 2] += 0.0005
#     points_LB[:, 2] += 0.0005
#     points_RB[:, 2] += 0.0005

#     return {
#         'LT': points_LT,
#         'RT': points_RT,
#         'LB': points_LB,
#         'RB': points_RB
#     }

# 步骤2：检测连续高曲率区域（设置最小连续点数阈值）
def filter_isolated_high_curvature(curvature, min_consecutive=3, threshold_ratio=0.6):
    # 找到所有超过阈值的高曲率点
    threshold = np.max(curvature) * threshold_ratio
    high_curv_mask = curvature > threshold
    
    # 标记连续高曲率区域
    consecutive_mask = np.zeros_like(high_curv_mask)
    current_streak = 0
    
    for i in range(len(high_curv_mask)):
        if high_curv_mask[i]:
            current_streak += 1
            if current_streak >= min_consecutive:
                consecutive_mask[i-current_streak+1:i+1] = True
        else:
            current_streak = 0
    
    # 仅保留连续高曲率区域，孤立点设为平均曲率
    filtered_curv = np.where(consecutive_mask, np.mean(curvature), curvature)
    return filtered_curv

# 添加自定义变sigma高斯滤波函数
def variable_gaussian_filter(data, sigma_array, axis=0, mode='reflect'):
    """支持沿轴方向使用不同sigma值的高斯滤波
    data: 输入数据数组
    sigma_array: 与数据同长度的sigma数组
    """
    filtered = np.zeros_like(data)
    # 对每个维度单独处理
    for dim in range(data.shape[1]):
        # 对每个点应用对应sigma的高斯滤波
        for i in range(data.shape[axis]):
            sigma = sigma_array[i]
            # 对单个点创建局部窗口滤波
            window_size = max(3, int(6 * sigma + 1))  # 3σ原则确定窗口大小
            start = max(0, i - window_size//2)
            end = min(data.shape[axis], i + window_size//2 + 1)
            # 对窗口内数据应用当前sigma滤波
            filtered_window = gaussian_filter1d(data[start:end, dim], sigma=sigma, mode=mode)
            # 将滤波结果映射回原位置
            filtered[i, dim] = filtered_window[i - start]
    return filtered

def normalize_path_length(original_points, smoothed_points):
    original_length = np.sum(np.linalg.norm(np.diff(original_points, axis=0), axis=1))
    smoothed_length = np.sum(np.linalg.norm(np.diff(smoothed_points, axis=0), axis=1))
    if smoothed_length == 0:
        return smoothed_points
    # 计算长度比例并调整
    scale_factor = original_length / smoothed_length
    # 对路径点进行缩放（保持起点不变）
    corrected_points = smoothed_points.copy()
    corrected_points[1:] = smoothed_points[0] + (smoothed_points[1:] - smoothed_points[0]) * scale_factor
    return corrected_points


def smooth_seam_points(seam_points: Dict[str, np.ndarray], sigma: float = 1.5) -> Dict[str, np.ndarray]:
    # 复制原始点集防止修改原数据
    points_LT = seam_points['LT'].copy()
    points_RT = seam_points['RT'].copy()
    points_LB = seam_points['LB'].copy()
    points_RB = seam_points['RB'].copy()

    # 提取三维坐标 (x,y,z)
    coords_LT = points_LT[:, :3]
    coords_RT = points_RT[:, :3]
    coords_LB = points_LB[:, :3]
    coords_RB = points_RB[:, :3]

    # 计算顶部/底部中心点
    top_center = (coords_LT + coords_RT) / 2.0
    bottom_center = (coords_LB + coords_RB) / 2.0

    # 在平滑前添加
    curvature_top = calculate_curvature(top_center)
    curvature_top = filter_isolated_high_curvature(curvature_top, min_consecutive=2)

    curvature_bottom = calculate_curvature(bottom_center)
    curvature_bottom = filter_isolated_high_curvature(curvature_bottom, min_consecutive=2)

    adaptive_sigma_top = np.maximum(0.8, sigma / (1 + np.exp(curvature_top*45)))  # Sigmoid调整
    adaptive_sigma_bottom = np.maximum(0.8, sigma / (1 + np.exp(curvature_bottom*45)))  # Sigmoid调整

    # 高斯滤波平滑中心点 (沿扫描方向).
    smooth_top = top_center.copy()
    smooth_top[1:-1] =  variable_gaussian_filter(top_center, adaptive_sigma_top, axis=0, mode='reflect')[1:-1]
    smooth_bottom = bottom_center.copy()
    smooth_bottom[1:-1] = variable_gaussian_filter(bottom_center, adaptive_sigma_bottom, axis=0, mode='reflect')[1:-1]

    # 计算角点相对于中心点的偏移向量
    offset_LT = coords_LT - top_center
    offset_RT = coords_RT - top_center
    offset_LB = coords_LB - bottom_center
    offset_RB = coords_RB - bottom_center
 
    # 重构平滑后的角点坐标
    points_LT[:, :3] = smooth_top + offset_LT
    points_RT[:, :3] = smooth_top + offset_RT
    points_LB[:, :3] = smooth_bottom + offset_LB
    points_RB[:, :3] = smooth_bottom + offset_RB

    points_LT[:, :3] = normalize_path_length(coords_LT, points_LT[:, :3])
    points_RT[:, :3] = normalize_path_length(coords_RT, points_RT[:, :3])
    points_LB[:, :3] = normalize_path_length(coords_LB, points_LB[:, :3])
    points_RB[:, :3] = normalize_path_length(coords_RB, points_RB[:, :3])

    # 创建结果字典
    result = {
        'LT': points_LT,
        'RT': points_RT,
        'LB': points_LB,
        'RB': points_RB
    }
    
    # 检查并保留phase_diff属性
    if 'phase_diff' in seam_points:
        result['phase_diff'] = seam_points['phase_diff'].copy()

    return result


# def smooth_seam_points(seam_points: Dict[str, np.ndarray], max_deviation: float = 0.05, smooth_factor: int = 3) -> Dict[str, np.ndarray]:
#     points_LT = seam_points['LT'].copy()
#     points_RT = seam_points['RT'].copy()
#     points_LB = seam_points['LB'].copy()
#     points_RB = seam_points['RB'].copy()
#
#     num_points = len(points_LT)
#
#     # 单位转换系数：米 -> 毫米
#     scale_factor = 1000.0
#
#     # 将坐标从米转换为毫米
#     points_LT[:, :3] *= scale_factor
#     points_RT[:, :3] *= scale_factor
#     points_LB[:, :3] *= scale_factor
#     points_RB[:, :3] *= scale_factor
#
#     # 创建时间序列作为插值的自变量
#     t = np.linspace(0, 1, num_points)
#
#     # 对所有点组进行平滑处理
#     def spline_interpolate(points):
#         # 假设 points 是一个二维数组，每一行代表一个点的信息
#         num_points = len(points)
#         smooth_points = np.zeros((num_points, 3))  # 假设只处理前三个维度
#
#         # 确保首尾点不变
#         smooth_points[0] = points[0, :3]  # 只选取前三个元素
#         smooth_points[-1] = points[-1, :3]  # 只选取前三个元素
#
#         # 进行样条插值
#         t = np.linspace(0, 1, num_points)
#         t_new = np.linspace(0, 1, num_points * 10)  # 增加插值点的密度
#
#         for i in range(3):
#             spl = UnivariateSpline(t, points[:, i])
#             smooth_points[:, i] = spl(t_new)[::10]  # 按原密度采样
#
#         return smooth_points
#
#     # 对所有点组进行平滑处理
#     smoothed_LT = spline_interpolate(points_LT)
#     smoothed_RT = spline_interpolate(points_RT)
#     smoothed_LB = spline_interpolate(points_LB)
#     smoothed_RB = spline_interpolate(points_RB)
#
#     # # 确保首尾点的位姿与原始数据一致（已在毫米单位下）
#     # smoothed_LT[0] = points_LT[0]
#     # smoothed_LT[-1] = points_LT[-1]
#     # smoothed_RT[0] = points_RT[0]
#     # smoothed_RT[-1] = points_RT[-1]
#     # smoothed_LB[0] = points_LB[0]
#     # smoothed_LB[-1] = points_LB[-1]
#     # smoothed_RB[0] = points_RB[0]
#     # smoothed_RB[-1] = points_RB[-1]
#
#     # 将坐标从毫米转换回米
#     smoothed_LT[:, :3] /= scale_factor
#     smoothed_RT[:, :3] /= scale_factor
#     smoothed_LB[:, :3] /= scale_factor
#     smoothed_RB[:, :3] /= scale_factor
#
#     return {
#         'LT': smoothed_LT,
#         'RT': smoothed_RT,
#         'LB': smoothed_LB,
#         'RB': smoothed_RB
#     }


def analyze_smoothing_effect(original_seam_points: Dict[str, np.ndarray],
                           smoothed_seam_points: Dict[str, np.ndarray]) -> Dict[str, float]:
    
    perpendicular_direction = calculate_perpendicular_direction(original_seam_points, 0)
    
    original_deviations = []
    smoothed_deviations = []
    
    first_LB = original_seam_points['LB'][0, :3]
    first_RB = original_seam_points['RB'][0, :3]
    first_LT = original_seam_points['LT'][0, :3]
    first_RT = original_seam_points['RT'][0, :3]
    
    first_center = (first_LB + first_RB) / 2.0
    first_top_center = (first_LT + first_RT) / 2.0
    first_vertical_offset = np.dot(first_top_center - first_center, perpendicular_direction)
    
    for i in range(len(original_seam_points['LT'])):
        orig_LB = original_seam_points['LB'][i, :3]
        orig_RB = original_seam_points['RB'][i, :3]
        orig_LT = original_seam_points['LT'][i, :3]
        orig_RT = original_seam_points['RT'][i, :3]
        
        orig_center = (orig_LB + orig_RB) / 2.0
        orig_top_center = (orig_LT + orig_RT) / 2.0
        orig_vertical_offset = np.dot(orig_top_center - orig_center, perpendicular_direction)
        orig_deviation = orig_vertical_offset - first_vertical_offset
        original_deviations.append(abs(orig_deviation))
        
        smooth_LB = smoothed_seam_points['LB'][i, :3]
        smooth_RB = smoothed_seam_points['RB'][i, :3]
        smooth_LT = smoothed_seam_points['LT'][i, :3]
        smooth_RT = smoothed_seam_points['RT'][i, :3]
        
        smooth_center = (smooth_LB + smooth_RB) / 2.0
        smooth_top_center = (smooth_LT + smooth_RT) / 2.0
        smooth_vertical_offset = np.dot(smooth_top_center - smooth_center, perpendicular_direction)
        smooth_deviation = smooth_vertical_offset - first_vertical_offset
        smoothed_deviations.append(abs(smooth_deviation))
    
    return {
        'original_max_deviation': max(original_deviations),
        'original_mean_deviation': np.mean(original_deviations),
        'original_std_deviation': np.std(original_deviations),
        'smoothed_max_deviation': max(smoothed_deviations),
        'smoothed_mean_deviation': np.mean(smoothed_deviations),
        'smoothed_std_deviation': np.std(smoothed_deviations),
        'improvement_ratio': (max(original_deviations) - max(smoothed_deviations)) / max(original_deviations) * 100
    }

# 在analyze_smoothing_effect函数后添加以下代码

def adjust_seam_points_orientation(seam_points: Dict[str, np.ndarray]) -> Dict[str, np.ndarray]:
    """
    调整各帧LT-RT、LB-RB位置，使其连线垂直于底部中心线连线，同时保留焊缝宽度
    
    Args:
        seam_points: 包含LT、RT、LB、RB点云数据的字典
        
    Returns:
        调整后的点云数据字典
    """
    # 复制原始点集防止修改原数据
    adjusted_LT = seam_points['LT'].copy()
    adjusted_RT = seam_points['RT'].copy()
    adjusted_LB = seam_points['LB'].copy()
    adjusted_RB = seam_points['RB'].copy()
    
    num_points = len(adjusted_LT)
    
    # 计算底部中心点
    bottom_centers = (adjusted_LB[:, :3] + adjusted_RB[:, :3]) / 2.0
    
    # 遍历每一帧（除了最后一帧）
    for i in range(num_points - 1):
        # 修改 adjust_seam_points_orientation 函数中计算宽度的部分
        # 在第 392 行附近的代码：
        # 计算第i和第i+1帧底部中心线的连线方向向量
        direction_vector = bottom_centers[i+1] - bottom_centers[i]
        
        # 确保方向向量有效
        if np.linalg.norm(direction_vector) < 1e-6:
            continue
        
        # 归一化方向向量
        direction_vector = direction_vector / np.linalg.norm(direction_vector)
        
        # 计算当前帧顶部和底部宽度的中心点
        top_center = (adjusted_LT[i, :3] + adjusted_RT[i, :3]) / 2.0
        bottom_center = bottom_centers[i]
        
        # 计算顶部LT-RT连线的向量
        top_vector = adjusted_RT[i, :3] - adjusted_LT[i, :3]
        # 计算顶部宽度：top_vector在与direction_vector垂直方向的投影
        # 首先计算top_vector在direction_vector上的投影向量
        top_projection_on_direction = np.dot(top_vector, direction_vector) * direction_vector
        # 计算top_vector在垂直方向的分量
        top_vector_perpendicular = top_vector - top_projection_on_direction
        # 顶部宽度为垂直分量的长度
        top_width = np.linalg.norm(top_vector_perpendicular)
        
        # 计算底部LB-RB连线的向量
        bottom_vector = adjusted_RB[i, :3] - adjusted_LB[i, :3]
        # 计算底部宽度：bottom_vector在与direction_vector垂直方向的投影
        bottom_projection_on_direction = np.dot(bottom_vector, direction_vector) * direction_vector
        bottom_vector_perpendicular = bottom_vector - bottom_projection_on_direction
        bottom_width = np.linalg.norm(bottom_vector_perpendicular)
        
        # 计算需要的垂直方向（确保在焊缝横截平面内）
        valid_vectors = []
        
        # 收集有效的垂直向量
        if top_width > 1e-6:
            valid_vectors.append(top_vector_perpendicular)
        if bottom_width > 1e-6:
            valid_vectors.append(bottom_vector_perpendicular)
        
        if valid_vectors:
            # 如果有有效的顶部或底部垂直向量，取平均方向（确保在焊缝平面内）
            perpendicular_direction = np.mean(valid_vectors, axis=0)
            
            # 如果平均后的向量长度为0，使用第一个有效向量
            if np.linalg.norm(perpendicular_direction) < 1e-6:
                perpendicular_direction = valid_vectors[0]
        else:
            # 优先使用direction_vector和top_center-bottom_center的叉乘来获取焊缝横截平面的垂直向量
            # 计算从底部中心点指向顶部中心点的向量
            depth_vector = top_center - bottom_center
            
            # 计算垂直方向向量 - 这个向量将位于焊缝横截平面内
            perpendicular_direction = np.cross(direction_vector, depth_vector)
            
            # 检查叉乘结果是否有效
            if np.linalg.norm(perpendicular_direction) < 1e-6:
                # 如果depth_vector与direction_vector接近平行，使用备用方法
                # 创建一个参考向量（例如重力方向或其他已知方向）
                reference_vector = np.array([0.0, 0.0, 1.0])  # 假设z轴为重力方向
                
                # 计算在焊缝横截平面内的向量
                # 首先计算参考向量在direction_vector上的投影
                ref_projection_on_direction = np.dot(reference_vector, direction_vector) * direction_vector
                # 得到在横截平面内的分量
                ref_in_transverse_plane = reference_vector - ref_projection_on_direction
                
                # 如果这个分量有效，就用它来计算垂直方向
                if np.linalg.norm(ref_in_transverse_plane) > 1e-6:
                    perpendicular_direction = np.cross(direction_vector, ref_in_transverse_plane)
                else:
                    # 如果参考向量与direction_vector接近平行，使用传统方法但尝试保持在合理平面
                    if abs(direction_vector[0]) < abs(direction_vector[1]) and abs(direction_vector[0]) < abs(direction_vector[2]):
                        temp_vector = np.array([1.0, 0.0, 0.0])
                    elif abs(direction_vector[1]) < abs(direction_vector[2]):
                        temp_vector = np.array([0.0, 1.0, 0.0])
                    else:
                        temp_vector = np.array([0.0, 0.0, 1.0])
                    
                    perpendicular_direction = np.cross(direction_vector, temp_vector)
                    
                    # 确保垂直方向向量有效
                    if np.linalg.norm(perpendicular_direction) < 1e-6:
                        temp_vector = np.array([0.0, 1.0, 1.0])
                        perpendicular_direction = np.cross(direction_vector, temp_vector)
                        if np.linalg.norm(perpendicular_direction) < 1e-6:
                            continue
        
        # 归一化垂直方向
        perpendicular_direction = perpendicular_direction / np.linalg.norm(perpendicular_direction)
        
        # 调整顶部LT和RT点，使其连线垂直于底部中心线连线
        if top_width > 1e-6:
            # 计算新的RT和LT位置
            half_top_width = top_width / 2.0
            adjusted_RT[i, :3] = top_center + half_top_width * perpendicular_direction
            adjusted_LT[i, :3] = top_center - half_top_width * perpendicular_direction
        
        # 调整底部LB和RB点，使其连线垂直于底部中心线连线
        if bottom_width > 1e-6:
            # 计算新的RB和LB位置
            half_bottom_width = bottom_width / 2.0
            adjusted_RB[i, :3] = bottom_center + half_bottom_width * perpendicular_direction
            adjusted_LB[i, :3] = bottom_center - half_bottom_width * perpendicular_direction
        
    # 对最后一帧，使用前一帧的方向
    if num_points > 1:
        # 获取最后一帧的前一帧方向
        i = num_points - 1
        direction_vector = bottom_centers[i] - bottom_centers[i-1]
        
        if np.linalg.norm(direction_vector) > 1e-6:
            direction_vector = direction_vector / np.linalg.norm(direction_vector)
            
            # 对最后一帧的处理部分
            # 计算最后一帧的中心点
            top_center = (adjusted_LT[i, :3] + adjusted_RT[i, :3]) / 2.0
            bottom_center = bottom_centers[i]
            
            # 计算顶部LT-RT连线的向量和在垂直方向的投影宽度
            top_vector = adjusted_RT[i, :3] - adjusted_LT[i, :3]
            top_projection_on_direction = np.dot(top_vector, direction_vector) * direction_vector
            top_vector_perpendicular = top_vector - top_projection_on_direction
            top_width = np.linalg.norm(top_vector_perpendicular)
            
            # 计算底部LB-RB连线的向量和在垂直方向的投影宽度
            bottom_vector = adjusted_RB[i, :3] - adjusted_LB[i, :3]
            bottom_projection_on_direction = np.dot(bottom_vector, direction_vector) * direction_vector
            bottom_vector_perpendicular = bottom_vector - bottom_projection_on_direction
            bottom_width = np.linalg.norm(bottom_vector_perpendicular)
            
            
            
            # 计算需要的垂直方向（确保在焊缝横截平面内）
            valid_vectors = []
            
            # 收集有效的垂直向量
            if top_width > 1e-6:
                valid_vectors.append(top_vector_perpendicular)
            if bottom_width > 1e-6:
                valid_vectors.append(bottom_vector_perpendicular)
            
            if valid_vectors:
                # 如果有有效的顶部或底部垂直向量，取平均方向（确保在焊缝平面内）
                perpendicular_direction = np.mean(valid_vectors, axis=0)
                
                # 如果平均后的向量长度为0，使用第一个有效向量
                if np.linalg.norm(perpendicular_direction) < 1e-6:
                    perpendicular_direction = valid_vectors[0]
            else:
                # 优先使用direction_vector和top_center-bottom_center的叉乘来获取焊缝横截平面的垂直向量
                # 计算从底部中心点指向顶部中心点的向量
                depth_vector = top_center - bottom_center
                # 计算垂直方向向量 - 这个向量将位于焊缝横截平面内
                perpendicular_direction = np.cross(direction_vector, depth_vector)
            if np.linalg.norm(perpendicular_direction) > 1e-6:
                perpendicular_direction = perpendicular_direction / np.linalg.norm(perpendicular_direction)
                
                # 调整最后一帧的点
                if top_width > 1e-6:
                    half_top_width = top_width / 2.0
                    adjusted_RT[i, :3] = top_center + half_top_width * perpendicular_direction
                    adjusted_LT[i, :3] = top_center - half_top_width * perpendicular_direction
                
                if bottom_width > 1e-6:
                    half_bottom_width = bottom_width / 2.0
                    adjusted_RB[i, :3] = bottom_center + half_bottom_width * perpendicular_direction
                    adjusted_LB[i, :3] = bottom_center - half_bottom_width * perpendicular_direction
    
    # 创建结果字典
    result = {
        'LT': adjusted_LT,
        'RT': adjusted_RT,
        'LB': adjusted_LB,
        'RB': adjusted_RB
    }
    
    # 检查并保留其他属性
    if 'phase_diff' in seam_points:
        result['phase_diff'] = seam_points['phase_diff'].copy()
    
    return result

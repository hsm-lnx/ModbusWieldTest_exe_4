# src/smoother.py

"""
焊缝数据平滑处理模块。

此模块负责对原始的四点焊缝扫描数据进行平滑处理，以消除传感器噪声
和扫描过程中的微小抖动。它采用高斯滤波器，为后续的路径规划提供
更稳定、更符合真实几何趋势的数据基础。
"""
import numpy as np
from scipy.ndimage import gaussian_filter1d


def smooth_seam_points(seam_points: dict, sigma: float) -> dict:
    """
    使用高斯滤波器对焊缝的四条角点轨迹进行平滑处理。

    平滑仅作用于位置坐标(x, y, z)，姿态数据保持不变，以避免引入
    不期望的姿态变化。这是因为姿态通常由工件的宏观几何决定，不应
    像位置噪声那样被平滑掉。

    Args:
        seam_points (dict): 包含原始扫描点的字典，单位为毫米/度。
                            键为 'LT', 'RT', 'LB', 'RB'。
        sigma (float):  高斯滤波器的标准差，控制平滑强度。值越大，
                        平滑效果越强，但可能丢失更多路径细节。

    Returns:
        dict: 包含平滑后扫描点的字典，结构与输入相同。
    """
    smoothed_points = {}
    for key in ['LT', 'RT', 'LB', 'RB']:
        original_path = seam_points[key]

        # 滤波至少需要几个点才能有效，否则返回原始数据副本
        if len(original_path) < 3:
            smoothed_points[key] = original_path.copy()
            continue

        # 对每个坐标轴(x, y, z)独立进行高斯滤波。
        # axis=0 表示沿着点的序列（即扫描方向）进行滤波。
        smoothed_path_coords = gaussian_filter1d(original_path[:, :3], sigma=sigma, axis=0)

        # 创建一个新数组，只替换坐标部分，保持原始姿态数据不变
        smoothed_full_path = original_path.copy()
        smoothed_full_path[:, :3] = smoothed_path_coords
        smoothed_points[key] = smoothed_full_path

    print(f"已对焊缝数据进行高斯平滑处理，Sigma值为 {sigma}。")
    return smoothed_points

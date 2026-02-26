# src/data_loader.py

"""
数据加载与保存模块。

此模块专注于项目的数据I/O（输入/输出）功能，提供标准化的接口来
读取原始焊缝扫描数据和保存最终生成的机器人焊接路径。
"""
import json
import numpy as np


def load_weld_seam_data(file_path: str) -> dict:
    """
    从指定的JSON文件加载并解析四点格式的焊缝扫描数据。

    此函数用于解析特定格式的JSON文件，该文件应包含一个名为"pose"的键，
    其值为一个扫描序列。每次扫描应包含四个点，每个点的数据格式为
    [x, y, z, rx, ry, rz, tag]，其中tag为 'LT', 'RT', 'LB', 'RB'。
    同时兼容包含相位差数据点的情况。

    Args:
        file_path (str): 输入的JSON数据文件的路径。

    Returns:
        dict: 一个字典，其键为 'LT', 'RT', 'LB', 'RB' (左上, 右上, 左下, 右下)，
              值为对应的NumPy数组。每个数组的形状为 (N, 6)，N是扫描点的数量，
              存储了每个点的6D位姿数据 [x, y, z, rx, ry, rz]。
    """
    # 使用 'with open' 安全地读取文件，并指定utf-8编码以兼容各种字符。
    with open(file_path, 'r', encoding='utf-8') as f:
        data = json.load(f)

    # 从加载的JSON数据中提取出核心的扫描点列表。
    scan_list = data['pose']

    # 初始化四个列表，用于按类型分开存储点位姿。
    points_LT, points_RT, points_LB, points_RB = [], [], [], []

    # 遍历每一次扫描（每个扫描理论上包含LT, RT, LB, RB四个点，可能有相位差数据）
    for scan in scan_list:
        # 使用字典推导式快速将一次扫描中的点按tag分类。
        # 忽略相位差数据点(phase_diff)
        scan_dict = {point_data[6]: point_data[0:6] for point_data in scan \
                    if isinstance(point_data, list) and len(point_data) >= 7 \
                    and point_data[6] in ['LT', 'RT', 'LB', 'RB']}

        # 数据校验：为保证数据完整性，仅当一次扫描中四个关键点都存在时才进行处理。
        if 'LT' in scan_dict and 'RT' in scan_dict and 'LB' in scan_dict and 'RB' in scan_dict:
            points_LT.append(scan_dict['LT'])
            points_RT.append(scan_dict['RT'])
            points_LB.append(scan_dict['LB'])
            points_RB.append(scan_dict['RB'])

    # 将Python原生列表转换为计算效率更高的NumPy数组，并存入字典返回。
    return {
        'LT': np.array(points_LT),
        'RT': np.array(points_RT),
        'LB': np.array(points_LB),
        'RB': np.array(points_RB)
    }


def save_weld_path_to_json(path_with_pose: np.ndarray, filename: str):
    """
    将生成的包含6D位姿的焊接路径保存到JSON文件中。

    Args:
        path_with_pose (np.ndarray): 最终生成的焊接摆动路径点云，形状为 (N, 6)。
                                      每一行代表一个点的 [x, y, z, rx, ry, rz]。
        filename (str): 输出的JSON文件名。
    """
    # 构造一个符合输出格式要求的字典。
    # 必须使用 .tolist() 方法将NumPy数组转换为Python原生列表，才能被JSON库序列化。
    data_to_save = {
        "pose": path_with_pose.tolist()
    }

    try:
        # 使用 'with open' 安全地写入文件。
        with open(filename, 'w', encoding='utf-8') as f:
            # 将字典写入文件。indent=4 参数会美化输出，使其具有4个空格的缩进，非常便于阅读。
            json.dump(data_to_save, f, indent=4)
        print(f"生成的路径已成功保存到: {filename}")
    except Exception as e:
        print(f"错误：保存路径到JSON文件时失败: {e}")
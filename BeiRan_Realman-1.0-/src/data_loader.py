# src/data_loader.py

"""
数据加载与保存模块。

此模块专注于项目的数据I/O（输入/输出）功能。它提供标准化的接口来
读取原始焊缝扫描数据，并能自动处理不同的输入单位制（米/弧度 或 毫米/度），
确保项目内部处理流程的数据一致性。同时，它也负责将最终生成的机器人焊接路径
以标准JSON格式保存。
"""
import json
import numpy as np

def load_weld_seam_data(file_path: str, units_are_mm_deg: bool = True) -> dict | None:
    """
    从指定的JSON文件加载并解析四点格式的焊缝扫描数据。
    此函数会根据输入参数，自动将数据单位统一转换为项目内部使用的“毫米/度”。

    Args:
        file_path (str): 包含扫描数据的JSON文件路径。
        units_are_mm_deg (bool): 一个标志，指示输入文件中的单位。
                                 True (默认): 输入单位为毫米/度。
                                 False: 输入单位为米/弧度。

    Returns:
        dict: 包含'LT', 'RT', 'LB', 'RB'四组扫描点的字典，单位统一为毫米/度。
              如果文件或数据有问题，则返回None。
    """
    try:
        with open(file_path, 'r', encoding='utf-8') as f:
            data = json.load(f)

        scan_list = data.get('pose', [])
        points_LT, points_RT, points_LB, points_RB = [], [], [], []

        for scan in scan_list:
            if len(scan) < 4: continue # 跳过不完整的截面数据
            # 使用字典推导式和标签（如"LT"）来解析数据，这种方法比依赖固定索引更健壮
            scan_dict = {point_data[6]: point_data[0:6] for point_data in scan}
            if all(key in scan_dict for key in ['LT', 'RT', 'LB', 'RB']):
                points_LT.append(scan_dict['LT'])
                points_RT.append(scan_dict['RT'])
                points_LB.append(scan_dict['LB'])
                points_RB.append(scan_dict['RB'])

        if not points_LT:
            print(f"错误：在文件 {file_path} 中没有找到任何有效的四点截面数据。")
            return None

        # 如果输入单位是米/弧度，则统一转换为毫米/度，以供项目内部其他模块使用
        if not units_are_mm_deg:
            print("检测到输入单位为(m, rad)，正在转换为(mm, deg)以进行内部处理...")
            for point_group in [points_LT, points_RT, points_LB, points_RB]:
                for i in range(len(point_group)):
                    # 转换位置: m -> mm
                    point_group[i][:3] = [coord * 1000.0 for coord in point_group[i][:3]]
                    # 转换姿态: rad -> deg
                    point_group[i][3:] = np.rad2deg(point_group[i][3:]).tolist()

        # 将解析后的数据以NumPy数组的形式存储在字典中，便于后续的向量化计算
        return {
            'LT': np.array(points_LT),
            'RT': np.array(points_RT),
            'LB': np.array(points_LB),
            'RB': np.array(points_RB)
        }
    except FileNotFoundError:
        print(f"错误：找不到文件 {file_path}")
        return None
    except Exception as e:
        print(f"加载和解析数据时发生未知错误: {e}")
        return None


def save_weld_path_to_json(weld_path_data: list, filename: str):
    """
    将生成的包含6D位姿和工艺参数的焊接路径保存到JSON文件中。

    Args:
        weld_path_data (list): 包含路径点对象的列表。
                               每个对象是一个字典 `{'pose': [...], 'dwell_time': float}`。
        filename (str): 输出的JSON文件名。
    """
    # 构造一个符合输出格式要求的字典
    data_to_save = {
        "weld_path_data": weld_path_data
    }
    try:
        with open(filename, 'w', encoding='utf-8') as f:
            # 使用indent=4参数格式化输出，使其具有良好的可读性
            json.dump(data_to_save, f, indent=4)
        print(f"生成的路径及工艺数据已成功保存到: {filename}")
    except Exception as e:
        print(f"错误：保存路径到JSON文件时失败: {e}")

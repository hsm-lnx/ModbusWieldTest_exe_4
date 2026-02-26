#!/usr/bin/env python3
# -*- coding: utf-8 -*-
"""
调试脚本：检查前6帧数据的完整性和格式
"""
import json
import numpy as np

def check_data():
    file_path = "d:/Qtfiles/ModbusWieldTest_exe_4/GetWavePoint_exe/converted_weld_data.json"
    
    with open(file_path, 'r', encoding='utf-8') as f:
        data = json.load(f)
    
    scan_list = data['pose']
    print(f"总帧数: {len(scan_list)}")
    
    # 只检查前6帧
    scan_list = scan_list[:6]
    print(f"检查前6帧数据...")
    
    for i, scan in enumerate(scan_list):
        print(f"\n第{i+1}帧:")
        print(f"  总元素数: {len(scan)}")
        
        # 过滤出点数据
        point_data_list = [point_data for point_data in scan if isinstance(point_data, list) and len(point_data) == 7]
        print(f"  点数据数: {len(point_data_list)}")
        
        # 检查标签
        tags = [point_data[6] for point_data in point_data_list]
        print(f"  标签: {tags}")
        
        # 检查是否包含所有4个关键点
        required_tags = {'LT', 'RT', 'LB', 'RB'}
        found_tags = set(tags)
        missing_tags = required_tags - found_tags
        print(f"  缺失标签: {missing_tags}")
        
        if not missing_tags:
            print(f"  ✓ 此帧数据完整")
        else:
            print(f"  ✗ 此帧数据不完整")

if __name__ == '__main__':
    check_data()
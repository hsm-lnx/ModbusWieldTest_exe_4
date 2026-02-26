import json
import os

# 指定JSON文件路径
file_path = r'd:\QTfiles\ModbusWieldTest_exe_4\generated_weld_path\15.json'

# 检查文件是否存在
if not os.path.exists(file_path):
    print(f"文件不存在: {file_path}")
    exit(1)

try:
    # 读取JSON文件
    with open(file_path, 'r', encoding='utf-8') as f:
        data = json.load(f)

    # 检查是否包含'pose'字段
    if 'pose' not in data:
        print("JSON文件中不包含'pose'字段")
        exit(1)

    pose_array = data['pose']
    if not pose_array:
        print("'pose'数组为空")
        exit(1)

    # 统计不同类型的帧
    frame_types = {}

    # 遍历所有帧，统计类型
    for frame in pose_array:
        # 将帧转换为元组以便作为字典键
        frame_tuple = tuple(frame)
        if frame_tuple in frame_types:
            frame_types[frame_tuple] += 1
        else:
            frame_types[frame_tuple] = 1

    # 输出结果
    print(f"共发现 {len(frame_types)} 类不同的帧")
    print("各类帧的数量:")
    for i, (frame_type, count) in enumerate(frame_types.items(), 1):
        print(f"类型 {i}: 出现 {count} 次")
        # 只显示前3种类型的具体内容，避免输出过多
        if i <= 3:
            print(f"  示例: {list(frame_type)}")
        elif i == 4:
            print("  ... 更多类型省略 ...")

except json.JSONDecodeError:
    print("JSON文件格式错误")
except Exception as e:
    print(f"处理文件时出错: {e}")
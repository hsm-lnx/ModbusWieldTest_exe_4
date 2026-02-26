import os
import random
import glob

# 设置图片文件夹路径
folder_path = r'D:\Qtfiles\图像数据\弧面V口倒角0728'

# 支持的图片文件扩展名
image_extensions = ['*.png', '*.jpg', '*.jpeg', '*.gif', '*.bmp', '*.tiff']

# 遍历所有图片文件
for ext in image_extensions:
    for file_path in glob.glob(os.path.join(folder_path, ext)):
        # 为每个位置生成符合数量级要求的随机数
        num1 = random.uniform(-0.5, 0.5)    # 类似-0.44284
        num2 = random.uniform(0.01, 0.1)    # 类似0.041207
        num3 = random.uniform(-0.1, 0.1)    # 类似-0.035095
        num4 = random.uniform(1, 5)         # 类似3.083
        num5 = random.uniform(-0.5, 0.5)    # 类似-0.19
        num6 = random.uniform(1, 2)         # 类似1.705

        # 格式化数字字符串，移除正号并保留适当小数位数
        filename = f"{num1:.5f},{num2:.5f},{num3:.5f},{num4:.3f},{num5:.3f},{num6:.3f}".replace('+', '')
        file_ext = os.path.splitext(file_path)[1]  # 获取文件扩展名
        new_file_path = os.path.join(folder_path, f"{filename}{file_ext}")

        # 重命名文件
        os.rename(file_path, new_file_path)
        print(f"重命名完成: {os.path.basename(file_path)} -> {os.path.basename(new_file_path)}")

print("所有图片文件重命名操作已完成!")
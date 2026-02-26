# main.py

"""
机器人焊接摆动路径生成器 - 主程序入口。

该脚本是整个项目的核心控制器，它按顺序执行以下操作：
1. 设置焊接路径生成的关键参数，包括单位制、平滑选项、摆动频率等。
2. 从指定的JSON文件中加载四点格式的焊缝扫描数据。
3. (可选) 对加载的扫描数据进行平滑处理，以消除噪声和抖动。
4. 调用路径生成器模块，计算出一条包含6D位姿和工艺参数（停留时间）的焊接路径。
5. 将生成的路径数据保存到一个新的JSON文件中。
6. 调用可视化模块，对结果进行验证和分析（可同时对比平滑前后效果）。
"""
# 导入项目内部模块
from src.data_loader import load_weld_seam_data, save_weld_path_to_json
from src.path_generator import generate_sine_wave_path
from src.visualizer import plot_weld_path, plot_pose_interpolation
from src.smoother import smooth_seam_points

def main():
    """
    主函数，定义所有参数并按顺序执行整个流程。
    这是用户与项目交互的主要入口。
    """
    # =========================================================================
    # 1. 参数配置区域
    # =========================================================================

    # --- 数据单位配置 ---
    # 重要：根据输入文件的单位制进行设置。
    # False: 输入单位为 米(m) 和 弧度(rad)。
    # True:  输入单位为 毫米(mm) 和 度(deg)。
    INPUT_UNITS_ARE_MM_DEG = False

    # --- 数据平滑配置 ---
    # 是否启用高斯平滑来减少数据抖动。对于有噪声的数据，强烈建议开启。
    ENABLE_SMOOTHING = True
    # 高斯平滑的强度。值越大，平滑效果越强，但可能丢失更多细节。建议范围: 1.0-5.0
    SMOOTHING_SIGMA = 2.5

    # --- 几何与工艺参数 ---
    # 摆动频率：定义每毫米路径长度内包含的正弦波周期数。值越大，摆动越密集。
    frequency = 0.3
    # 垂直填充率：决定焊接路径在焊缝截面中的垂直位置。0.0代表焊缝底部，1.0代表顶部。
    vertical_fill_ratio = 0.3
    # 每个摆动周期的点数。此值决定路径的平滑度和密度，必须是4的倍数以确保能精确捕捉到波峰波谷。
    points_per_cycle = 20

    # --- 独立设置两侧停留时间 ---
    # 在摆动到轨迹右侧边缘时的停留时间（秒）。
    dwell_time_right_s = 0.05
    # 在摆动到轨迹左侧边缘时的停留时间（秒）。
    dwell_time_left_s = 0.05

    # --- 文件路径配置 ---
    # 输入文件名：指定包含原始四点扫描数据的文件。
    input_json_file = 'scan_data.json'
    # 输出文件名：用于保存最终生成的、包含完整工艺参数的路径。
    output_json_file = 'weld_path.json'
    # 输出图像文件名：用于保存3D路径验证结果的图像。
    output_3d_plot_file = "image/weld_path.png"
    # 输出图像文件名：用于保存2D姿态验证结果的图像。
    output_pose_plot_file = "image/pose_verification.png"

    # =========================================================================
    # 2. 程序执行流程 (科研人员通常无需修改以下代码)
    # =========================================================================

    # 步骤 1: 加载焊缝数据，并进行单位标准化
    print(f"正在从 {input_json_file} 加载数据...")
    original_seam_points = load_weld_seam_data(input_json_file, units_are_mm_deg=INPUT_UNITS_ARE_MM_DEG)
    if not original_seam_points:
        print("数据加载失败，程序终止。")
        return
    print("数据加载成功。")

    # 步骤 2: (可选) 对数据进行平滑处理
    if ENABLE_SMOOTHING:
        print("正在对扫描数据进行平滑处理...")
        processed_seam_points = smooth_seam_points(original_seam_points, sigma=SMOOTHING_SIGMA)
    else:
        # 如果不启用平滑，则直接使用原始数据进行后续处理
        processed_seam_points = original_seam_points

    # 步骤 3: 基于处理后的数据生成摆动路径
    print("正在生成包含工艺参数的摆动路径...")
    weld_path_data, base_path_positions, virtual_b_points = generate_sine_wave_path(
        seam_points=processed_seam_points,
        frequency=frequency,
        vertical_fill_ratio=vertical_fill_ratio,
        points_per_cycle=points_per_cycle,
        dwell_time_right_s=dwell_time_right_s,
        dwell_time_left_s=dwell_time_left_s
    )
    print(f"路径生成完毕，共 {len(weld_path_data)} 个点。")

    # 步骤 4: 保存生成的路径到JSON文件
    save_weld_path_to_json(weld_path_data, output_json_file)

    # 步骤 5: 可视化结果以供分析和验证
    print("\n--- 开始进行可视化 ---")

    # 传入处理后、处理前的数据以及路径结果，进行全面的可视化
    plot_weld_path(
        seam_points=processed_seam_points,
        weld_path_data=weld_path_data,
        original_points=original_seam_points if ENABLE_SMOOTHING else None,
        base_path=base_path_positions,
        fill_ratio=vertical_fill_ratio,
        save_path=output_3d_plot_file
    )

    # 可视化姿态插值的平滑性
    plot_pose_interpolation(
        seam_points_b=virtual_b_points,
        weld_path_data=weld_path_data,
        save_path=output_pose_plot_file
    )

    print("\n项目流程执行完毕。")


if __name__ == '__main__':
    main()

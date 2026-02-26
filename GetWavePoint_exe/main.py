# main.py

"""
机器人焊接摆动路径生成器 - 主程序入口。

该脚本是整个项目的核心控制器，它按顺序执行以下操作：
1. 设置焊接路径生成的关键参数，如摆动频率、填充率等。
2. 从指定的JSON文件中加载四点格式的焊缝扫描数据。
3. 对焊缝数据进行平滑处理，以第一个识别点为标准。
4. 调用路径生成器模块，计算出包含平滑位姿的、适应焊缝变化的摆动路径。
5. 将生成的6D位姿路径点保存到一个新的JSON文件中，以供机器人程序使用。
6. 调用可视化模块，生成3D路径图和2D姿态分析图，用于对结果进行验证和分析。
"""
from src.data_loader import load_weld_seam_data, save_weld_path_to_json
from src.path_generator import generate_sine_wave_path, generate_zigzag_path, average_frames_to_single, generate_circular_seam_path
from src.visualizer import plot_weld_path, plot_pose_interpolation, plot_smoothing_comparison
from src.smoother import smooth_seam_points, analyze_smoothing_effect, adjust_seam_points_orientation
import sys
import math


def main():
    """
    主函数，定义所有参数并按顺序执行整个流程。
    """
    # =========================================================================
    # 1. 参数配置区域
    # =========================================================================

    # 垂直填充率：决定焊接路径在焊缝截面中的垂直位置。
    # 0.0 表示在焊缝根部（底层焊接），1.0 表示在焊缝盖面（顶层焊接）。
    vertical_fill_ratio = float(sys.argv[1])
    
    # 新增调整方向参数解析
    adjust_direction = 'none' 
    wave_method = 'zigzag'
    wield_side = 'midstrait'
    route_num = '0'
    # round_wave = '8'

    if len(sys.argv) > 6:
        adjust_direction = sys.argv[2].lower()
        # 验证参数合法性
        if adjust_direction not in ['none', 'left', 'right']:
            adjust_direction = 'none'
        wave_method = sys.argv[3].lower()
        # 验证参数合法性
        if wave_method not in ['sine', 'zigzag', 'z']:
            wave_method = 'zigzag'
        wield_side = sys.argv[4].lower()
        # 验证参数合法性
        if wield_side not in ['midstrait','lftstrait','rgtstrait','round']:
            wield_side = 'midstrait'

        route_num = sys.argv[5].lower()

        pipe_diameter_str = sys.argv[6]
        pipe_diameter_mm = float(pipe_diameter_str)
        pipe_radius = pipe_diameter_mm / 2000.0 

        chuck_speed = 0.0  # 默认值
        if len(sys.argv) > 7:
            try:
                temp_float = float(sys.argv[7])
                chuck_speed = int(temp_float * 10) / 10.0
            except ValueError:
                # 如果转换失败，保持默认值
                pass

        accumulated_Angle = float(sys.argv[8])

        robot_volume = float(sys.argv[9])
        # 检查是否有第11个参数，如果没有则使用默认值1.0（表示默认顺时针方向）
        targetAngle = float(sys.argv[10]) if len(sys.argv) > 10 else 0.0


    # chuck_speed = 0.3
    # vertical_fill_ratio = 0.9
    # accumulated_Angle = -90.0
    # pipe_radius = 0.1095
    # targetAngle = 185
    # adjust_direction = 'none'
    # wield_side = 'round'
    # route_num = '0'  # 添加route_num默认值
    # robot_volume = 5.0

    # 摆动频率：每单位路径长度内正弦波的周期数，单位：米。
    if vertical_fill_ratio == 0:
        frequency = 0
    elif vertical_fill_ratio == 0.08:
        frequency = 280
    elif vertical_fill_ratio == 0.3:
        frequency = 260
    elif vertical_fill_ratio == 0.6:
        frequency = 240
    elif vertical_fill_ratio == 0.9:
        frequency = 220

    # 路径点密度：在两每个原始扫描点之间插入的计算点数量。值越大，路径越平滑。
    if vertical_fill_ratio == 0:
        path_density = 20
    elif vertical_fill_ratio > 0:
        path_density = 30


    # 平滑处理参数：相邻两个组合之间允许的最大偏差，单位：米。
    max_deviation = 0.0007
    sigma = 1.5
    smooth_factor = 3

    # 输入文件名：指定包含原始四点扫描数据的文件。
    # 可以替换为任何符合格式的JSON文件。
    input_json_file = "d:/Qtfiles/ModbusWieldTest_exe_4/GetWavePoint_exe/converted_weld_data.json"

    # 输出文件名：用于保存生成的6D位姿路径。
    output_json_file = f"d:/Qtfiles/ModbusWieldTest_exe_4/generated_weld_path/{route_num}.json"

    # 输出图像文件名：用于保存验证结果的图像。
    output_3d_plot_file = "image/weld_path_3d_visualization.png"
    output_pose_plot_file = "image/pose_interpolation_verification.png"
    output_smoothing_comparison_file = "image/smoothing_comparison.png"

    # =========================================================================
    # 2. 程序执行流程
    # =========================================================================

    # 步骤 1: 加载焊缝数据
    print(f"正在从 {input_json_file} 加载数据...")
    seam_points = load_weld_seam_data(input_json_file)
    print("数据加载成功。")

    # 步骤 2: 对焊缝数据进行平滑处理
    print(f"正在对焊缝数据进行平滑处理（最大偏差限制：{max_deviation}m）...")
    original_seam_points = seam_points.copy()  # 保存原始数据用于对比
    for i in range(4):
        seam_points = smooth_seam_points(seam_points, sigma=sigma)
    
    seam_points = adjust_seam_points_orientation(seam_points)
    # 分析平滑处理效果
    analysis = analyze_smoothing_effect(original_seam_points, seam_points)
    print("\n--- 平滑处理效果分析 ---")
    print(f"原始数据最大偏差: {analysis['original_max_deviation']:.3f}m")
    print(f"原始数据平均偏差: {analysis['original_mean_deviation']:.3f}m")
    print(f"平滑后最大偏差: {analysis['smoothed_max_deviation']:.3f}m")
    print(f"平滑后平均偏差: {analysis['smoothed_mean_deviation']:.3f}m")
    print(f"改善比例: {analysis['improvement_ratio']:.1f}%")
    print("平滑处理完成。")

    # 步骤 3: 生成摆动路径（同时计算位置和姿态）
    print("正在生成摆动路径...")
    # 函数将返回三个值：最终路径、用于可视化的基准线、用于验证的虚拟B点。
    
    # 不再按wave_method选择，而是按wield_side结合wave_method

    
    
    if wield_side == 'round':
        # 圆形焊缝，无视wave_method，直接使用generate_circular_seam_path
        # 需要传入额外参数chuck_speed, pipe_radius, accumulated_Angle, targetAngle
        
        swing_path_with_pose, base_path_positions, virtual_b_points = generate_circular_seam_path(
            seam_points=seam_points,
            frequency=frequency,
            vertical_fill_ratio=vertical_fill_ratio,
            chuck_speed=chuck_speed,
            pipe_radius=pipe_radius,
            accumulated_Angle=accumulated_Angle,
            targetAngle=targetAngle,
            adjust_direction=adjust_direction,
            robot_volume = robot_volume
        )
    else:
        # 直线焊缝，根据wave_method选择generate_sine_wave_path或generate_zigzag_path
        if wave_method == 'sine':
            swing_path_with_pose, base_path_positions, virtual_b_points = generate_sine_wave_path(
                seam_points=seam_points,
                frequency=frequency,
                vertical_fill_ratio=vertical_fill_ratio,
                density=path_density,
                adjust_direction=adjust_direction,
                route_num = route_num
            )
        elif wave_method == 'zigzag':
            swing_path_with_pose, base_path_positions, virtual_b_points = generate_zigzag_path(
                seam_points=seam_points,
                frequency=frequency,
                vertical_fill_ratio=vertical_fill_ratio,
                dwell_points=3,
                density=path_density,
                adjust_direction=adjust_direction,
                wield_side=wield_side,
                route_num = route_num
            )
    
    print(f"路径生成完毕，共 {len(swing_path_with_pose)} 个点。")

    # 步骤 4: 保存生成的路径到JSON文件 - 已移除，现在由各个路径生成函数内部处理

    # 步骤 5: 可视化结果以供分析和验证
    print("\n--- 开始进行可视化 ---")

    # 5a: 显示平滑处理前后的对比图。
    plot_smoothing_comparison(
        original_seam_points=original_seam_points,
        smoothed_seam_points=seam_points,
        save_path=output_smoothing_comparison_file
    )

    # 5b: 显示清晰的3D路径图。
    plot_weld_path(
        seam_points=seam_points,
        swing_path=swing_path_with_pose[:, :3] * 1000,  # 只传入位置信息(前3列)用于3D绘图。
        base_path=base_path_positions,
        fill_ratio=vertical_fill_ratio,
        save_path=output_3d_plot_file
    )

    # 5c: 显示独立的2D姿态插值验证图。
    plot_pose_interpolation(
        seam_points_b=virtual_b_points,  # 传入算法生成的虚拟B点作为姿态关键帧。
        swing_path_with_pose=swing_path_with_pose,
        save_path=output_pose_plot_file
    )

    print("\n程序执行完毕。")


if __name__ == '__main__':
    main()
#算法说明：本算法针对四通管件横焊缝摆动焊接设计，可以给出摆动点位
#输入：示教给出的轨迹点位（P1-P5），摆动幅度（WA），摆动间隔（WI）
#输出：连接示教点位的摆动点（WP）
#使用可视化方法将摆动点连接显示（暂未实现）

# 导入必要的库
import numpy as np
from scipy.interpolate import CubicSpline
from scipy.integrate import quad
from typing import List


# 程序读取到的为欧拉角格式，计算过程使用四元数更方便，在此处进行转换
# ================== 欧拉角转四元数 ==================
def euler_to_quaternion(roll: float, pitch: float, yaw: float) -> List[float]:
    """
    ZYX顺序欧拉角转四元数 (绕Z轴->Y轴->X轴旋转)
    输入：roll(X), pitch(Y), yaw(Z) 单位：弧度
    返回：[qw, qx, qy, qz]
    """
    cy = np.cos(yaw * 0.5)
    sy = np.sin(yaw * 0.5)
    cp = np.cos(pitch * 0.5)
    sp = np.sin(pitch * 0.5)
    cr = np.cos(roll * 0.5)
    sr = np.sin(roll * 0.5)

    qw = cr * cp * cy + sr * sp * sy
    qx = sr * cp * cy - cr * sp * sy
    qy = cr * sp * cy + sr * cp * sy
    qz = cr * cp * sy - sr * sp * cy

    return [qw, qx, qy, qz]

# 定义点类定义
class Point:
    def __init__(self, x: float, y: float, z: float,
                 roll: float, pitch: float, yaw: float):
        self.pos = [x, y, z]                 # 位置 (m)
        self.euler = [roll, pitch, yaw]      # 欧拉角 (弧度)
        self.quat = euler_to_quaternion(roll, pitch, yaw)  # 四元数

# 根据输入点进行三次样条轨迹规划
class CartesianSplinePlanner:
    def __init__(self, points: List[Point]):
        self.points = points
        self.t_points = np.linspace(0, 1, len(points))  # 归一化时间参数
        
        # 预处理四元数符号一致性
        self._align_quaternions()
        
        # 构建三次样条
        self._build_splines()
    
    def _align_quaternions(self):
        """确保相邻四元数采用最短路径插值"""
        for i in range(1, len(self.points)):
            prev = self.points[i-1].quat
            curr = self.points[i].quat
            if np.dot(prev, curr) < 0:
                self.points[i].quat = [-q for q in curr]
    
    def _build_splines(self):
        # 位置样条 (X,Y,Z轴独立)
        pos_data = np.array([p.pos for p in self.points])
        self.cs_x = CubicSpline(self.t_points, pos_data[:,0], bc_type='natural')
        self.cs_y = CubicSpline(self.t_points, pos_data[:,1], bc_type='natural')
        self.cs_z = CubicSpline(self.t_points, pos_data[:,2], bc_type='natural')
        
        # 四元数样条 (四分量独立)
        quat_data = np.array([p.quat for p in self.points])
        self.cs_qw = CubicSpline(self.t_points, quat_data[:,0], bc_type='natural')
        self.cs_qx = CubicSpline(self.t_points, quat_data[:,1], bc_type='natural')
        self.cs_qy = CubicSpline(self.t_points, quat_data[:,2], bc_type='natural')
        self.cs_qz = CubicSpline(self.t_points, quat_data[:,3], bc_type='natural')
    
    def _arc_length_parametrization(self, step: float = 3.0):
        """弧长参数化"""
        # 计算速度函数
        def ds_dt(t):
            dx = self.cs_x(t, 1)
            dy = self.cs_y(t, 1)
            dz = self.cs_z(t, 1)
            return np.sqrt(dx**2 + dy**2 + dz**2)
        
        # 计算总弧长
        s_total, _ = quad(ds_dt, self.t_points[0], self.t_points[-1])
        
        # 生成目标弧长序列
        s_samples = np.arange(0, s_total, step)
        
        # 弧长到时间映射 (二分法优化)
        t_samples = []
        current_s = 0.0
        current_t = self.t_points[0]
        tolerance = 1e-6
        
        for s_target in s_samples:
            # 二分法查找对应时间
            low = current_t
            high = self.t_points[-1]
            
            for _ in range(20):  # 最多20次迭代
                mid = (low + high) / 2
                s_mid, _ = quad(ds_dt, current_t, mid)
                if current_s + s_mid < s_target:
                    low = mid
                else:
                    high = mid
                if abs(current_s + s_mid - s_target) < tolerance:
                    break
            
            t = (low + high) / 2
            t_samples.append(t)
            current_s += quad(ds_dt, current_t, t)[0]
            current_t = t
        
        return t_samples
    
    def generate_trajectory(self, step: float = 0.003) -> List[dict]:
        """生成3mm间隔的轨迹点"""
        t_samples = self._arc_length_parametrization(step)
        
        trajectory = []
        for t in t_samples:
            # 插值位置
            pos = [
                float(self.cs_x(t)),
                float(self.cs_y(t)),
                float(self.cs_z(t))
            ]
            
            # 插值四元数并归一化
            q = np.array([
                self.cs_qw(t),
                self.cs_qx(t),
                self.cs_qy(t),
                self.cs_qz(t)
            ])
            q /= np.linalg.norm(q)
            
            trajectory.append({
                'position': pos,
                'quaternion': q.tolist()
            })
        
        return trajectory

# 程序运行主函数
if __name__ == "__main__":
    # 定义五个路径点，在此处一次输入各个点位置数据，暂时只支持五个点
    points = [
        Point(0.0, 0.0, 0.0, 0.0, 0.0, 0.0),
        Point(0.0, 0.0, 0.0, 0.0, 0.0, 0.0),
        Point(0.0, 0.0, 0.0, 0.0, 0.0, 0.0),
        Point(0.0, 0.0, 0.0, 0.0, 0.0, 0.0),
        Point(0.0, 0.0, 0.0, 0.0, 0.0, 0.0),
    ]
    
    # 创建规划器
    planner = CartesianSplinePlanner(points)
    
    # 生成轨迹 (3mm间隔)
    trajectory = planner.generate_trajectory()
    
    # 输出前5个点验证
    print(f"Generated {len(trajectory)} points:")
    for i in range(5):
        p = trajectory[i]
        print(f"Point {i}:")
        print(f"  Position: {[round(v,4) for v in p['position']]}")
        print(f"  Quaternion: {[round(q,4) for q in p['quaternion']]}\n")
#include "pix2world.h"
#include <cmath>
#include <QDebug>
#include <QFile>
#include <QJsonDocument>
#include <QJsonArray>
#include <QJsonObject>

Pix2World::Pix2World(QObject *parent)
    : QObject{parent}
{
    // 初始化相机内参
    fx = 3152.1064;
    fy = 3152.2821;
    u0 = 628.150561;
    v0 = 552.058676;
    dist_coeffs = {-0.0142718, -2.30481, 0.000284482, -0.000295115, 70.6747};

    // 初始化平面方程参数
    plane_params = {
        {"A", -0.030653},
        {"B", 3.3608},
        {"C", -1},
        {"D", 203.71}
    };

    // 初始化变换矩阵
    /********************************************
     * 标定后写入文件，初始化时读取文件获得
     * ******************************************/
    initializeTransformationMatrix(29.9408, -0.446599, 137.057);
}

void Pix2World::initializeTransformationMatrix(double rx_deg, double ry_deg, double rz_deg)
{
    // 将欧拉角转换为弧度
    rx_rad = rx_deg * M_PI / 180.0;
    ry_rad = ry_deg * M_PI / 180.0;
    rz_rad = rz_deg * M_PI / 180.0;

    // 计算相机到标定坐标系的旋转矩阵（使用 ZYX 旋转顺序）
    R_cam_to_calib = eulerToRotationMatrix(rx_rad, ry_rad, rz_rad, "zyx");

    // 相机到标定坐标系的平移向量
    T_cam_to_calib = {-92.5207, -88.9023, -183.553};
}

void Pix2World::EyeHandCom(double rx,double ry,double rz,float x,float y,float z){
    initializeTransformationMatrix(rx,ry,rz);

    T_cam_to_calib = {x, y, z};
}

QVector3D Pix2World::pixelToCamera(double u, double v)
{
    // 步骤 1: 计算归一化坐标
    double x = (u - u0) / fx;
    double y = (v - v0) / fy;

    // 步骤 2: 畸变矫正
    double r_sq = x*x + y*y;
    double k1 = dist_coeffs[0];
    double k2 = dist_coeffs[1];
    double p1 = dist_coeffs[2];
    double p2 = dist_coeffs[3];
    double k3 = dist_coeffs[4];

    double radial_x = x*(1 + k1*r_sq + k2*pow(r_sq, 2) + k3*pow(r_sq, 3));
    double radial_y = y*(1 + k1*r_sq + k2*pow(r_sq, 2) + k3*pow(r_sq, 3));

    double tangential_x = 2*p1*x*y + p2*(r_sq + 2*x*x);
    double tangential_y = p1*(r_sq + 2*y*y) + 2*p2*x*y;

    x = radial_x + tangential_x;
    y = radial_y + tangential_y;

    // 步骤 3: 计算深度 t
    double A = plane_params["A"];
    double B = plane_params["B"];
    double C = plane_params["C"];
    double D = plane_params["D"];

    double denominator = A*x + B*y + C;
    if (std::abs(denominator) < 1e-6) {
        qDebug() << "分母接近零，无法计算深度";
        return {0, 0, 0};
    }

    double t = -D / denominator;
    float Xc = x*t;
    float Yc = y*t;
    float Zc = t;

    // 步骤 4: 计算相机坐标系下的 3D 坐标
    return {Xc, Yc, Zc};
}

QVector3D Pix2World::transformCoordinates(const QVector3D &coords, const QMatrix4x4 &rotationMatrix, const QVector3D &translationVector)
{
    QMatrix4x4 transformationMatrix = rotationMatrix;

    // 设置平移向量
    transformationMatrix(0, 3) = translationVector.x();
    transformationMatrix(1, 3) = translationVector.y();
    transformationMatrix(2, 3) = translationVector.z();

    return transformationMatrix.map(coords);
}

QMatrix4x4 Pix2World::eulerToRotationMatrix(float rx, float ry, float rz, const QString &order)
{
    QMatrix4x4 R;

    // 绕 Z 轴旋转
    QMatrix4x4 Rz;
    Rz(0,0) = cosf(rz); Rz(0,1) = -sinf(rz); Rz(0,2) = 0;
    Rz(1,0) = sinf(rz); Rz(1,1) = cosf(rz);  Rz(1,2) = 0;
    Rz(2,0) = 0;          Rz(2,1) = 0;           Rz(2,2) = 1;

    // 绕 Y 轴旋转
    QMatrix4x4 Ry;
    Ry(0,0) = cosf(ry); Ry(0,1) = 0; Ry(0,2) = sinf(ry);
    Ry(1,0) = 0;          Ry(1,1) = 1; Ry(1,2) = 0;
    Ry(2,0) = -sinf(ry); Ry(2,1) = 0; Ry(2,2) = cosf(ry);

    // 绕 X 轴旋转
    QMatrix4x4 Rx;
    Rx(0,0) = 1; Rx(0,1) = 0;          Rx(0,2) = 0;
    Rx(1,0) = 0; Rx(1,1) = cosf(rx); Rx(1,2) = -sinf(rx);
    Rx(2,0) = 0; Rx(2,1) = sinf(rx); Rx(2,2) = cosf(rx);

    // 根据旋转顺序组合旋转矩阵
    if (order == "zyx") {
        R = Rz * Ry * Rx;
    } else {
        qDebug() << "不支持的旋转顺序";
    }

    return R;
}

double Pix2World::calculateError(const QVector3D &estimated, const QVector3D &real)
{
    return sqrt(pow(estimated.x() - real.x(), 2) +
                pow(estimated.y() - real.y(), 2) +
                pow(estimated.z() - real.z(), 2));
}

QString Pix2World::pt2World(double u, double v, QVector3D base_coord, double rx_rel_rad, double ry_rel_rad, double rz_rel_rad)
{
    try {
        // 步骤 1: 像素坐标 -> 相机坐标系 3D 坐标
        QVector3D camera_coords = pixelToCamera(u, v);
        qDebug() << "相机坐标系下的坐标 (X, Y, Z):" << camera_coords;

        // 步骤 2: 相机坐标系 -> 标定坐标系（激光扫到位置坐标系）
        QVector3D calib_coords = transformCoordinates(camera_coords, R_cam_to_calib, T_cam_to_calib);
        qDebug() << "标定坐标系下的坐标:" << calib_coords;

        // 步骤 3: 计算相对旋转矩阵（使用 ZYX 旋转顺序）
        QMatrix4x4 R_calib_to_current = eulerToRotationMatrix(rx_rel_rad, ry_rel_rad, rz_rel_rad, "zyx");

        // 步骤 4: 标定坐标系 -> 基坐标系
        QVector3D current_coords = transformCoordinates(calib_coords, R_calib_to_current, base_coord);
        qDebug() << "基坐标系下的坐标:" << current_coords;

        // 返回结果
        /********************************************
         * 实际格式根据系统修改
         * ******************************************/
        return QString("(%1, %2, %3)")
            .arg(current_coords.x(), 0, 'f', 3)
            .arg(current_coords.y(), 0, 'f', 3)
            .arg(current_coords.z(), 0, 'f', 3);

    } catch (...) {
        qDebug() << "发生未预期错误";
        return "Error";
    }
}

// 计算焊枪方向向量
QVector3D Pix2World::calculateDirectionVector(const QVector3D& weldPoint) {
    // 实际应根据几何关系确定cPoint，此处保持原公式
    // 注意：请在跟踪前加入cPOse创建逻辑,如加个按钮（同时可以用按钮设置是否打开位姿调整）
    // double x0 = 0, y0 = 0, z0 = 0, R = 0; // 应替换为currentPose
    // QVector3D cPoint(x0 - 20, y0, z0 - R);
    return (weldPoint - cPoint).normalized();
}

// 生成Z轴对齐的旋转矩阵
QMatrix4x4 Pix2World::rotationMatrixToZAxis(const QVector3D& direction) {
    QVector3D zAxis = direction.normalized();   //单位化

    // 选择参考向量用于构建坐标系
    // 避免使用与目标向量接近的参考向量
    QVector3D ref;
    if (fabs(zAxis.x()) < 0.6f && fabs(zAxis.y()) < 0.6f) {
        ref = QVector3D(0, 0, 1);  // 如果向量不接近Z轴，使用Z轴作为参考
    } else {
        ref = QVector3D(1, 0, 0);  // 否则使用X轴作为参考
    }

    // 构建正交坐标系:
    // 1. 新Y轴 = (新Z轴 × 参考向量) 然后归一化
    // 2. 新X轴 = (新Y轴 × 新Z轴) 自动归一化和正交
    QVector3D yAxis = QVector3D::crossProduct(zAxis, ref).normalized();
    QVector3D xAxis = QVector3D::crossProduct(yAxis, zAxis).normalized();

    QMatrix4x4 rotation;
    rotation.setColumn(0, QVector4D(xAxis, 0));
    rotation.setColumn(1, QVector4D(yAxis, 0));
    rotation.setColumn(2, QVector4D(zAxis, 0));
    return rotation;
}

// 旋转矩阵转欧拉角（处理万向锁）- 使用float
void Pix2World::rotationMatrixToEuler(const QMatrix4x4& R, float& rx, float& ry, float& rz, const QString& order) {
    if (order != "zyx") return;

    float r00 = R(0,0), r10 = R(1,0), r20 = R(2,0);
    float r01 = R(0,1), r11 = R(1,1), r21 = R(2,1);
    float r02 = R(0,2), r12 = R(1,2), r22 = R(2,2);

    // 处理万向锁情况 (当cos(ry)接近0时)
    if (fabs(r20) > 0.9999f) {
        // 万向锁情况
        rz = 0.0f;
        if (r20 < 0) {  // ry = 90°
            ry = static_cast<float>(M_PI / 2);
            rx = atan2f(-r01, -r02);
        } else {  // ry = -90°
            ry = static_cast<float>(-M_PI / 2);
            rx = atan2f(r01, r02);
        }
    } else {
        // 一般情况
        ry = -asinf(r20);
        rx = atan2f(r21, r22);
        rz = atan2f(r10, r00);
    }
}

// 焊枪指向主函数 - 使用float
void Pix2World::calculateNewOrientation(
    const QVector3D& weldPoint,  // 焊接中心点（世界坐标系）
    float rx_rad, float ry_rad, float rz_rad,  // 当前工具坐标系欧拉角（弧度）
    float& new_rx, float& new_ry, float& new_rz)  // 输出新欧拉角（弧度）
{
    // 1. 计算方向向量
    QVector3D direction = weldPoint;
    direction.normalize();

    // 2. 将方向向量转换到工具坐标系
    QMatrix4x4 currentRotation = eulerToRotationMatrix(rx_rad, ry_rad, rz_rad, "zyx");
    QVector3D directionInToolFrame = currentRotation.inverted() * direction;

    // 3. 创建使工具Z轴对齐方向向量的旋转矩阵（工具坐标系）
    QMatrix4x4 alignRotation = rotationMatrixToZAxis(directionInToolFrame);

    // 4. 计算组合旋转（注意乘法顺序）
    // 正确顺序：先应用当前旋转，再应用对齐旋转
    QMatrix4x4 combinedRotation = currentRotation * alignRotation;

    // 5. 转换为欧拉角
    rotationMatrixToEuler(combinedRotation, new_rx, new_ry, new_rz);
}

// 角度差计算（考虑周期性）- 使用float
float Pix2World::angleDiff(float a, float b) {
    float diff = a - b;
    // 将角度差规范到[-π, π]
    diff = fmodf(diff + static_cast<float>(M_PI), 2.0f * static_cast<float>(M_PI));
    if (diff < 0) diff += 2.0f * static_cast<float>(M_PI);
    return diff - static_cast<float>(M_PI);
}

// 寻找最优rz_adjust值 - 使用float
float Pix2World::findOptimalRzAdjust(
    const QMatrix4x4& R_temp,
    const QMatrix4x4& R2_current,
    float rx_orig, float ry_orig, float rz_orig,
    Robot *robot ,
    int steps)
{
    float best_rz_adjust = 0;
    float min_total_change = std::numeric_limits<float>::max();

    // 提取临时旋转矩阵的欧拉角
    float rx_temp, ry_temp, rz_temp;
    rotationMatrixToEuler(R_temp, rx_temp, ry_temp, rz_temp);

    rm_current_arm_state_t current_state;
    rm_inverse_kinematics_params_t params;
    float new_joint_position[ARM_DOF];
    int ret = rm_get_current_arm_state(robot->handle, &current_state);
    if (ret != 0 ){
        qDebug() << "无法获取机械臂位姿最优rz_adjust求解失败";
        return -999;
    }else{
        std::memcpy(params.q_in,current_state.joint,ARM_DOF);
    }
    params.flag = 1;

    float total_change=-1;
    pose_temp.position.x /=1000;
    pose_temp.position.y /=1000;
    pose_temp.position.z /=1000;

    // 尝试不同的rz_adjust值
    for (int i = 0; i < steps; i++) {
        // 候选rz_adjust值 (0°到360°之间)
        // LOGDEBUG<<"第"<<i<<"/"<<steps<<"个角度";
        float candidate = (i * 2.0f * static_cast<float>(M_PI)) / steps-static_cast<float>(M_PI); // 弧度

        // 绕Z轴的旋转矩阵
        QMatrix4x4 Rz;
        Rz(0,0) = cosf(candidate); Rz(0,1) = -sinf(candidate); Rz(0,2) = 0;
        Rz(1,0) = sinf(candidate); Rz(1,1) = cosf(candidate);  Rz(1,2) = 0;
        Rz(2,0) = 0;             Rz(2,1) = 0;               Rz(2,2) = 1;

        // 应用Z轴旋转调整
        QMatrix4x4 R_final = R_temp * Rz;

        // 转换为欧拉角
        rotationMatrixToEuler(R_final, pose_temp.euler.rx, pose_temp.euler.ry, pose_temp.euler.rz);
        params.q_pose = pose_temp;
        rm_algo_set_redundant_parameter_traversal_mode(false);

        int ret = rm_algo_inverse_kinematics(robot->handle,params,new_joint_position);
        if(ret!=0){
            // LOGDEBUG<<ret;
            continue;
        }
        total_change=0;

        // 总变化量（加权）
        for(int j=2;j<ARM_DOF;j++){
            total_change += abs(new_joint_position[j]-params.q_in[j])*j;
        }

        // 更新最优解
        if (total_change < min_total_change) {
            min_total_change = total_change;
            best_rz_adjust = candidate;
        }
    }

    if(total_change==-1){
        qDebug() << "遍历所有角度均逆解失败";
        return -999;
    }

    return best_rz_adjust;
}

// 调整位姿使其Z轴指向P1坐标系中的中心点 - 使用float
void Pix2World::adjustPoseToPointAt(
    const rm_pose_t& P1,
    const rm_pose_t& P2,
    const QVector3D& center_local,
    rm_pose_t& P2_new,
    Robot *robot)
{
    // 1. 计算P1的旋转矩阵
    QMatrix4x4 R1 = eulerToRotationMatrix(P1.euler.rx, P1.euler.ry, P1.euler.rz, "zyx");

    // 2. 将中心点转换到基坐标系: C = R1 * C_local + P1.position
    QVector3D C_local(center_local.x(), center_local.y(), center_local.z());
    QVector3D C = R1.map(C_local) + QVector3D(P1.position.x, P1.position.y, P1.position.z);

    // 3. 计算从P2位置指向中心点C的向量 (基坐标系中)
    QVector3D P2_pos(P2.position.x, P2.position.y, P2.position.z);
    QVector3D vec_base = C - P2_pos;

    // 4. 获取P2当前的旋转矩阵
    QMatrix4x4 R2_current = eulerToRotationMatrix(P2.euler.rx, P2.euler.ry, P2.euler.rz, "zyx");

    // 5. 将基坐标系中的向量转换到P2坐标系中
    QVector3D vec_R2 = R2_current.inverted().map(vec_base);

    // 6. 计算将P2坐标系的Z轴对齐到此向量的旋转矩阵
    QMatrix4x4 R_align = rotationMatrixToZAxis(vec_R2);

    // 7. 计算新的旋转矩阵: 当前旋转与对齐旋转的组合
    QMatrix4x4 R_temp = R2_current * R_align;

    // 8. 寻找最优的rz_adjust值
    pose_temp = P2;
    float rz_adjust = findOptimalRzAdjust(
        R_temp, R2_current,
        P2.euler.rx, P2.euler.ry, P2.euler.rz,
        robot,
        360);

    if (rz_adjust==-999){
        P2_new.euler.rz = -4;
        return;
    }

    // 9. 应用最优的rz_adjust
    QMatrix4x4 Rz;
    Rz(0,0) = cosf(rz_adjust); Rz(0,1) = -sinf(rz_adjust); Rz(0,2) = 0;
    Rz(1,0) = sinf(rz_adjust); Rz(1,1) = cosf(rz_adjust);  Rz(1,2) = 0;
    Rz(2,0) = 0;             Rz(2,1) = 0;               Rz(2,2) = 1;

    QMatrix4x4 R2_new = R_temp * Rz;

    // 10. 将新旋转矩阵转换为欧拉角
    rotationMatrixToEuler(R2_new, P2_new.euler.rx, P2_new.euler.ry, P2_new.euler.rz);

    // 11. 位置保持不变
    P2_new.position = P2.position;

    qDebug() << "最优rz_adjust =" << rz_adjust * 180.0f / static_cast<float>(M_PI) << "°";
}

// 基于轨迹文件调整最后一个位姿
bool Pix2World::adjustLastPoseFromJsonFile(
    const QString& jsonFilePath,
    rm_pose_t& P1,
    rm_pose_t& P2,
    rm_pose_t& P2_new,
    QVector3D& center_point,
    bool byLastIf,
    Robot *robot)
{
    // 1. 读取JSON文件
    QFile file(jsonFilePath);
    if (!file.open(QIODevice::ReadOnly)) {
        qDebug() << "无法打开JSON文件:" << jsonFilePath;
        return false;
    }

    QByteArray data = file.readAll();
    QJsonDocument doc = QJsonDocument::fromJson(data);
    if (doc.isNull()) {
        qDebug() << "无效的JSON文档";
        return false;
    }

    // 2. 提取位姿数据
    QJsonObject root = doc.object();
    QJsonArray posesArray = root["pose"].toArray();
    if (posesArray.isEmpty()) {
        qDebug() << "JSON文件中没有位姿数据";
        return false;
    }

    // 3. 获取第一个位姿作为P1
    QJsonArray firstPoseData = posesArray.first().toArray();
    if (firstPoseData.size() < 6) {
        qDebug() << "第一个位姿数据格式错误";
        return false;
    }

    P1.position.x = firstPoseData[0].toDouble() * 1000.0f; // 米转换为毫米
    P1.position.y = firstPoseData[1].toDouble() * 1000.0f;
    P1.position.z = firstPoseData[2].toDouble() * 1000.0f;
    P1.euler.rx = firstPoseData[3].toDouble(); // 保持弧度
    P1.euler.ry = firstPoseData[4].toDouble();
    P1.euler.rz = firstPoseData[5].toDouble();

    qDebug() << "原始第一个位姿: x=" << P1.position.x << "y=" << P1.position.y << "z=" << P1.position.z
             << "rx=" << P1.euler.rx << "ry=" << P1.euler.ry << "rz=" << P1.euler.rz;

    // 4. 获取最后一个位姿作为P2
    QJsonArray lastPoseData = posesArray.last().toArray();
    if (lastPoseData.size() < 6) {
        qDebug() << "最后一个位姿数据格式错误";
        return false;
    }

    P2.position.x = lastPoseData[0].toDouble() * 1000.0f; // 米转换为毫米
    P2.position.y = lastPoseData[1].toDouble() * 1000.0f;
    P2.position.z = lastPoseData[2].toDouble() * 1000.0f;
    P2.euler.rx = lastPoseData[3].toDouble(); // 保持弧度
    P2.euler.ry = lastPoseData[4].toDouble();
    P2.euler.rz = lastPoseData[5].toDouble();



    qDebug() << "原始最后一个位姿: x=" << P2.position.x << "y=" << P2.position.y << "z=" << P2.position.z
             << "rx=" << P2.euler.rx << "ry=" << P2.euler.ry << "rz=" << P2.euler.rz;

    if (byLastIf){
        rm_pose_t temp = P1;
        P1 = P2;
        P2 = temp;
    }//如果用最后一个作为基准，则将最后一个作为P1，第一个作为P2

    // 5. 变换P2使其Z轴指向圆心
    QVector3D center_local = center_point; // 在P1坐标系中的中心点位置 (x, y, z) 毫米

    // 6. 调用调整函数
    adjustPoseToPointAt(P1, P2, center_local, P2_new,robot);
    if(P2_new.euler.rz == -4){
        qDebug() << "机械臂状态获取失败";
        return false;
    }
    // P2_new.euler.rz = P2.euler.rz;

    // 7. 计算中心点在基坐标系中的位置
    QMatrix4x4 R1 = eulerToRotationMatrix(P1.euler.rx, P1.euler.ry, P1.euler.rz, "zyx");
    center_point = R1.map(center_local) + QVector3D(P1.position.x, P1.position.y, P1.position.z);

    return true;
}

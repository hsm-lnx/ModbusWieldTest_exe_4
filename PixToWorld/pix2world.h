#ifndef PIX2WORLD_H
#define PIX2WORLD_H

#include <QObject>
#include <QWidget>
#include <QString>
#include <QMatrix4x4>
#include <QVector3D>
#include <Robot/rm_define.h>
#include <Robot/robot.h>
#include <vector>

class Pix2World : public QObject
{
    Q_OBJECT
public:
    explicit Pix2World(QObject *parent = nullptr);
    rm_pose_t pose_temp;

    // 像素到世界坐标转换
    QString pt2World(double u, double v, QVector3D base_coord, double rx_rel_rad, double ry_rel_rad, double rz_rel_rad);

    void EyeHandCom(double rx,double ry,double rz,float x,float y,float z);

    // 角度变换相关函数声明
    QVector3D calculateDirectionVector(const QVector3D& weldPoint); //计算方向向量
    QVector3D cPoint; //用于存储
    QMatrix4x4 rotationMatrixToZAxis(const QVector3D& direction);   //计算方向向量转换到Z轴的旋转矩阵
    void rotationMatrixToEuler(const QMatrix4x4& R, float& rx, float& ry, float& rz, const QString& order = "zyx");  //实现旋转矩阵到欧拉角的运算
    void calculateNewOrientation(
        const QVector3D& weldPoint,
        float rx_rad, float ry_rad, float rz_rad,
        float& new_rx, float& new_ry, float& new_rz
        );  //计算新角度的主函数

    // 新增函数：基于轨迹起点调整终点位姿
    void adjustPoseToPointAt(
        const rm_pose_t& P1,
        const rm_pose_t& P2,
        const QVector3D& center_local,
        rm_pose_t& P2_new,
        Robot *robot);

    // 新增函数：基于轨迹文件调整最后一个位姿
    bool adjustLastPoseFromJsonFile(
        const QString& jsonFilePath,
        rm_pose_t& P1,
        rm_pose_t& P2,
        rm_pose_t& P2_new,
        QVector3D& center_point,
        bool byFirstIf,
        Robot *robot);

private:
    // 角度差计算（考虑周期性）
    float angleDiff(float a, float b);

    // 寻找最优rz_adjust值
    float findOptimalRzAdjust(
        const QMatrix4x4& R_temp,
        const QMatrix4x4& R2_current,
        float rx_orig, float ry_orig, float rz_orig,
        Robot *robot,
        int steps = 72);

    // 欧拉角到旋转矩阵（使用float）
    QMatrix4x4 eulerToRotationMatrix(float rx, float ry, float rz, const QString& order = "zyx");

    // 相机内参
    double fx;
    double fy;
    double u0;
    double v0;
    QVector<double> dist_coeffs;

    // 平面方程参数
    QMap<QString, double> plane_params;

    // 相机到标定坐标系的变换矩阵和平移向量
    QMatrix4x4 R_cam_to_calib;
    QVector3D T_cam_to_calib;

    // 相机外参（欧拉角）
    double rx_rad;
    double ry_rad;
    double rz_rad;

    // 初始化变换矩阵
    void initializeTransformationMatrix(double rx_deg, double ry_deg, double rz_deg);

    // 像素到相机坐标系转换
    QVector3D pixelToCamera(double u, double v);

    // 坐标系变换：原坐标、旋转、平移
    QVector3D transformCoordinates(const QVector3D& coords, const QMatrix4x4& rotationMatrix, const QVector3D& translationVector);

    // 计算误差
    double calculateError(const QVector3D& estimated, const QVector3D& real);

signals:
    void currentCoords(QVector3D current_coords);
};

#endif // PIX2WORLD_H

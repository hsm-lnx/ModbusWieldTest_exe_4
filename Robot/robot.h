#ifndef ROBOT_H
#define ROBOT_H

#include <QObject>
#include <QTcpServer>
#include <QTcpSocket>
#include <QThread>
#include <QTimer>
#include <QTime>
#include <QRandomGenerator>
#include <cmath>
#include <QSemaphore>
#include "rm_define.h"
#include "rm_interface.h"
#include "rm_service.h"
//Windows
#ifdef _WIN32
#define SLEEP_MS(ms) Sleep(ms)
#define SLEEP_S(s) Sleep((s) * 1000)
#define usleep(us) Sleep((us) / 1000)  // No usleep, use Sleep instead
//Linux
#else
#include <unistd.h>
#include <sys/time.h>
#define SLEEP_MS(ms) usleep((ms) * 1000)
#define SLEEP_S(s) sleep(s)
#endif


#define LOGDEBUG qDebug()<<__FILE__<<__LINE__

// 在signals部分添加安装位姿设置完成信号
class Robot : public QObject
{
    Q_OBJECT
public:
    explicit Robot(QObject *parent = nullptr);
    ~Robot();

    QTimer *sendTimer;
    bool connectFlag;
    void connectToRobot(QString IP, quint16 PORT);
    void clientDisconnected();
    void setVolumn(int);
    void setMergeRa(int);
    void setLoop(int);
    bool  ifReady;
    int gap = 200;
    rm_pose_t last_return;
    int trajectory_connect = 0; // 轨迹连接
    bool Strans(rm_pose_t, rm_pose_t, rm_pose_t);
    bool Rtrans(rm_pose_t, rm_pose_t, int);
    rm_robot_handle *handle = NULL;
    rm_force_position_move_t rfp;
    // ==================== 心跳检测相关函数 ====================
    void startHeartbeat();         // 开始心跳
    void stopHeartbeat();          // 停止心跳
    bool isConnected();            // 检查连接状态

public slots:
    bool set_arm_install_frame(float&);
    void sendBotDataToArm(const rm_pose_t& c); // 接收主线程的 botData 送到机械臂
    bool poseCheck();
    void sendTimeron();
    void sendTimeroff();
    // ==================== 心跳检测相关函数 ====================
    void sendHeartbeat();          // 发送心跳
    void checkHeartbeat();         // 检查心跳
    void attemptReconnect();       // 尝试重连

signals:
    void seamDataReady(const QByteArray& data); //发送当前机械臂位姿到主线程待激光求解
    void connectsuccess();
    void poseChecked();
    // 安装位姿设置完成
    void armInstallFrameSet(float accumulated_angle);
    // ==================== 心跳检测相关函数 ====================
    void heartbeatStatusChanged(bool status);  // 心跳状态变化
    void connectionQualityChanged(int quality); // 连接质量变化
    void reconnectAttempt(int attempt, int maxAttempts); // 重连尝试
    void reconnectSuccess();       // 重连成功
    void reconnectFailed();        // 重连失败
    void heartbeatTimeout();       // 心跳超时

private slots:
    void getPose();


private:
    QString getRandomPose();
    QByteArray botToSeam(const QString&);
    QSemaphore *getposeSem;

    int arm_dof;

    int v; // 速度
    int r;  // 交融半径

    int block = 0; // 阻塞
    int loop; // 圆弧运动圈数

    int workframe = 0;

    // ==================== 心跳检测相关函数 ====================
    QTimer *heartbeatTimer;       // 心跳定时器
    QTimer *reconnectTimer;        // 重连定时器
    int heartbeatInterval;         // 心跳间隔（毫秒）
    int heartbeatTimeoutMs;          // 心跳超时（毫秒）
    int reconnectAttempts;         // 重连尝试次数
    int maxReconnectAttempts;      // 最大重连尝试次数
    int reconnectInterval;         // 重连间隔（毫秒）
    bool isHeartbeatActive;        // 心跳是否激活
    QString lastHeartbeatTime;     // 最后心跳时间
    QString armIP;                 // 机械臂IP地址
    quint16 armPORT;               // 机械臂端口


};

#endif // ROBOT_H

#include "robot.h"

#include <QCoreApplication>

Robot::Robot(QObject *parent)
    : QObject{parent}
{
    connectFlag = false;
    ifReady = false;

    sendTimer = new QTimer(this);
    connect(sendTimer, &QTimer::timeout, this, &Robot::getPose);

    // 心跳相关初始化
    heartbeatTimer = new QTimer(this);
    reconnectTimer = new QTimer(this);
    heartbeatInterval = 3000;      // 3秒心跳间隔
    heartbeatTimeoutMs = 10000;      // 10秒心跳超时
    maxReconnectAttempts = 5;      // 最大重连5次
    reconnectInterval = 2000;      // 初始重连间隔2秒
    isHeartbeatActive = false;

    connect(heartbeatTimer, &QTimer::timeout, this, &Robot::sendHeartbeat);
    connect(reconnectTimer, &QTimer::timeout, this, &Robot::attemptReconnect);

    // 初始化线程模式为三线程
    rm_init(RM_TRIPLE_MODE_E);
    rm_set_log_call_back(NULL, 3);

    // 获取API版本
    char *version = rm_api_version();
    LOGDEBUG<<"api version: "<<version;

}

Robot::~Robot()
{
    sendTimer->stop();
    delete sendTimer;
    rm_delete_robot_arm(handle);
    rm_destory();

}


/**机械臂连接与断开设置**/
void Robot::connectToRobot(QString IP, quint16 PORT)
{
    armIP = IP;
    armPORT = PORT;

    if (connectFlag) {
        qDebug() << "机械臂已经连接";
        return;
    }
    else{
        std::string ip = IP.toStdString();
        const char* robotip = ip.c_str();
        // 创建机械臂控制句柄
        handle = rm_create_robot_arm(robotip,PORT);
        if( handle->id  == -1)
        {
            rm_delete_robot_arm(handle);
            LOGDEBUG<<"arm connect err...";
            emit heartbeatStatusChanged(false);
            return;
        }
        else{
            // 获取机械臂基本信息
            rm_robot_info_t info;
            rm_get_robot_info(handle, &info);
            arm_dof = info.arm_dof;
            LOGDEBUG<<QString("connect success,arm id %1, robot model:%2, force_type:%3")
                            .arg(handle->id).arg(info.arm_model).arg(info.force_type);
        }

        int ret = 0;
        //获取型号以及版本信息
        rm_arm_software_version_t software_info;
        ret = rm_get_arm_software_info(handle,&software_info);
        if(ret != 0)
        {
            LOGDEBUG<<QString("[rm_get_arm_software_info] result : %1").arg(ret);
            emit heartbeatStatusChanged(false);
            return;
        }
        else
        {
            LOGDEBUG<<QString("Arm Product_version: %1").arg(software_info.product_version);
            LOGDEBUG<<QString("Arm Plan_version: %1").arg(software_info.plan_info.version);
            LOGDEBUG<<QString("Plan Bulid_time: %2").arg(software_info.plan_info.build_time);
        }
        //rm_change_work_frame(handle, "World");
        // const char *work_name = "World3";
        // rm_delete_work_frame(handle, work_name);
        // rm_pose_t pose;
        // pose.position.x = 0.0f;
        // pose.position.y = 0.0f;
        // pose.position.z = -0.385f;
        // pose.euler.rx = 0.0f;
        // pose.euler.ry = 0.0f;
        // pose.euler.rz = 0.0f;
        // //调用函数设置工作坐标系
        // int ret1 = rm_set_manual_work_frame(handle, work_name, pose);
        // if(ret1){
        //     LOGDEBUG << "机械臂设置工作坐标系错误，错误码：" <<ret1;
        // }
        rm_change_tool_frame(handle, "TEST2");
        //rm_set_install_pose(handle, 0, 0, 0);
        // int r = rm_start_force_position_move(handle);
        // if( r == 0)
        // {
        //     LOGDEBUG<<"start_force_position_move success...";
        // }
        // else{
        //     LOGDEBUG<<QString("start_force_position_move failed : %1").arg(r);
        //     return;
        // }
        rm_realtime_push_config_t config;
        config.cycle = 50;
        config.enable = true;
        config.force_coordinate = -1;
        config.port = 8089;
        strcpy(config.ip, "192.168.1.20");
        config.custom_config.expand_state = 0;
        config.custom_config.joint_speed = 0;
        config.custom_config.lift_state = 0;
        config.custom_config.arm_current_status = 1;
        int re = rm_set_realtime_push(handle, config);
        if(re == 0){
            emit connectsuccess();
            connectFlag = true;
            LOGDEBUG<<"rm_set_realtime_pushed";
            startHeartbeat(); // 启动心跳
        }else{
            LOGDEBUG<<QString("rm_set_realtime_push failed : %1").arg(re);
            emit heartbeatStatusChanged(false);
            return;
        }

    }
}


void Robot::clientDisconnected()
{
    sendTimer->stop();
    // rm_delete_robot_arm(handle);
    // rm_destory();
    connectFlag = false;
    int r = rm_stop_force_position_move(handle);
    if( r == 0)
    {
        LOGDEBUG<<"stop_force_position_move success...";
    }
    else{
        LOGDEBUG<<QString("stop_force_position_move failed : %1").arg(r);
        return;
    }
    // 更新日志
    LOGDEBUG << "机械臂断开连接:192.168.1.19:8080";
}

void Robot::setVolumn(int curV)
{
    v = curV;
}

void Robot::setMergeRa(int curRa)
{
    r = curRa;
}

void Robot::setLoop(int curL)
{
    loop = curL;
}
/****展会用，临时轨迹函数(两个)****/
bool Robot::Strans(rm_pose_t origin, rm_pose_t otm, rm_pose_t mid)
{
    if(connectFlag){
        int ret1 = rm_moves(handle, origin, v, r, 1, 0);
        if(ret1 == 0){   //将目标位姿写入机械臂执行运动
            int ret2 = rm_moves(handle, otm, v, r, 1, 0);
            if(ret2 == 0){
                int ret3 = rm_moves(handle, mid, v, r, 0, 0);
                if(ret3 == 0){
                    return true;
                }else{
                    LOGDEBUG<<QString("错误码%1").arg(ret3);
                    LOGDEBUG<<"机械臂运动执行出错：mid";
                    return false;
                }
            }else{
                LOGDEBUG<<QString("错误码%1").arg(ret2);
                LOGDEBUG<<"机械臂运动执行出错：otm";
                return false;
            }

        }else{
            LOGDEBUG<<QString("错误码%1").arg(ret1);
            LOGDEBUG<<"机械臂运动执行出错：origin";
            return false;
        }
    }else {
        LOGDEBUG << "机械臂未连接，无法发送数据";
        return false;
    }
}

bool Robot::Rtrans(rm_pose_t R00, rm_pose_t R01, int r_v)
{
    if(connectFlag){
        int ret1 = rm_movel(handle, R00, r_v, r, 0, 0);
        if(ret1 == 0 || ret1 == 1){
            int ret2 = rm_movel(handle, R01, r_v, r, 0, 0);
            if(ret2 == 0 || ret2 == 1){
                return true;
            }else{
                LOGDEBUG<<QString("错误码%1").arg(ret2);
                LOGDEBUG<<"机械臂运动执行出错：R01";
                return false;
            }
        }else{
            LOGDEBUG<<QString("错误码%1").arg(ret1);
            LOGDEBUG<<"机械臂运动执行出错：R00";
            return false;
        }

    }else {
        LOGDEBUG << "机械臂未连接，无法发送数据";
        return false;
    }
}

bool Robot::set_arm_install_frame(float& accumulated_angle)
{
    LOGDEBUG << "收到累积角度值 = " << accumulated_angle << "度";

    int poseResult = rm_set_install_pose(handle, accumulated_angle, 0, 0);
    if (poseResult != 0) {
        LOGDEBUG << "set_arm_install_frame: 设置安装姿态失败，错误码 = " << poseResult;
    } else {
        LOGDEBUG << "set_arm_install_frame: 成功设置安装姿态，角度 = " << accumulated_angle;
        const char *work_name = "World3";
        rm_pose_t poseUpdate;

        // 转换角度为弧度
        float angleRad = accumulated_angle * M_PI / 180.0f;

        // 计算工作坐标系原点在世界坐标系中的位置
        // 使用与robot.cpp中相同的距离值0.385f
        poseUpdate.position.x = 0.0f;
        // poseUpdate.position.y = 0.0f;
        // poseUpdate.position.z = -0.385f;
        float y_val = 0.385f * sin(angleRad);
        if (fabs(y_val) < 1e-6f) {
            y_val = 0.0f;
        }
        poseUpdate.position.y = y_val; // y坐标 = L * sin(α)

        // 计算z坐标，如果数值特别小则设为0
        float z_val = -0.385f * cos(angleRad);
        if (fabs(z_val) < 1e-6f) {
            z_val = 0.0f;
        }
        poseUpdate.position.z = z_val; // z坐标

        // 设置工作坐标系的旋转角度（绕X轴旋转）
        poseUpdate.euler.rx = 0.0f;
        poseUpdate.euler.ry = 0.0f;
        poseUpdate.euler.rz = 0.0f;
        // 更新工作坐标系
        int updateResult = rm_update_work_frame(handle, work_name, poseUpdate);
        if (updateResult != 0) {
            LOGDEBUG << "rm_update_work_frame: 更新工作坐标系失败，错误码 = " << updateResult;
            return false;
        } else {
            LOGDEBUG << "rm_update_work_frame: 成功更新工作坐标系 "  << "计算的工作坐标系位置 - x=" << poseUpdate.position.x
                    << ", y=" << poseUpdate.position.y << ", z=" << poseUpdate.position.z << work_name;
            int ret = rm_change_work_frame(handle, work_name);
            if(ret != 0){
                LOGDEBUG << "rm_change_work_frame: 更新工作坐标系失败，错误码 = " << ret;
                return false;
            }else{
                emit armInstallFrameSet(accumulated_angle);
                return true;
            }
        }
        return true;
    }
}


/**机械臂当前位姿发给激光**/
void Robot::getPose()
{
    //rm_current_arm_state_t current_state;
    //if (!ifReady && rm_get_current_arm_state(handle, &current_state) == 0){
    //    if(fabs(last_return.position.x-current_state.pose.position.x) <= 0.00005){
    //        LOGDEBUG<<"已到达上一识别点，发送下一点位";
    //        ifReady=true;
    //    }else{
    //        LOGDEBUG<<"尚未达到上一识别点";
    //    }
    //}
    if (ifReady){
        QString data = getRandomPose();
        QByteArray seamData = botToSeam(data);   //转换为机械臂发来的数据格式(4,x,y,z,Rx,Ry,Rz,E1,E2,E3)

        // 子线程通过信号将 当前机械臂位姿 发送给主线程
        emit seamDataReady(seamData);
    }
}

QString Robot::getRandomPose()
{
    rm_current_arm_state_t current_state;
    QString pose;

    if (rm_get_current_arm_state(handle, &current_state) == 0) {
        float x = current_state.pose.position.x * 1000;
        float y = current_state.pose.position.y * 1000;
        float z = current_state.pose.position.z * 1000;
        float pw = current_state.pose.quaternion.w;
        float px = current_state.pose.quaternion.x;
        float py = current_state.pose.quaternion.y;
        float pz = current_state.pose.quaternion.z;
        float Rx = current_state.pose.euler.rx;
        float Ry = current_state.pose.euler.ry;
        float Rz = current_state.pose.euler.rz;


        pose = QString::number(x,'f',4) + "," +
                       QString::number(y,'f',4) + "," +
                       QString::number(z,'f',4) + "," +
                       QString::number(pw) + "," +
                       QString::number(px) + "," +
                       QString::number(py) + "," +
                       QString::number(pz) + "," +
                       QString::number(Rx,'f',4) + "," +
                       QString::number(Ry,'f',4) + "," +
                       QString::number(Rz,'f',4);
    }

    return pose;
}

QByteArray Robot::botToSeam(const QString &pose)
{
    QStringList elements = pose.split(',');

    if (elements.size() < 10) {
        qDebug() << "位姿数据格式错误";
        return QByteArray();
    }

    // 提取 x, y, z
    float x = elements[0].toFloat();
    float y = elements[1].toFloat();
    float z = elements[2].toFloat();

    // 提取 Rx, Ry, Rz 并转换为角度制
    float Rx = elements[7].toFloat() * 180.0 / M_PI;
    float Ry = elements[8].toFloat() * 180.0 / M_PI;
    float Rz = elements[9].toFloat() * 180.0 / M_PI;

    // 拼接结果
    QString result = QString("(4,%1,%2,%3,%4,%5,%6,0,0,0)")
                         .arg(x).arg(y).arg(z)
                         .arg(Rx).arg(Ry).arg(Rz);

    return result.toUtf8();
}



/*接收到主线程发来的激光求解位姿，发给机械臂执行运动*/
void Robot::sendBotDataToArm(const rm_pose_t &c)
{
    // 子线程收到主线程的 botData，转发给机械臂
    if (connectFlag) {
        // rfp.flag = 1;  // 标志位, 1: 指令目标是位姿(pose)
        // rfp.sensor = 0;  // 传感器类型, 1: 使用末端六维力传感器
        // rfp.mode = 1;  // 控制坐标系, 1: 沿工具坐标系进行力控
        // rfp.follow = false;  // 这里使用低跟随跟随性差但是运动不会一抖一抖的
        // rfp.control_mode[0] = 4;  // 力控模式, 4: 力控模式
        // rfp.control_mode[1] = 4;
        // rfp.control_mode[2] = 4;
        // rfp.control_mode[3] = 4;
        // rfp.control_mode[4] = 4;
        // rfp.control_mode[5] = 4;
        // rfp.desired_force[0] = 0;  // 期望力, 这里不设置期望力
        // rfp.desired_force[1] = 0;
        // rfp.desired_force[2] = 0;
        // rfp.desired_force[3] = 0;
        // rfp.desired_force[4] = 0;
        // rfp.desired_force[5] = 0;
        // rfp.limit_vel[0] = 0.2;  // 力控轴的最大线速度和最大角速度限制，只对开启力控方向生效。
        // rfp.limit_vel[1] = 0.2;
        // rfp.limit_vel[2] = 0.2;
        // rfp.limit_vel[3] = 1.0;
        // rfp.limit_vel[4] = 1.0;
        // rfp.limit_vel[5] = 1.0;
        // rfp.trajectory_mode = 0;  // 轨迹模式 (仅在高跟随模式下生效): 0 -> 完全透传模式，不对预计算路径做额外处理，最适合本场景
        // rfp.radio = 50;
        // rfp.pose = c;
        // int ret = rm_force_position_move(handle, rfp);
        int ret = rm_moves(handle, c, v, r, trajectory_connect, block);
        if(ret == 0 || ret == -2){   //将目标位姿写入机械臂执行运动
            last_return=c;
            LOGDEBUG<<"moves success";
            //ifReady = false;
            // while(!poseCheck()){
            // }

        }else{
            LOGDEBUG<<QString("错误码%1").arg(ret);
            LOGDEBUG<<"机械臂运动执行出错：moves"<<QString("%1,%2,%3,%4,%5,%6").arg(c.position.x).arg(c.position.y).arg(c.position.z).arg(c.euler.rx).arg(c.euler.ry).arg(c.euler.rz);
            return;
        }
    } else {
        LOGDEBUG << "机械臂未连接，无法发送数据";
        return;
    }
}

void Robot::sendTimeron()
{
    sendTimer->start(gap);
}

void Robot::sendTimeroff()
{
    sendTimer->stop();
}

bool Robot::poseCheck(){
    rm_current_arm_state_t current_state ;
    int ret = rm_get_current_arm_state(handle, &current_state);
    bool getIf = (ret == 0);
    bool xIf = fabs(last_return.position.x - current_state.pose.position.x) <= 0.003;
    bool yIf = fabs(last_return.position.y - current_state.pose.position.y) <= 0.003;
    bool zIf = fabs(last_return.position.z - current_state.pose.position.z) <= 0.003;


    if(getIf&&xIf&&yIf&&zIf){
        emit poseChecked();
    }
    return getIf&&xIf&&yIf&&zIf;
}

// ==================== 心跳检测相关函数 ====================
// 开始心跳
void Robot::startHeartbeat()
{
    if (!isHeartbeatActive) {
        isHeartbeatActive = true;
        reconnectAttempts = 0;
        heartbeatTimer->start(heartbeatInterval);
        LOGDEBUG << "机械臂心跳检测已启动";
    }
}

// 停止心跳
void Robot::stopHeartbeat()
{
    if (isHeartbeatActive) {
        isHeartbeatActive = false;
        heartbeatTimer->stop();
        reconnectTimer->stop();
        LOGDEBUG << "机械臂心跳检测已停止";
    }
}

// 发送心跳
void Robot::sendHeartbeat()
{
    if (connectFlag) {
        // 使用rm_get_current_arm_state作为心跳检测
        rm_current_arm_state_t current_state;
        int ret = rm_get_current_arm_state(handle, &current_state);
        if (ret == 0) {
            lastHeartbeatTime = QTime::currentTime().toString("hh:mm:ss");
            emit heartbeatStatusChanged(true);
            emit connectionQualityChanged(100); // 连接质量100%
            reconnectAttempts = 0; // 重置重连尝试次数
        } else {
            LOGDEBUG << "心跳检测失败，错误码：" << ret;
            emit heartbeatStatusChanged(false);
            emit connectionQualityChanged(0); // 连接质量0%
            checkHeartbeat();
        }
    } else {
        emit heartbeatStatusChanged(false);
        checkHeartbeat();
    }
}

// 检查心跳
void Robot::checkHeartbeat()
{
    if (connectFlag && !isHeartbeatActive) {
        startHeartbeat();
    } else if (!connectFlag && reconnectAttempts < maxReconnectAttempts) {
        // 指数退避重连
        int currentInterval = reconnectInterval * (1 << reconnectAttempts);
        if (currentInterval > 30000) { // 最大重连间隔30秒
            currentInterval = 30000;
        }
        reconnectTimer->start(currentInterval);
        emit reconnectAttempt(reconnectAttempts + 1, maxReconnectAttempts);
    } else if (reconnectAttempts >= maxReconnectAttempts) {
        emit reconnectFailed();
        reconnectTimer->stop();
    }
}

// 尝试重连
void Robot::attemptReconnect()
{
    reconnectAttempts++;
    LOGDEBUG << "尝试重连机械臂，第" << reconnectAttempts << "次";
    
    // 断开旧连接
    if (handle) {
        rm_delete_robot_arm(handle);
        handle = NULL;
    }
    
    // 重新连接
    connectToRobot(armIP, armPORT);
    
    if (connectFlag) {
        emit reconnectSuccess();
        reconnectTimer->stop();
        reconnectAttempts = 0;
    } else if (reconnectAttempts >= maxReconnectAttempts) {
        emit reconnectFailed();
        reconnectTimer->stop();
    }
}

// 检查连接状态
bool Robot::isConnected()
{
    if (!connectFlag) {
        return false;
    }
    
    // 检查心跳是否超时
    if (!lastHeartbeatTime.isEmpty()) {
        QTime lastTime = QTime::fromString(lastHeartbeatTime, "hh:mm:ss");
        QTime currentTime = QTime::currentTime();
        int elapsed = lastTime.secsTo(currentTime);
        if (elapsed < 0) {
            elapsed += 86400; // 处理跨天情况
        }
        if (elapsed * 1000 > heartbeatTimeoutMs) {
            emit heartbeatTimeout();
            return false;
        }
    }
    
    return true;
}
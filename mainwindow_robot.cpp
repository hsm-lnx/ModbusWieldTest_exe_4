#include "mainwindow.h"
#include "ui_mainwindow.h"


/***
 * 一、设置机械臂与激光模块
**/
void MainWindow::initArmLasModule()
{
    Lasersocket = new QTcpSocket(this);

    robot = new Robot;

    sub4 = new QThread(this);

    robot->moveToThread(sub4);
    sub4->start();

    // QString sourceFilePath = __FILE__;
    // QFileInfo fileInfo(sourceFilePath);
    // QString sourceFileDir = fileInfo.absolutePath();
    LOGDEBUG << sourceFileDir;

    rootPath = sourceFileDir+"\\GetWavePoint";
    rootPath.replace("/","\\");

    rootPath1 = sourceFileDir+"\\GetWavePoint_exe";
    rootPath1.replace("/","\\");

    rootPath2 = sourceFileDir+"\\generated_weld_path";
    rootPath2.replace("/","\\");

    savePath = rootPath+"\\history.json";

    ui->sb_routeNum->setValue(0);

    //设置机械臂与激光通讯信号槽
    connect(this, &MainWindow::connectRobot, robot, &Robot::connectToRobot);//通信连接机械臂
    connect(robot, &Robot::connectsuccess, [this](){
        ui->te_show->appendPlainText(QTime::currentTime()
                                         .toString("hh:mm:ss ")+"机械臂与激光连接成功");
        ui->lb_armstate->setText("连接成功");
    });
    connect(robot, &Robot::seamDataReady, this, &MainWindow::on_seamDataReceived); // 机械臂当前位姿发给激光求解
    // connect(Lasersocket, &QTcpSocket::readyRead, this, &MainWindow::clientInfoSlot); //读取激光解算出的数据
    connect(this, &MainWindow::sendBotDataToClient, robot, &Robot::sendBotDataToArm); // 激光解算数据发给机械臂执行
    connect(this, &MainWindow::disconnectRobot, robot, &Robot::clientDisconnected);
    connect(this, &MainWindow::sendTimeron, robot, &Robot::sendTimeron);
    connect(this, &MainWindow::sendTimeroff, robot, &Robot::sendTimeroff);
    connect(this, &MainWindow::setVolumn, robot, &Robot::setVolumn);
    connect(this, &MainWindow::setMergeRa, robot, &Robot::setMergeRa);
    connect(this, &MainWindow::setLoop, robot, &Robot::setLoop);

    connect(ui->cb_bottom, &QCheckBox::stateChanged, this, &MainWindow::onCheckBoxStateChanged);
    connect(ui->cb_sbottom, &QCheckBox::stateChanged, this, &MainWindow::onCheckBoxStateChanged);
    connect(ui->cb_premid, &QCheckBox::stateChanged, this, &MainWindow::onCheckBoxStateChanged);
    connect(ui->cb_mid, &QCheckBox::stateChanged, this, &MainWindow::onCheckBoxStateChanged);
    connect(ui->cb_cover, &QCheckBox::stateChanged, this, &MainWindow::onCheckBoxStateChanged);

    connect(ui->cb_lftline, &QCheckBox::stateChanged, this, &MainWindow::onCheckBoxStateChanged7);
    connect(ui->cb_rgtline, &QCheckBox::stateChanged, this, &MainWindow::onCheckBoxStateChanged7);
    connect(ui->cb_midline, &QCheckBox::stateChanged, this, &MainWindow::onCheckBoxStateChanged7);

    connect(ui->cb_plus90, &QCheckBox::stateChanged, this, &MainWindow::onCheckBoxStateChanged9);
    connect(ui->cb_mi90, &QCheckBox::stateChanged, this, &MainWindow::onCheckBoxStateChanged9);
    connect(ui->cb_stward, &QCheckBox::stateChanged, this, &MainWindow::onCheckBoxStateChanged9);
    connect(ui->cb_forward, &QCheckBox::stateChanged, this, &MainWindow::onCheckBoxStateChanged9);
    connect(ui->cb_bkward, &QCheckBox::stateChanged, this, &MainWindow::onCheckBoxStateChanged9);
    connect(ui->cb_frombgin, &QCheckBox::stateChanged, this, &MainWindow::onCheckBoxStateChanged9);
    connect(ui->cb_fromlast, &QCheckBox::stateChanged, this, &MainWindow::onCheckBoxStateChanged9);

    connect(ui->cb_DN200, &QCheckBox::stateChanged, this, &MainWindow::onCheckBoxStateChanged10);
    connect(ui->cb_DN300, &QCheckBox::stateChanged, this, &MainWindow::onCheckBoxStateChanged10);
    connect(ui->cb_DN400, &QCheckBox::stateChanged, this, &MainWindow::onCheckBoxStateChanged10);

    //connect(this, &MainWindow::jsonFileExecuted, this, &MainWindow::onJsonFileExecuted, Qt::QueuedConnection);

    ui->rb_lt->setAutoExclusive(true);
    ui->rb_rt->setAutoExclusive(true);
    ui->rb_lb->setAutoExclusive(true);
    ui->rb_rb->setAutoExclusive(true);
    ui->rb_lt->setChecked(false);
    ui->rb_rt->setChecked(false);
    ui->rb_lb->setChecked(false);
    ui->rb_rb->setChecked(false);

    //获取激光摄像
    qRegisterMetaType<cv::Mat>("cv::Mat");
    Imgtimer = new QTimer(this); //存直缝图计时器
    // Imgtimer2 = new QTimer(this); //存环缝图计时器
    connect(Imgtimer, &QTimer::timeout, this, &MainWindow::straightImage);// 连接定时器的 timeout 信号到保存图像的槽函数
    //connect(Imgtimer2, &QTimer::timeout, this, &MainWindow::roundImage);

    //设置机械臂速度
    robot->setVolumn(5);
    ui->sld_robotV->setValue(5);

    robot->setMergeRa(ui->sb_mr->value());
    robot->setLoop(ui->sb_loop->value());
    connect(ui->sld_robotV, &QSlider::valueChanged, this, [this](int value) {
        ui->lb_robotV->setText(QString("机器人速度: %1").arg(value));
        emit setVolumn(value);
        show_Armv();
    });
    connect(ui->sb_mr, &QSpinBox::valueChanged, this, [this](int value) {
        emit setMergeRa(value);
    });
    connect(ui->sb_loop, &QSpinBox::valueChanged, this,[this](int value) {
        emit setLoop(value);
    });

    // 添加spinBox数据同步连接
    // 区域1A -> 区域9A
    connect(ui->sb_zone1A, QOverload<int>::of(&QSpinBox::valueChanged), this, [this](int value) {
        ui->sb_zone9A->setValue(value);
    });
    // 区域2A -> 区域10A
    connect(ui->sb_zone2A, QOverload<int>::of(&QSpinBox::valueChanged), this, [this](int value) {
        ui->sb_zone10A->setValue(value);
    });
    // 区域3A -> 区域11A
    connect(ui->sb_zone3A, QOverload<int>::of(&QSpinBox::valueChanged), this, [this](int value) {
        ui->sb_zone11A->setValue(value);
    });
    // 区域4A -> 区域12A
    connect(ui->sb_zone4A, QOverload<int>::of(&QSpinBox::valueChanged), this, [this](int value) {
        ui->sb_zone12A->setValue(value);
    });
    // 区域5A -> 区域13A
    connect(ui->sb_zone5A, QOverload<int>::of(&QSpinBox::valueChanged), this, [this](int value) {
        ui->sb_zone13A->setValue(value);
    });
    // 区域6A -> 区域14A
    connect(ui->sb_zone6A, QOverload<int>::of(&QSpinBox::valueChanged), this, [this](int value) {
        ui->sb_zone14A->setValue(value);
    });
    // 区域7A -> 区域15A
    connect(ui->sb_zone7A, QOverload<int>::of(&QSpinBox::valueChanged), this, [this](int value) {
        ui->sb_zone15A->setValue(value);
    });
    // 区域8A -> 区域16A
    connect(ui->sb_zone8A, QOverload<int>::of(&QSpinBox::valueChanged), this, [this](int value) {
        ui->sb_zone16A->setValue(value);
    });

    connect(ui->current_8, QOverload<int>::of(&QSpinBox::valueChanged), this, [this](int value) {
        ui->current_7->setValue(value);
        ui->current_6->setValue(value);
        ui->current_5->setValue(value);
        ui->current_4->setValue(value);
        ui->current_3->setValue(value);
        ui->current_2->setValue(value);
        ui->current_1->setValue(value);
    });

    // 初始化速度监测相关变量
    UDPCheck = new QTimer(this);
    m_isMotionComplete = false;
    m_zeroSpeedCount = 0;
    JointSpeed.resize(arm_dof, 0.0f);
    currentJointPositions.resize(arm_dof, 0.0f);
    previousJointPositions.resize(arm_dof, 0.0f);

    // 连接信号和槽
    connect(UDPCheck, &QTimer::timeout, this, &MainWindow::checkRobotSpeed);
    rm_realtime_arm_state_call_back(callback_rm_realtime_arm_joint_state);


    // 根据读取的X_angle值初始化机械臂工作坐标系
    if ((robot && robot->handle) > 0) {  // 确保robot对象有效且已连接
        const char *work_name = "World2";
        rm_pose_t pose;

        // 将角度转换为弧度
        float angleRad = X_angle * M_PI / 180.0f;

        // 计算工作坐标系原点位置
        pose.position.x = 0.0f;
        pose.position.y = 0.385f * sin(angleRad);  // Y坐标 = L * sin(α)
        pose.position.z = -0.385f * cos(angleRad); // Z坐标 = -L * cos(α)

        // 设置工作坐标系的旋转角度
        pose.euler.rx = 0.0f;
        pose.euler.ry = 0.0f;
        pose.euler.rz = 0.0f;

        // 设置并切换到工作坐标系
        rm_set_manual_work_frame(robot->handle, work_name, pose);
        rm_change_work_frame(robot->handle, work_name);

        rm_change_tool_frame(robot->handle, "TEST2");
        // 同时设置安装姿态
        rm_set_install_pose(robot->handle, X_angle, 0, 0);
    }

    connect(this, &MainWindow::accumulated_Angle, robot, &Robot::set_arm_install_frame);

    // 连接心跳相关信号
    connect(robot, &Robot::heartbeatStatusChanged, this, &MainWindow::slot_armHeartbeatStatusChanged);
    connect(robot, &Robot::connectionQualityChanged, this, &MainWindow::slot_armConnectionQualityChanged);
    connect(robot, &Robot::heartbeatTimeout, this, &MainWindow::slot_armHeartbeatTimeout);
    connect(robot, &Robot::reconnectAttempt, this, &MainWindow::slot_armReconnectAttempt);
    connect(robot, &Robot::reconnectSuccess, this, &MainWindow::slot_armReconnectSuccess);
    connect(robot, &Robot::reconnectFailed, this, &MainWindow::slot_armReconnectFailed);

}

//1.1机械臂启停与速度控制
void MainWindow::on_pb_armstop_clicked()
{
    if (rm_set_arm_stop(robot->handle) == 0) {
        LOGDEBUG<<"Arm set to stop successfully.";
    } else {
        LOGDEBUG<<"Failed to set arm to stop.";
    }
}

void MainWindow::on_pb_armpause_clicked()
{
    if (rm_set_arm_pause(robot->handle) == 0) {
        LOGDEBUG<<"Arm set to pause successfully.";
    } else {
        LOGDEBUG<<"Failed to set arm to pause.";
    }
}

void MainWindow::on_pb_armcontinue_clicked()
{
    if (rm_set_arm_continue(robot->handle) == 0) {
        LOGDEBUG<<"Arm set to continue successfully.";
    } else {
        LOGDEBUG<<"Failed to set arm to continue.";
    }
}

void MainWindow::show_Armv(){
    rm_get_arm_max_angular_speed(robot->handle,&maxw);
    rm_get_arm_max_line_speed(robot->handle,&maxv);
    ui->le_maxw->setText(QString::number(maxw));
    ui->le_maxv->setText(QString::number(maxv));
}

void MainWindow::on_stopSendButton_clicked()
{
    // 停止发送按钮
    if (robot->sendTimer->isActive()) {
        robot->sendTimer->stop();
        ui->lasertrans->appendPlainText("停止发送数据");
    } else {
        ui->lasertrans->appendPlainText("没有正在发送的数据");
    }
}

//1.2位姿写入路径json
//这个函数暂时不用了
void MainWindow::writeToFile(rm_pose_t content)
{
    QString filePath = rootPath + "\\" +ui->le_savename->text()+ ".JSON";
    QFile file(filePath);

    if (!file.exists()) {
        // 如果文件不存在，创建并写入初始的 JSON 结构
        if (file.open(QIODevice::WriteOnly | QIODevice::Text)) {
            QTextStream out(&file);
            out << "{\n  \"pose\": []\n}";
            file.close();
        } else {
            LOGDEBUG << "无法创建文件：" << filePath;
            return;
        }
    }

    // 读取文件内容
    if (!file.open(QIODevice::ReadOnly | QIODevice::Text)) {
        LOGDEBUG << "无法打开文件：" << filePath;
        return;
    }

    QString fileContent = file.readAll();
    file.close();
    file.resize(0);

    // 找到最后一个 ']' 的位置
    int lastBracketIndex = fileContent.lastIndexOf(']');

    if (lastBracketIndex == -1) {
        LOGDEBUG << "文件格式错误，未找到 ']'";
        return;
    }

    // 检查前一个字符是否为 '['
    if (fileContent[lastBracketIndex - 1] != '[') {
        fileContent.insert(lastBracketIndex, ",");
    }else{
        fileContent.insert(lastBracketIndex, "\n");
    }
    fileContent.insert(lastBracketIndex+1, "\n    ["
                                             + QString::number(content.position.x) + ","
                                             + QString::number(content.position.y) + ","
                                             + QString::number(content.position.z) + ","
                                             + QString::number(content.euler.rx) + ","
                                             + QString::number(content.euler.ry) + ","
                                             + QString::number(content.euler.rz) + "]");


    // 写入更新后的内容
    if (file.open(QIODevice::WriteOnly | QIODevice::Text)) {
        QTextStream out(&file);
        out << fileContent;
        file.close();
    } else {
        LOGDEBUG << "无法打开文件进行写入：" << filePath;
    }
}
// 获取机械臂当前位姿并存储在current.json
void MainWindow::saveCurrentPoseToOrigin()
{
    // 检查机械臂是否连接
    if (!robot || !robot->connectFlag) {
        QMessageBox::warning(this, "警告", "机械臂未连接，无法获取当前位姿！");
        return;
    }

    // 获取机械臂当前位姿
    rm_current_arm_state_t current_state;
    int ret = rm_get_current_arm_state(robot->handle, &current_state);

    if (ret != 0) {
        QMessageBox::warning(this, "错误", "获取机械臂当前位姿失败！");
        return;
    }

    // 构建current.JSON文件路径
    QString filePath = rootPath + "\\current.json";
    QFile file(filePath);

    // 读取现有文件内容
    QJsonDocument doc;
    QJsonObject jsonObject;
    QJsonArray poseArray;

    if (file.exists()) {
        if (!file.open(QIODevice::ReadOnly | QIODevice::Text)) {
            QMessageBox::warning(this, "错误", "无法打开origin.JSON文件！");
            return;
        }

        QByteArray fileContent = file.readAll();
        file.close();

        doc = QJsonDocument::fromJson(fileContent);
        if (!doc.isNull()) {
            jsonObject = doc.object();
            poseArray = jsonObject.value("pose").toArray();
        }
    }

    // 创建新的位姿数据（第一行）
    QJsonArray newPose;
    newPose.append(current_state.pose.position.x);
    newPose.append(current_state.pose.position.y);
    newPose.append(current_state.pose.position.z);
    newPose.append(current_state.pose.euler.rx);
    newPose.append(current_state.pose.euler.ry);
    newPose.append(current_state.pose.euler.rz);

    // 将新位姿插入到数组末尾
    poseArray.append(newPose);

    // 更新JSON对象
    jsonObject["pose"] = poseArray;
    doc.setObject(jsonObject);

    // 写入文件
    if (file.open(QIODevice::WriteOnly | QIODevice::Text)) {
        QTextStream out(&file);
        out << doc.toJson(QJsonDocument::Indented);
        file.close();

        QMessageBox::information(this, "成功", "机械臂当前位姿已保存到current.JSON文件的第一行！");
        LOGDEBUG << "机械臂当前位姿已保存到current.JSON文件的第一行";
    } else {
        QMessageBox::warning(this, "错误", "无法写入current.JSON文件！");
    }
}

//1.3激光实时透传与上位解算
rm_pose_t MainWindow::seamToBot(const QStringList &elements)
{
    if (elements.size() < 11) {
        LOGDEBUG << "激光 数据格式错误";
        return rm_pose_t();
    }

    rm_pose_t c;
    c.position.x = elements[2].toFloat()/1000;
    c.position.y = elements[3].toFloat()/1000;
    c.position.z = elements[4].toFloat()/1000;
    c.euler.rx = elements[5].toFloat()*M_PI/180.0;
    c.euler.ry = elements[6].toFloat()*M_PI/180.0;
    c.euler.rz = elements[7].toFloat()*M_PI/180.0;

    QQuaternion quaternion = QQuaternion::fromEulerAngles(c.euler.rx, c.euler.ry, c.euler.rz);

    c.quaternion.w = quaternion.scalar();
    c.quaternion.x = quaternion.x();
    c.quaternion.y = quaternion.y();
    c.quaternion.z = quaternion.z();


    return c;
}

void MainWindow::on_seamDataReceived(const QByteArray &seamData)
{
    // 主线程收到机械臂的 seamData，转发给激光计算
    Lasersocket->write(seamData);
    ui->lasertrans->appendPlainText("发送"+ seamData +"到激光");
    // if (taskId==100){
    //     on_stopSendButton_clicked();
    // }
}

//1.4机械臂、激光按钮槽函数
void MainWindow::on_pb_co_armlaser_clicked()
{
    taskId=0;
    QString laserIP = ui->le_laserIP->text();
    quint16 laserPORT = ui->sb_laserport->value();
    Lasersocket->connectToHost(laserIP, laserPORT);

    QString armIP = ui->le_armIP->text();
    quint16 armPORT = ui->sb_armport->value();
    emit connectRobot(armIP, armPORT);

    connect(Lasersocket, &QTcpSocket::connected, [this](){
        ui->lasertrans->appendPlainText("激光连接成功");
        connectFlag3 = true;
        ui->lb_laserstate->setText("连接成功");
    });
    connect(Lasersocket, &QTcpSocket::disconnected, [this](){
        ui->lasertrans->appendPlainText("激光网络异常，连接断开");
        connectFlag3 = false;
        ui->lb_laserstate->setText("连接断开");
    });

}

void MainWindow::on_pb_dis_armlaser_clicked()
{
    if(connectFlag3){
        Lasersocket->disconnectFromHost();
        Lasersocket->close();
        ui->lasertrans->appendPlainText("激光已断开连接");
    }else{
        ui->lasertrans->appendPlainText("未连接到激光");
    }

    ui->lb_armstate->setText("连接断开");
    if(robot->connectFlag){
        emit disconnectRobot();
        robot->stopHeartbeat(); // 停止心跳
        ui->robotsend->appendPlainText("机械臂断开连接");
    }

    // sub4->quit();
    // robot->deleteLater();
    // sub4->wait();
    // delete sub4;

}

void MainWindow::on_pb_laseronoff_clicked()
{
    if(LaserFlag == false){
        ui->pb_laseronoff->setText("关闭线激光");
        QByteArray ba = "(1,1)";
        Lasersocket->write(ba);
        LaserFlag = true;
        ui->lasertrans->appendPlainText("关闭激光");
        // 添加调试信息
        if (Lasersocket->waitForBytesWritten(100)) { // 等待
            LOGDEBUG << "数据发送成功，内容:" << ba;
        } else {
            LOGDEBUG << "数据发送失败";
        }
    }else{
        ui->pb_laseronoff->setText("打开线激光");
        QByteArray bb = "(1,0)";
        Lasersocket->write(bb);
        LaserFlag = false;
        ui->lasertrans->appendPlainText("打开激光");
        if (Lasersocket->waitForBytesWritten(100)) { // 等待
            LOGDEBUG << "数据发送成功，内容:" << bb;
        } else {
            LOGDEBUG << "数据发送失败";
        }
    }
}

void MainWindow::on_pb_laser_clicked()
{
    if(LaserFlag == false){
        ui->pb_laser->setText("关闭激光");
        QByteArray ba = "(1,1)";
        Lasersocket->write(ba);
        LaserFlag = true;
        ui->lasertrans->appendPlainText("关闭激光");
        // 添加调试信息
        if (Lasersocket->waitForBytesWritten(100)) { // 等待
            LOGDEBUG << "数据发送成功，内容:" << ba;
        } else {
            LOGDEBUG << "数据发送失败";
        }
    }else{
        ui->pb_laser->setText("打开激光");
        QByteArray bb = "(1,0)";
        Lasersocket->write(bb);
        LaserFlag = false;
        ui->lasertrans->appendPlainText("打开激光");
        if (Lasersocket->waitForBytesWritten(100)) { // 等待
            LOGDEBUG << "数据发送成功，内容:" << bb;
        } else {
            LOGDEBUG << "数据发送失败";
        }
    }
}

void MainWindow::on_pb_clrRobotsend_clicked()
{
    ui->robotsend->clear();
}

void MainWindow::on_pb_clearlstrans_clicked()
{
    ui->lasertrans->clear();
}
//切换激光工作号(一键调整曝光使用)
void MainWindow::on_sb_job_valueChanged(int arg1)
{
    taskId = arg1;
    QByteArray ca = QString("(2,%1)").arg(taskId).toUtf8();
    Lasersocket->write(ca);
    LOGDEBUG << "数据发送成功，内容:" << ca;
}




/***
 * 二、机械臂关节空间监控与控制
**/
void MainWindow::callback_rm_realtime_arm_joint_state(rm_realtime_arm_joint_state_t state)
{
    if (state.errCode == -3) {
        LOGDEBUG << "Data parsing error: Data incomplete or format incorrect";
        return;
    }

    // 通过静态实例指针访问非静态成员变量
    if (instance) {
        for (int i = 0; i < instance->arm_dof; ++i) {
            instance->currentJointPositions[i] = state.joint_status.joint_position[i];
            LOGDEBUG << "Joint " << i << " position:" << state.joint_status.joint_position[i];
        }
    }else{
        LOGDEBUG << "instance nullptr!";
    }
}

void MainWindow::checkRobotSpeed()
{
    // 确保存储关节位置的向量已初始化
    if (previousJointPositions.empty()) {
        previousJointPositions.resize(currentJointPositions.size(), 0.0f);
        // 首次运行时，将当前位置设为上次位置
        for (size_t i = 0; i < currentJointPositions.size(); ++i) {
            previousJointPositions[i] = currentJointPositions[i];
        }
        m_zeroSpeedCount = 0;
        return;
    }

    // 计算变化超过阈值的轴数量
    int changedAxesCount = 0;
    const float POSITION_THRESHOLD = 0.001f; // 0.005度阈值

    for (size_t i = 0; i < currentJointPositions.size() && i < previousJointPositions.size(); ++i) {
        float positionDiff = fabs(currentJointPositions[i] - previousJointPositions[i]);
        if (positionDiff > POSITION_THRESHOLD) {
            changedAxesCount++;
        }
    }
    LOGDEBUG << "Changed axes count:" << changedAxesCount;

    // 如果超过5个轴的位置变化小于阈值，认为位置稳定
    if (changedAxesCount <= 6) {
        m_zeroSpeedCount++;
        LOGDEBUG << "Position stable count:" << m_zeroSpeedCount;

        // 连续3次检查都稳定，触发停弧
        if (m_zeroSpeedCount >= 5) {
            LOGDEBUG << "Robot position stable for 5 checks, stopping arc";

            // 执行停弧操作
            trans.clear();
            trans = {0,0,0,0,3};
            emit signal_trans(trans);

            // 停止定时器
            if (Timer2) {
                Timer2->stop();
            }
            if (UDPCheck && UDPCheck->isActive()) {
                UDPCheck->stop();
                LOGDEBUG << "UDPCheck stopped";
            }

            // 重置计数器
            m_zeroSpeedCount = 0;
        }
    } else {
        // 如果位置不稳定，重置计数器
        m_zeroSpeedCount = 0;

        // 更新上次位置
        for (size_t i = 0; i < currentJointPositions.size(); ++i) {
            previousJointPositions[i] = currentJointPositions[i];
        }
    }
}



/***
 * 三、手眼标定
**/
void MainWindow::on_pb_EHInput_clicked()
{
    double rx = ui->le_EHRX->text().toDouble();
    double ry = ui->le_EHRY->text().toDouble();
    double rz = ui->le_EHRZ->text().toDouble();
    float x = ui->le_EHX->text().toFloat();
    float y = ui->le_EHY->text().toFloat();
    float z = ui->le_EHZ->text().toFloat();
    ptworld->EyeHandCom(rx,ry,rz,x,y,z);
    QMessageBox::warning(this, "标定成功",QString("RX:%1,RY:%2,RZ:%3,X:%4,Y:%5,Z:%6").arg(rx).arg(ry).arg(rz).arg(x).arg(y).arg(z));

    QSettings settings("ModbusWieldTest", "AppSettings");
    settings.setValue("EHRX", rx);
    settings.setValue("EHRY", ry);
    settings.setValue("EHRZ", rz);
    settings.setValue("EHX", x);
    settings.setValue("EHY", y);
    settings.setValue("EHZ", z);
    settings.sync(); // 确保设置立即写入磁盘
}

void MainWindow::on_pb_EHRead_clicked()
{
    QSettings settings("ModbusWieldTest", "AppSettings");
    ui->le_EHRX->setText(settings.value("EHRX").toString());
    ui->le_EHRY->setText(settings.value("EHRY").toString());
    ui->le_EHRZ->setText(settings.value("EHRZ").toString());
    ui->le_EHX->setText(settings.value("EHX").toString());
    ui->le_EHY->setText(settings.value("EHY").toString());
    ui->le_EHZ->setText(settings.value("EHZ").toString());
    on_pb_EHInput_clicked();
}



/***
 * 四、机械臂位姿上传给主线程供激光求解阻塞ifReady控制函数（当前无用，但是好多地方残留）
**/
//阻塞开关
void MainWindow::on_pb_clearFlag_clicked()
{
    robot->ifReady=!robot->ifReady;
    if(robot->ifReady){
        ui->pb_clearFlag->setText("阻塞关");
    }else{
        ui->pb_clearFlag->setText("阻塞开");
    }
    LOGDEBUG <<"ifReady:"<<robot->ifReady;
}
//未使用
void MainWindow::ifRecord_Reverse()
{
    if(!ifRecord){
        robot->ifReady = false;
        ui->robotsend->appendPlainText("已停止记录");

    }else{
        robot->ifReady = true;
        ui->robotsend->appendPlainText("已开始记录");
    }
}




/***
 * 五、环缝？直缝标记ifRun控制函数(已经无用)
**/
void MainWindow::on_pb_runCtrl_clicked()
{
    ifRun = !ifRun;
    ifRun_Reverse();
}
void MainWindow::ifRun_Reverse()
{
    if(ifRun){
        ui->robotsend->appendPlainText("臂走，记录直缝");
    }else{
        ui->robotsend->appendPlainText("盘转臂止，记录环缝");
    }
}





/***
 * 六、JSON自动执行给机械臂发送位姿阻塞开关ifGo控制函数(仍有很大作用)
**/
void MainWindow::on_pb_stoprun_clicked()
{
    ifGo = !ifGo;
}
//已经无用
void MainWindow::onPoseChecked()
{
    if(ifGo){
        sendNextPose();
    }
}





/***
 * 七、机械臂示教
**/
void MainWindow::on_pb_getcurrentpos_clicked()
{
    // 检查机械臂是否连接
    if (!robot || !robot->connectFlag) {
        QMessageBox::warning(this, "警告", "机械臂未连接，无法获取当前位姿！");
        return;
    }
    // 获取机械臂当前位姿
    rm_current_arm_state_t current_state;
    int ret = rm_get_current_arm_state(robot->handle, &current_state);

    if (ret != 0) {
        QMessageBox::warning(this, "错误", "获取机械臂当前位姿失败！");
        return;
    }
    float x = current_state.pose.position.x * 1000;
    float y = current_state.pose.position.y * 1000;
    float z = current_state.pose.position.z * 1000;
    float Rx = current_state.pose.euler.rx;
    float Ry = current_state.pose.euler.ry;
    float Rz = current_state.pose.euler.rz;
    ui->le_x->setText(QString::number(x));
    ui->le_y->setText(QString::number(y));
    ui->le_z->setText(QString::number(z));
    ui->le_Rx->setText(QString::number(Rx));
    ui->le_Ry->setText(QString::number(Ry));
    ui->le_Rz->setText(QString::number(Rz));

    // 读取现有的位姿数据
    QFile file("d:/QTfiles/ModbusWieldTest_exe_4/GetWavePoint_exe/current.json");
    QJsonDocument doc;
    QJsonObject root;
    QJsonArray poseArray;

    // 如果文件存在且可读，则读取现有数据
    if (file.exists() && file.open(QIODevice::ReadOnly | QIODevice::Text)) {
        QJsonParseError error;
        doc = QJsonDocument::fromJson(file.readAll(), &error);
        file.close();

        if (error.error == QJsonParseError::NoError && doc.isObject()) {
            root = doc.object();
            if (root.contains("pose") && root["pose"].isArray()) {
                poseArray = root["pose"].toArray();
            }
        }
    }

    // 创建新的位姿数组
    QJsonArray newPose;
    newPose.append(current_state.pose.position.x);
    newPose.append(current_state.pose.position.y);
    newPose.append(current_state.pose.position.z);
    newPose.append(current_state.pose.euler.rx);
    newPose.append(current_state.pose.euler.ry);
    newPose.append(current_state.pose.euler.rz);

    // 添加新位姿到数组末尾
    poseArray.append(newPose);

    // 更新JSON对象
    root["pose"] = poseArray;
    doc.setObject(root);

    // 写入文件
    if (file.open(QIODevice::WriteOnly | QIODevice::Text)) {
        file.write(doc.toJson(QJsonDocument::Indented));
        file.close();
    } else {
        QMessageBox::warning(this, "错误", "无法写入位姿数据到文件！");
    }
}
// 删除当前全部位姿按钮
void MainWindow::on_pb_delCurrentPose_clicked()
{
    QString filePath2 = rootPath1 + "\\current.json";
    QFile file2(filePath2);
    if (file2.open(QIODevice::WriteOnly | QIODevice::Truncate)) {
        file2.resize(0);
        file2.close();
    }
}
//示教轨迹复现
void MainWindow::on_pb_reCall_clicked()
{
    ui->le_savename->setText("current");
    ifRun = true;
    robot->ifReady = false;

    // 直接从指定路径读取文件
    QString jsonFilePath = "d:/QTfiles/ModbusWieldTest_exe_4/GetWavePoint_exe/current.json";
    QFile file(jsonFilePath);

    if (!file.open(QIODevice::ReadOnly | QIODevice::Text)) {
        LOGDEBUG << "无法打开文件：" << jsonFilePath;
        return;
    }

    QTextStream in(&file);
    QString fileContent = in.readAll();
    file.close();

    // 解析 JSON 文件
    QJsonDocument doc = QJsonDocument::fromJson(fileContent.toUtf8());
    if (doc.isNull()) {
        LOGDEBUG << "JSON 文件解析失败";
        return;
    }

    QJsonObject jsonObject = doc.object();
    QJsonArray poseArray = jsonObject.value("pose").toArray();

    // 检查是否有位姿数据
    if (poseArray.isEmpty()) {
        LOGDEBUG << "JSON 文件中没有位姿数据";
        return;
    }

    // 读取并发送第一个点
    QJsonArray firstPoint = poseArray[0].toArray();
    if (firstPoint.size() != 6) {
        LOGDEBUG << "位姿数据格式错误";
        return;
    }

    rm_pose_t firstPose;
    firstPose.position.x = firstPoint[0].toDouble();
    firstPose.position.y = firstPoint[1].toDouble();
    firstPose.position.z = firstPoint[2].toDouble();
    firstPose.euler.rx = firstPoint[3].toDouble();
    firstPose.euler.ry = firstPoint[4].toDouble();
    firstPose.euler.rz = firstPoint[5].toDouble();

    emit sendBotDataToClient(firstPose);
    LOGDEBUG << "已发送第一个位姿，等待10秒...";

    // 等待10秒
    QEventLoop loop;
    QTimer::singleShot(10000, &loop, SLOT(quit()));
    loop.exec();

    // 如果 ifGo 为 true 且有更多位姿，则按400ms间隔发送后续位姿
    if (ifGo && poseArray.size() > 1) {
        LOGDEBUG << "开始发送后续位姿，间隔400ms...";
        int inputA = ui->le_inputA->text().toInt();
        int corrV = ui->le_corrV->text().toInt();

        if(inputA >= 30){
            ACUnify_exe(inputA, corrV);
        }

        for (int i = 1; i < poseArray.size(); i++) {
            QJsonArray point = poseArray[i].toArray();
            if (point.size() != 6) {
                LOGDEBUG << "位姿数据格式错误，跳过该点";
                continue;
            }

            rm_pose_t pose;
            pose.position.x = point[0].toDouble();
            pose.position.y = point[1].toDouble();
            pose.position.z = point[2].toDouble();
            pose.euler.rx = point[3].toDouble();
            pose.euler.ry = point[4].toDouble();
            pose.euler.rz = point[5].toDouble();

            emit sendBotDataToClient(pose);
            LOGDEBUG << "已发送第" << i+1 << "个位姿";

            // 等待400毫秒
            QEventLoop innerLoop;
            QTimer::singleShot(400, &innerLoop, SLOT(quit()));
            innerLoop.exec();
        }
        if(ui->cb_autoStopWeld->isChecked()){
            UDPCheck->start(1000);
        }

        LOGDEBUG << "所有位姿发送完成";
    }
}
//手动输入位姿驱动机械臂运动
void MainWindow::on_pb_ptworld_clicked()
{
    rm_pose_t c;
    float x = ui->le_x->text().toFloat(); //mm
    float y = ui->le_y->text().toFloat();
    float z = ui->le_z->text().toFloat();
    float Rx = ui->le_Rx->text().toFloat();
    float Ry = ui->le_Ry->text().toFloat();
    float Rz = ui->le_Rz->text().toFloat();

    c.position.x = x/1000;
    c.position.y = y/1000;
    c.position.z = z/1000;
    c.euler.rx = Rx;
    c.euler.ry = Ry;
    c.euler.rz = Rz;

    emit sendBotDataToClient(c);
}
//在激光图像区域点击目标点驱动机械臂运动
void MainWindow::on_pb_seek_clicked()
{
    rm_pose_t c;
    rm_current_arm_state_t current_state;
    rm_get_current_arm_state(robot->handle, &current_state);
    c.euler.rx = current_state.pose.euler.rx;
    c.euler.ry = current_state.pose.euler.ry;
    c.euler.rz = current_state.pose.euler.rz;

    QString seek = ui->le_pt2world->text();
    seek = seek.mid(1, seek.length() - 2);
    QStringList elements = seek.split(",");
    c.position.x = elements[0].toFloat()/1000;
    c.position.y = elements[1].toFloat()/1000;
    c.position.z = elements[2].toFloat()/1000;

    emit sendBotDataToClient(c);

}





/***
 * 八、机械臂心跳保活
**/
// 机械臂心跳状态变化
void MainWindow::slot_armHeartbeatStatusChanged(bool status)
{
    if (status) {
        ui->lb_armstate->setText("连接正常");
        setLED(ui->lb_armstate, 2, 16); // 绿色
    } else {
        ui->lb_armstate->setText("连接异常");
        setLED(ui->lb_armstate, 1, 16); // 红色
    }
}

// 机械臂连接质量变化
void MainWindow::slot_armConnectionQualityChanged(int quality)
{
    ui->lb_armQuality->setText(QString("连接质量: %1%").arg(quality));
    
    // 根据质量调整状态指示灯
    if (quality > 80) {
        setLED(ui->lb_armHeartbeat, 2, 16);  // 绿色 - 良好
    } else if (quality > 50) {
        setLED(ui->lb_armHeartbeat, 3, 16);  // 黄色 - 一般
    } else {
        setLED(ui->lb_armHeartbeat, 1, 16);  // 红色 - 较差
    }
    
    ui->te_show->appendPlainText(
        QTime::currentTime().toString("hh:mm:ss ") +
        QString("机械臂连接质量: %1%").arg(quality)
    );
}

// 机械臂心跳超时
void MainWindow::slot_armHeartbeatTimeout()
{
    ui->te_show->appendPlainText(
        QTime::currentTime().toString("hh:mm:ss ") +
        "警告：机械臂心跳超时，连接可能异常"
    );
}

// 机械臂重连尝试
void MainWindow::slot_armReconnectAttempt(int attempt, int maxAttempts)
{
    ui->te_show->appendPlainText(
        QTime::currentTime().toString("hh:mm:ss ") +
        QString("机械臂正在进行第%1/%2次重连尝试...").arg(attempt).arg(maxAttempts)
    );
}

// 机械臂重连成功
void MainWindow::slot_armReconnectSuccess()
{
    ui->te_show->appendPlainText(
        QTime::currentTime().toString("hh:mm:ss ") + "机械臂重连成功！"
    );
    QMessageBox::information(this, "连接恢复", "与机械臂的连接已成功恢复");
}

// 机械臂重连失败
void MainWindow::slot_armReconnectFailed()
{
    ui->te_show->appendPlainText(
        QTime::currentTime().toString("hh:mm:ss ") + "机械臂重连失败，请检查网络连接"
    );
    QMessageBox::warning(this, "连接失败",
                         "多次尝试重连失败，请检查：\n1. 网络连接是否正常\n2. 机械臂是否开启\n3. IP地址和端口是否正确");
}
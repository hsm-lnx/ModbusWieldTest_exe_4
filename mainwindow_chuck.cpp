#include "mainwindow.h"
#include "ui_mainwindow.h"


/***
 * 一、卡盘一般控制（通信、启停、倒转等）
 ***/
//卡盘倒转
void MainWindow::on_pb_servoReverse_clicked()
{
    servoReverse();
}
void MainWindow::servoReverse()
{
    float bkRate = ui->le_servov->text().toFloat() < 0.001  ? ui->le_bkRate->text().toFloat() : ui->le_servov->text().toFloat();
    bkRate = std::round(bkRate * 10.0f) / 10.0f;
    float Angle = fabs(ui->le_servoang->text().toFloat()) <0.1 ? ui->le_bkAngle->text().toFloat() : ui->le_servoang->text().toFloat();
    //X_angle -= Angle;
    //ui->le_Angle->setText(QString::number(X_angle));
    //ui->le_Angle_2->setText(QString::number(X_angle));
    startServo(bkRate, -Angle);
    //rm_set_install_pose(robot->handle, X_angle, 0, 0);
}

//卡盘数据清空
void MainWindow::on_pb_clearBk_clicked()
{
    stopServo();
    ui->le_servoang->setText(QString::number(0));
    ui->le_servov->setText(QString::number(0));
    ui->le_bkAngle->setText(QString::number(0));
    ui->le_bkRate->setText(QString::number(0));

}

//卡盘规划转动总时长计算
double MainWindow::timeCount(){
    double Angle = fabs(ui->le_servoang->text().toDouble()) <0.1 ? ui->le_bkAngle->text().toDouble() : ui->le_servoang->text().toDouble();
    if (fabs(Angle)<0.1){
        return 0;
    }else{
        double bkRate = ui->le_servov->text().toDouble() < 0.001  ? ui->le_bkRate->text().toDouble() : ui->le_servov->text().toDouble();
        bkRate = std::round(bkRate * 10.0f) / 10.0f;
        return fabs((1000*60*Angle)/(360*bkRate));
    }
}

//卡盘自动启动函数
void MainWindow::servoEngine()
{
    float bkRate = ui->le_servov->text().toFloat() < 0.001  ? ui->le_bkRate->text().toFloat() : ui->le_servov->text().toFloat();
    bkRate = std::round(bkRate * 10.0f) / 10.0f;
    float Angle = fabs(ui->le_servoang->text().toFloat()) <0.1 ? ui->le_bkAngle->text().toFloat() : ui->le_servoang->text().toFloat();
    //X_angle += Angle;
    //ui->le_Angle->setText(QString::number(X_angle));
    //ui->le_Angle_2->setText(QString::number(X_angle));
    startServo(bkRate, Angle);
    //rm_set_install_pose(robot->handle, X_angle, 0, 0);
}

bool MainWindow::on_pb_bkconnect_clicked()
{
    connectFlag2 = true;
    QString ip = ui->le_bkIP->text().remove(' ');
    int port = ui->le_bkPORT->text().toInt();
    LOGDEBUG<<"bk_ip: "<<ip<<"bk_port: "<<port;

    ui->te_show->appendPlainText(QTime::currentTime().toString("hh:mm:ss: ") + "ip:" + ip + " port:" + QString::number(port));

    mymodbus2->connectToModbus(ip, port);
    if(mymodbus2->My_client->state() == QModbusDevice::ConnectedState){
        LOGDEBUG<<"connectFlag_bk:"<<static_cast<int>(connectFlag2);
        return true;
    }
    else{
        connectFlag2 = false;
        return false;
    }
}

void MainWindow::on_pb_bkdisconnect_clicked()
{
    if(mymodbus2->My_client->state() == QModbusDevice::ConnectedState){
        mymodbus2->My_client->disconnectDevice();
        if(mymodbus2->My_client->state() == QModbusDevice::UnconnectedState){
            setLED(ui->lb_bkstate2, 0, 16);
        }
    }
    else{
        QMessageBox::warning(this, "警告", "请检查连接状态!");
        return;
    }
}

void MainWindow::on_pb_bkstart_clicked()
{
    float bkRate = ui->le_bkRate->text().toFloat();
    bkRate = std::round(bkRate * 10.0f) / 10.0f;
    float Angle = ui->le_bkAngle->text().toFloat();
    if(fabs(Angle) > 0.01){
        startServo(bkRate, Angle);
    }else{
        // 首先检查ui->le_targetBkAngle是否有内容
        QString targetText = ui->le_targetBkAngle->text().trimmed();
        if (!targetText.isEmpty()) {
            float targetangle = targetText.toFloat();
            // 获取当前角度并归一化到0-360度范围
            float currentAngle = fmodf(accumulatedAngle+90.0, 360.0f);
            if (currentAngle < 0) {
                currentAngle += 360.0f;
            }

            // 获取目标角度并归一化到0-360度范围
            float normalizedTarget = fmodf(targetangle, 360.0f);
            if (normalizedTarget < 0) {
                normalizedTarget += 360.0f;
            }

            // 计算需要转动的角度，并确保在-180到180度范围内（选择最短路径）
            float angleDifference = normalizedTarget - currentAngle;
            if (angleDifference > 180.0f) {
                angleDifference -= 360.0f; // 选择逆时针方向转动（负角度）
            } else if (angleDifference < -180.0f) {
                angleDifference += 360.0f; // 选择顺时针方向转动（正角度）
            }

            // 执行转动
            startServo(bkRate, angleDifference);
        }
    }

}

bool MainWindow::startServo(float bkRate, float Angle)
{
    int startAdd = 0;
    QVector<quint16> dataList;
    //速度
    const char* bytes = reinterpret_cast<const char*>(&bkRate);
    qint16 lowWord = *reinterpret_cast<const qint16*>(bytes);         // 低16位
    qint16 highWord = *reinterpret_cast<const qint16*>(bytes+2); // 高16位
    dataList.append(lowWord);
    dataList.append(highWord);

    //角度
    const char* angle = reinterpret_cast<const char*>(&Angle);
    quint16 lowWord1 = *reinterpret_cast<const qint16*>(angle);
    quint16 highWord1 = *reinterpret_cast<const qint16*>(angle + 2);
    dataList.append(lowWord1);
    dataList.append(highWord1);

    //后续
    dataList<<0x0000<<0x0000<<0x0001<<0x0000<<0x0000;

    if(!mymodbus2->writeModbusData(16, startAdd, dataList, 9)){
        QMessageBox::warning(this,"警告","线圈数据写入失败!");
        dataList.clear();
        return false; // 写入失败，返回false
    }
    else{
        // 初始化角度更新相关参数
        targetAngle = Angle;
        currentBkRate = bkRate;
        X_angle_initial = X_angle; // 保存初始角度值
        // accumulatedAngle = X_angle_initial;
        testAngle = X_angle_initial;
        lastUpdateTime = QDateTime::currentMSecsSinceEpoch();
        //angleUpdateTimer->setInterval(10);
        angleUpdateTimer->start(200);
        setLED(ui->lb_bkstate2, 2, 16);
    }
    dataList.clear();
    return true; // 写入成功，返回true
}

void MainWindow::on_pb_bkstop_clicked()
{
    stopServo();
}

void MainWindow::stopServo()
{
    int startAdd = 0;
    QVector<quint16> dataList;
    dataList<<0x0000<<0x0000<<0x0000<<0x0000
             <<0x0000<<0x0000<<0x0002<<0x0000<<0x0000;
    if(!mymodbus2->writeModbusData(16, startAdd, dataList, 9)){
        QMessageBox::warning(this,"警告","线圈数据写入失败!");
        dataList.clear();
        return;
    }
    else{
        setLED(ui->lb_bkstate2, 0, 16);
    }
    dataList.clear();

    float roundedAngle = std::round(accumulatedAngle);
    emit accumulated_Angle(roundedAngle);
    // 停止角度更新定时器
    if(angleUpdateTimer){
        angleUpdateTimer->stop();
    }

}






/***
 * 二、卡盘实时角度更新
 ***/
void MainWindow::updateAngle()
{
    // 计算已经过去的时间（毫秒）
    qint64 currentTime = QDateTime::currentMSecsSinceEpoch();
    qint64 elapsedTime = currentTime - lastUpdateTime;
    lastUpdateTime = currentTime;

    // 根据转速计算应该转过的角度
    // 转速单位是 r/min，转换为角度/毫秒
    float anglePerMsec = (currentBkRate * 360.0f) / (60.0f * 1000.0f);

    // 根据目标角度的正负确定旋转方向
    float direction = (targetAngle >= 0) ? 1.0f : -1.0f;

    // 计算实际应该增加的角度（可能是非整数）
    float deltaAngle = direction * anglePerMsec * elapsedTime;
    accumulatedAngle += deltaAngle;

    if(angleAutoUpdate){
        // 精确控制每angleStep°更新一次机械臂安装信息
        const float angleStep = 5.0f; // 角度步长
        const float angleTolerance = 0.1f; // 容差范围，处理浮点数精度问题

        // 计算当前应该触发更新的目标角度
        float nextUpdateAngle = testAngle + (targetAngle >= 0 ? angleStep : -angleStep);

        // 更精确的角度判断逻辑，确保每x°触发一次
        if ((targetAngle >= 0 && accumulatedAngle >= nextUpdateAngle - angleTolerance) ||
            (targetAngle < 0 && accumulatedAngle <= nextUpdateAngle + angleTolerance)) {
            // 修改机械臂安装信息
            float roundedAngle = std::round(accumulatedAngle);
            emit accumulated_Angle(roundedAngle);
            // 精确设置下一个检测点，确保每次正好是5°的整数倍
            testAngle = nextUpdateAngle;
        }
    }

    // 根据目标角度的正负设置不同的停止条件
    bool reachedTarget = false;
    if (targetAngle >= 0) {
        // 正方向旋转时，累积角度达到目标角度
        if (accumulatedAngle >= targetAngle + X_angle_initial) {
            accumulatedAngle = targetAngle + X_angle_initial;
            reachedTarget = true;
        }
    } else {
        // 负方向旋转时，累积角度达到目标角度（更负）
        if (accumulatedAngle <= targetAngle + X_angle_initial) {
            accumulatedAngle = targetAngle + X_angle_initial;
            reachedTarget = true;
        }
    }
    // 更新全局变量X_angle，显示为整数
    // 使用更精确的四舍五入方法，确保负数也能正确舍入
    if(accumulatedAngle >= 0) {
        X_angle = static_cast<int>(accumulatedAngle + 0.5f);
    } else {
        X_angle = static_cast<int>(accumulatedAngle - 0.5f);
    }

    // 确保最终角度精确等于目标角度
    if(reachedTarget) {
        X_angle = static_cast<int>(X_angle_initial + targetAngle);
    }
    // 更新UI显示
    ui->le_Angle->setText(QString::number(X_angle));
    ui->le_Angle_2->setText(QString::number(X_angle));

    // // 更新discWidget显示
    // if (m_discWidget) {
    //     float discWidgetAngle = accumulatedAngle + 90.0f;
    //     m_discWidget->updateRegionByAngle(discWidgetAngle);
    // }

    // 达到目标角度时停止定时器
    if(reachedTarget) {
        angleUpdateTimer->stop();
        emit accumulated_Angle(accumulatedAngle);
    }
}
//手动更新卡盘当前角度(常用于测试机械臂连接状态)
void MainWindow::on_pb_setInsAngle_clicked()
{
    int angle = ui->le_Angle->text().toInt();
    //rm_set_install_pose(robot->handle, angle, 0, 0);
    X_angle = angle;
    accumulatedAngle = angle;
    emit accumulated_Angle(accumulatedAngle);
}






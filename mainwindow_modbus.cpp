#include "mainwindow.h"
#include "ui_mainwindow.h"

/***
 * 一、modbus通信设置模块 *
***/
//Modbus通信初始化
void MainWindow::initModbusModule()
{
    mymodbus = new ModbusTCP;
    sub = new QThread(this);

    mymodbus->moveToThread(sub);
    sub->start();

    // Timer = new QTimer(this);
    // Timer->setObjectName("Timer");
    // Timer->start(100);
    // connect(Timer, &QTimer::timeout, this, &MainWindow::onTimerTimeout);

    // 连接状态信号
    connect(mymodbus, &ModbusTCP::signal_stateChanged,
            this, &MainWindow::slot_stateChanged);

    // 连接质量监控信号
    connect(mymodbus, &ModbusTCP::signal_connectionQualityChanged,
            this, &MainWindow::slot_connectionQualityChanged);

    // 心跳超时信号
    connect(mymodbus, &ModbusTCP::signal_heartbeatTimeout,
            this, &MainWindow::slot_heartbeatTimeout);

    // 重连信号
    connect(mymodbus, &ModbusTCP::signal_reconnectAttempt,
            this, &MainWindow::slot_reconnectAttempt);
    connect(mymodbus, &ModbusTCP::signal_reconnectSuccess,
            this, &MainWindow::slot_reconnectSuccess);
    connect(mymodbus, &ModbusTCP::signal_reconnectFailed,
            this, &MainWindow::slot_reconnectFailed);

    // 数据读取信号
    connect(mymodbus, &ModbusTCP::signal_readCoils,
            this, &MainWindow::slot_readCoils);
    connect(mymodbus, &ModbusTCP::signal_readRegisters,
            this, &MainWindow::slot_readRegisters);

    // 配置保活参数
    mymodbus->setKeepAliveInterval(5000);      // 5秒心跳间隔
    mymodbus->setHeartbeatTimeout(3000);       // 3秒心跳超时
    mymodbus->setMaxReconnectAttempts(5);      // 最大重连5次
    mymodbus->enableKeepAlive(true);           // 启用保活
}
void MainWindow::initModbusModule2()
{
    mymodbus2 = new ModbusTCP;
    sub3 = new QThread(this);

    mymodbus2->moveToThread(sub3);
    sub3->start();

    connect(mymodbus2, SIGNAL(signal_stateChanged(bool)), this, SLOT(slot_bkstateChanged(bool)));
    connect(mymodbus2, SIGNAL(signal_readCoils(QVector<quint16>)), this, SLOT(slot_readCoils(QVector<quint16>)));
    connect(mymodbus2, SIGNAL(signal_readRegisters(QVector<quint16>)), this, SLOT(slot_readRegisters(QVector<quint16>)));
    connect(Timer, &QTimer::timeout, this, &MainWindow::onTimerTimeout2);

    ui->le_Angle->setText(QString::number(X_angle));
    ui->le_Angle_2->setText(QString::number(X_angle));

    // 初始化角度更新定时器
    angleUpdateTimer = new QTimer(this);
    angleUpdateTimer->setObjectName("angleUpdateTimer");
    connect(angleUpdateTimer, &QTimer::timeout, this, &MainWindow::updateAngle);

}
//转译模块(UI按钮->转译模块->设备寄存器)
void MainWindow::initTransModule()
{
    // 先删除旧对象（如果需要）
    if (transModule) {
        delete transModule;
        transModule = nullptr;
    }
    if (sub2 && sub2->isRunning()) {
        sub2->quit();
        sub2->wait();
        delete sub2;
        sub2 = nullptr;
    }
    else if (sub2) {
        // 如果线程存在但未运行，也要删除它
        delete sub2;
        sub2 = nullptr;
    }
    transModule = new TransModule;
    sub2 = new QThread;

    transModule->moveToThread(sub2);
    sub2->start();

    connect(transModule, &TransModule::signal_sendTrans, this, &MainWindow::slot_execTrans);  //复位急停
    connect(transModule, &TransModule::signal_sendExec, this, &MainWindow::slot_writeCoils);  //执行焊接
    connect(this, &MainWindow::signal_trans, transModule, &TransModule::slot_recvTrans);

    connect(ui->cb_V, &QCheckBox::stateChanged, this, &MainWindow::onCheckBoxStateChanged4);
    connect(ui->cb_Ll, &QCheckBox::stateChanged, this, &MainWindow::onCheckBoxStateChanged4);
    connect(ui->cb_Lr, &QCheckBox::stateChanged, this, &MainWindow::onCheckBoxStateChanged4);
}
//转译完成写进设备寄存器
void MainWindow::slot_execTrans(QVector<quint16> dataList)
{
    int startAdd = 0;
    LOGDEBUG<<"dataList size:"<<dataList.size();
    if(!mymodbus->writeModbusData(15, startAdd, dataList, 296))
    {
        QMessageBox::warning(this,"警告","多线圈数据写入失败!");
        setLED(ui->lb_wieldstate, 1, 16);
        return;
    }
    else {
        setLED(ui->lb_wieldstate, 0, 16);
        QCoreApplication::processEvents();
        //QMessageBox::information(this, "成功", "写入线圈成功！");
    }
}
//Modbus寄存器与线圈读写
void MainWindow::slot_readCoils(QVector<quint16> vAllData)
{
    LOGDEBUG<<"readCoils size: "<<vAllData.size();
    ui->te_show->appendPlainText("readCoils size:"+QString::number(vAllData.size()));
    for(int i=0;i<vAllData.size();i++)
    {
        LOGDEBUG<<"i:"<<vAllData[i];

        ui->te_show->appendPlainText(QTime::currentTime().toString("hh:mm:ss: ") + "读取线圈返回数据:" + "0b" + \
                                     QString::number(vAllData[i],2) + "\n");
    }
}
void MainWindow::slot_writeCoils(QVector<quint16> dataList)
{
    if (Timer2) {
        // 断开所有信号槽连接
        disconnect(Timer2, nullptr, this, nullptr);
        // 停止定时器
        Timer2->stop();
        delete Timer2;
        Timer2 = nullptr;
    }

    // 创建新的Timer2
    Timer2 = new QTimer(this);
    Timer2->setObjectName("Timer2");
    connect(Timer2, &QTimer::timeout, this, [this, dataList]() mutable {
        if(!mymodbus->writeModbusData(15, 0, dataList, 296)){
            QMessageBox::warning(this,"警告","多线圈数据写入失败!");
            if(Timer2){Timer2->stop();}
            setLED(ui->lb_wieldstate, 1, 16);
            return;
        }
        else{
            setLED(ui->lb_wieldstate, 2, 16);
        }
    });

    Timer2->start(20); // 启动定时器
}
void MainWindow::on_pb_readCoil_clicked()
{
    int startAdd = ui->le_AddCoil->text().toInt();
    int coilnum = ui->sb_coilnum->value();

    LOGDEBUG<<"startAdd: "<<startAdd<<" coilNum:"<<coilnum;

    if (coilnum < 0 || coilnum > std::numeric_limits<quint16>::max()) {
        QMessageBox::warning(this, "警告", "值超出 quint16 的范围!");
        return;
    }
    quint16 coilNum = static_cast<quint16>(coilnum);

    if(ui->rb_coil->isChecked())
    {
        if(!mymodbus->readModbusData(1, startAdd, coilNum))
        {
            QMessageBox::warning(this, "警告", "Coils数据读取失败");
            return;
        }
    }
    else if(ui->rb_DI->isChecked())
    {
        if(!mymodbus->readModbusData(2, startAdd, coilNum))
        {
            QMessageBox::warning(this, "警告", "DiscreteInputs数据读取失败");
            return;
        }
    }
    else
    {
        QMessageBox::warning(this, "警告", "请选择需要读取的线圈类型");
        return;
    }
}
void MainWindow::on_pb_writeCoil_clicked()
{
    int startAdd = ui->le_AddCoil->text().toInt();
    QString BinInput = ui->le_dataCoil->text().remove(' ');
    QVector<quint16> dataList;

    int Binlength = BinInput.length();
    int padding = (16 - Binlength % 16) % 16;
    if(padding > 0)
    {
        BinInput.prepend(QString(padding, '0'));
    }

    bool ok;
    for(int i=BinInput.length()-16; i>=0; i-=16)
    {
        QString binSegment = BinInput.mid(i, 16);
        quint16 uIntSegment = binSegment.toUShort(&ok, 2);
        if(ok)
        {
            dataList.append(uIntSegment);
        }
        else
        {
            QMessageBox::warning(this, "警告", "输入的线圈值不是有效二进制数");
            return;
        }
    }
    LOGDEBUG<<"startAdd:"<<startAdd<<" multiNum:"<<Binlength;

    if(Binlength == 1)
    {
        if(!mymodbus->writeModbusData(5, startAdd, dataList, 1))
        {
            QMessageBox::warning(this,"警告","单线圈数据写入失败!");
            return;
        }
    }
    else if(Binlength > 1)
    {
        if(!mymodbus->writeModbusData(15, startAdd, dataList, Binlength))
        {
            QMessageBox::warning(this,"警告","多线圈数据写入失败!");
            return;
        }
    }
    else
    {
        QMessageBox::warning(this,"警告","线圈写入数据错误!");
        return;
    }
}
void MainWindow::on_pb_readRegister_clicked()
{
    int startAdd = ui->le_AddRegister->text().toInt();
    int regnum = ui->sb_regnum->value();
    LOGDEBUG<<"startAdd:"<<startAdd<<"regnum:"<<regnum;

    if(regnum < 0 || regnum > std::numeric_limits<quint16>::max())
    {
        QMessageBox::warning(this, "警告", "值超出 quint16 的范围!");
        return;
    }
    quint16 regNum = static_cast<quint16>(regnum);

    if(ui->rb_HR->isChecked())
    {
        if(!mymodbus->readModbusData(3, startAdd, regNum))
        {
            QMessageBox::warning(this,"警告","HoldingRegisters数据读取失败!");
            return;
        }
    }
    else if(ui->rb_IR->isChecked())
    {
        if(!mymodbus->readModbusData(4, startAdd, regNum))
        {
            QMessageBox::warning(this,"警告","InputRegisters数据读取失败!");
            return;
        }
    }
    else
    {
        QMessageBox::warning(this,"警告","请选择读取寄存器类型");
        return;
    }
}
void MainWindow::on_pb_writeRegister_clicked()
{
    int startAdd = ui->le_AddRegister->text().toInt();
    QString HexInput = ui->le_DataRegister->text().remove(' ');
    QVector<quint16> dataList;
    int Hexlength = HexInput.length();

    int padding = (4- Hexlength % 4) % 4;
    if(padding > 0)
    {
        HexInput.prepend(QString(padding, '0'));
    }

    bool ok;
    for(int i=HexInput.length()-4; i>=0; i-=4)
    {
        QString InputSegment = HexInput.mid(i, 4);
        quint16 HexSegment = InputSegment.toUShort(&ok, 16);
        if(ok)
        {
            dataList.append(HexSegment);
        }
        else
        {
            QMessageBox::warning(this, "警告", "输入的寄存器值不是有效16进制数");
            return;
        }
    }
    LOGDEBUG<<"startAdd:"<<startAdd<<"multiNum:"<<dataList.size();

    if(dataList.size() == 1)
    {
        if(!mymodbus->writeModbusData(6, startAdd, dataList, 1))
        {
            QMessageBox::warning(this,"警告","单个HoldingRegisters数据写入失败!");
            return;
        }
    }
    else if(dataList.size() > 1)
    {
        if(!mymodbus->writeModbusData(16, startAdd, dataList, dataList.size()))
        {
            QMessageBox::warning(this,"警告","多个HoldingRegisters数据写入失败!");
            return;
        }
    }
    else
    {
        QMessageBox::warning(this,"警告","HoldingRegisters写入数据错误!");
        return;
    }
}
void MainWindow::slot_readRegisters(QVector<quint16> valueList)
{
    LOGDEBUG<<"readRegisters size: "<<valueList.size();
    ui->te_show->appendPlainText("readRegisters size: "+ QString::number(valueList.size()));

    // 存储接收到的十六进制数据用于显示
    QString hexData;
    for(int i=0; i<valueList.size(); i++)
    {
        QString hexValue = QString::number(valueList[i], 16).toUpper();
        if(hexValue.length() < 4) hexValue = QString(4 - hexValue.length(), '0') + hexValue; // 确保4位十六进制
        hexData += "0x" + hexValue + " ";
    }
    ui->te_show->appendPlainText(QTime::currentTime().toString("hh:mm:ss: ") + "读取寄存器返回数据:" + hexData + "\n");

    // 解析不同类型的数据
    switch(currentReadType) {
    case READ_VOLTAGE:
        // 解析电压数据（尝试重构32位整数）
        if(valueList.size() >= 2) {
            // 方法1：使用重构函数处理32位数据
            int rawVoltage = reconstructFromVector(valueList,0);
            LOGDEBUG << "原始电压值: " << rawVoltage;

            // 方法2：如果需要单独解析，这里也保留单寄存器解析逻辑
            int singleRegisterValue = static_cast<int>(valueList[0]);

            // 记录两种解析方式的结果用于调试
            LOGDEBUG << "单寄存器电压值: " << singleRegisterValue;

            // 根据实际情况选择合适的解析方式
            currentParams.voltage = singleRegisterValue; // 暂时使用单寄存器值
        }
        // 重置读取类型，准备读取下一种数据
        currentReadType = READ_NONE;
        // 读取电流
        readCurrentData();
        break;

    case READ_CURRENT:
        // 解析电流数据
        if(valueList.size() >= 2) {
            int rawCurrent = reconstructFromVector(valueList,0);
            int singleRegisterValue = static_cast<int>(valueList[0]);

            LOGDEBUG << "原始电流值: " << rawCurrent;
            LOGDEBUG << "单寄存器电流值: " << singleRegisterValue;

            currentParams.current = singleRegisterValue; // 暂时使用单寄存器值
        }
        currentReadType = READ_NONE;
        // 读取送丝机电流
        readFeederCurrentData();
        break;

    case READ_FEEDER_CURRENT:
        // 解析送丝机电流数据
        if(valueList.size() >= 2) {
            int rawFeederCurrent = reconstructFromVector(valueList,0);
            int singleRegisterValue = static_cast<int>(valueList[0]);

            LOGDEBUG << "原始送丝机电流值: " << rawFeederCurrent;
            LOGDEBUG << "单寄存器送丝机电流值: " << singleRegisterValue;

            currentParams.feederCurrent = singleRegisterValue; // 暂时使用单寄存器值
        }
        currentReadType = READ_NONE;
        // 读取送丝机速度
        readFeederSpeedData();
        break;

    case READ_FEEDER_SPEED:
        // 解析送丝机速度数据
        if(valueList.size() >= 2) {
            int rawFeederSpeed = reconstructFromVector(valueList,0);
            int singleRegisterValue = static_cast<int>(valueList[0]);

            LOGDEBUG << "原始送丝机速度值: " << rawFeederSpeed;
            LOGDEBUG << "单寄存器送丝机速度值: " << singleRegisterValue;

            currentParams.feederSpeed = singleRegisterValue; // 暂时使用单寄存器值
        }
        currentReadType = READ_NONE;
        // 所有参数读取完成
        currentParams.isComplete = true;
        // 保存参数到JSON
        saveWeldingParamsToJson();
        break;

    default:
        break;
    }
}

// 从quint16向量重构为32位整数的辅助函数
int MainWindow::reconstructFromVector(const QVector<quint16> &valueList, int startIndex = 0) {
    if (valueList.size() >= startIndex + 2) {
        // 类似于intToVector的反向操作：低16位 + (高16位 << 16)
        int result = static_cast<int>(valueList[startIndex]) |
                     (static_cast<int>(valueList[startIndex + 1]) << 16);
        return result;
    }
    return 0; // 数据不足时返回0
}

//按钮槽函数
bool MainWindow::on_pb_connect_clicked()
{
    connectFlag = true;
    QString ip = ui->le_IP->text().remove(' ');
    int port = ui->le_PORT->text().toInt();
    LOGDEBUG<<"ip: "<<ip<<"port: "<<port;

    ui->te_show->appendPlainText(QTime::currentTime().toString("hh:mm:ss: ") + "ip:" + ip + " port:" + QString::number(port));

    mymodbus->connectToModbus(ip, port);
    if(mymodbus->My_client->state() == QModbusDevice::ConnectedState)
    {
        LOGDEBUG<<"connectFlag:"<<static_cast<int>(connectFlag);
        return true;
    }
    else{
        connectFlag = false;
        return false;
    }
}
void MainWindow::on_pb_unconnect_clicked()
{
    if(mymodbus->My_client->state() == QModbusDevice::ConnectedState){
        mymodbus->My_client->disconnectDevice();
        if(mymodbus->My_client->state() == QModbusDevice::UnconnectedState){
            setLED(ui->lb_wieldstate, 0, 16);
        }
    }
    else{
        QMessageBox::warning(this, "警告", "请检查连接状态!");
        return;
    }
}







/***
 * 二、心跳保活监控 *
***/
//连接质量监控槽函数
void MainWindow::slot_connectionQualityChanged(const ConnectionQuality &quality)
{
    // 更新UI显示连接质量
    double successRate = quality.totalRequests > 0 ?
                             (static_cast<double>(quality.successfulRequests) / quality.totalRequests * 100) : 0;

    ui->lb_successRate->setText(QString("成功率: %1%").arg(successRate, 0, 'f', 1));
    ui->lb_avgLatency->setText(QString("平均延迟: %1ms").arg(quality.averageLatency, 0, 'f', 1));
    ui->lb_totalRequests->setText(QString("总请求: %1").arg(quality.totalRequests));

    // 根据质量调整状态指示灯
    if (successRate > 95 && quality.averageLatency < 100) {
        setLED(ui->lb_quality, 2, 16);  // 绿色 - 优秀
    } else if (successRate > 80 && quality.averageLatency < 500) {
        setLED(ui->lb_quality, 3, 16);  // 黄色 - 良好
    } else {
        setLED(ui->lb_quality, 1, 16);  // 红色 - 较差
    }
}

// 心跳超时处理
void MainWindow::slot_heartbeatTimeout()
{
    LOGDEBUG << "检测到心跳超时，连接可能异常";
    ui->te_show->appendPlainText(
        QTime::currentTime().toString("hh:mm:ss ") +
        "警告：心跳超时，正在尝试恢复连接..."
        );
}

// 重连尝试处理
void MainWindow::slot_reconnectAttempt(int attempt, int maxAttempts)
{
    ui->te_show->appendPlainText(
        QTime::currentTime().toString("hh:mm:ss ") +
        QString("正在进行第%1/%2次重连尝试...").arg(attempt).arg(maxAttempts)
        );
}
void MainWindow::slot_reconnectSuccess()
{
    ui->te_show->appendPlainText(
        QTime::currentTime().toString("hh:mm:ss ") + "重连成功！"
        );
    QMessageBox::information(this, "连接恢复", "与焊机的连接已成功恢复");
}
void MainWindow::slot_reconnectFailed()
{
    ui->te_show->appendPlainText(
        QTime::currentTime().toString("hh:mm:ss ") + "重连失败，请检查网络连接"
        );
    QMessageBox::warning(this, "连接失败",
                         "多次尝试重连失败，请检查：\n1. 网络连接是否正常\n2. 焊机是否开启\n3. IP地址和端口是否正确");
}

//旧的连接状态检测
void MainWindow::slot_bkstateChanged(bool flag)
{
    if(flag)
    {
        ui->lb_bkstate->setText("连接成功");
        ui->te_show->appendPlainText(QTime::currentTime().toString("hh:mm:ss ")+"连接成功");
        //QMessageBox::warning(this, "成功","连接成功");
    }
    else
    {
        ui->lb_bkstate->setText("连接断开");
        ui->te_show->appendPlainText(QTime::currentTime().toString("hh:mm:ss ")+"连接断开");
        //QMessageBox::warning(this, "断开","连接断开");
    }
}
void MainWindow::slot_stateChanged(bool flag)
{
    if(flag)
    {
        ui->lb_state->setText("连接成功");
        ui->te_show->appendPlainText(QTime::currentTime().toString("hh:mm:ss ")+"连接成功");
        //QMessageBox::warning(this, "成功","连接成功");
    }
    else
    {
        ui->lb_state->setText("连接断开");
        ui->te_show->appendPlainText(QTime::currentTime().toString("hh:mm:ss ")+"连接断开");
        //QMessageBox::warning(this, "断开","连接断开");
    }
}

//旧的保活函数
void MainWindow::onTimerTimeout()
{
    if(mymodbus->My_client->state() == QModbusDevice::UnconnectedState && connectFlag == true)
    {
        QString ip = ui->le_IP->text();
        int port = ui->le_PORT->text().toInt();
        mymodbus->connectToModbus(ip, port);
        LOGDEBUG<<"ip: "<<ip<<"port: "<<port<<"断开重连";
    }
    else
    {
        return;
    }
}
void MainWindow::onTimerTimeout2()
{
    if(mymodbus2->My_client->state() == QModbusDevice::UnconnectedState && connectFlag2 == true)
    {
        QString ip = ui->le_bkIP->text();
        int port = ui->le_bkPORT->text().toInt();
        mymodbus2->connectToModbus(ip, port);
        LOGDEBUG<<"bk_ip: "<<ip<<"bk_port: "<<port<<"断开重连";
    }
    else{
        return;
    }
}








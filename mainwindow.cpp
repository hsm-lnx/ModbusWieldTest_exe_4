#include "mainwindow.h"
#include "ui_mainwindow.h"

#include <QPainter>
#include <QSettings>

MainWindow* MainWindow::instance = nullptr;

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
    , ui(new Ui::MainWindow)
    , transModule(nullptr)
    , sub2(nullptr)
    , mymodbus(nullptr)
    , sub(nullptr)
    , mymodbus2(nullptr)
    , sub3(nullptr)
    , robot(nullptr)
    , sub4(nullptr)
    , Timer(nullptr)
    , Timer2(nullptr)
    , UDPCheck(nullptr)
    , angleUpdateTimer(nullptr)
{
    ui->setupUi(this);
    instance = this;
    this->initModbusModule();
    this->initModbusModule2();

    this->initSqlModule();
    this->initTransModule();
    this->initArmLasModule();
    on_pb_co_armlaser_clicked();

    this->initMagnify();

    // 添加：从配置文件读取保存的X_angle值
    QSettings settings("ModbusWieldTest", "AppSettings");
    X_angle = settings.value("LastAngle", 0).toInt();
    on_pb_EHRead_clicked();
    ui->le_Angle->setText(QString::number(X_angle));
    ui->le_Angle_2->setText(QString::number(X_angle));

    // 修改：不再独立加载accumulatedAngle，而是从X_angle派生
    accumulatedAngle = static_cast<float>(X_angle);

    // 添加：从配置文件读取保存的图像文件列表
    QStringList savedImageList = settings.value("Img2InitialOrder").toStringList();
    if (!savedImageList.isEmpty()) {
        // 验证保存的文件路径是否仍然有效
        QStringList validPaths;
        for (const QString& path : savedImageList) {
            if (QFile::exists(path)) {
                validPaths.append(path);
            }
        }
        if (!validPaths.isEmpty()) {
            m_img2InitialOrder = validPaths;
            img2ImageList = m_img2InitialOrder;
            LOGDEBUG << "成功恢复保存的图像文件列表，共" << validPaths.size() << "个文件";
        }
    }

    //安装事件过滤
    ui->Imglabel->installEventFilter(this);

    //this->connectAll();

    setLED(ui->lb_wieldstate, 0, 16);
    setLED(ui->lb_bkstate2, 0, 16);
    setLED(ui->lb_armstate2, 0, 16);
    setLED(ui->lb_laserstate2, 0, 16);

    setDiscwidget();
}



MainWindow::~MainWindow()
{
    sub->quit();
    sub2->quit();
    sub3->quit();
    sub4->quit();
    sub->wait();
    sub2->wait();
    sub3->wait();
    sub4->wait();

    // 3. 停止并删除所有定时器
    if(Timer) {
        Timer->stop();
        delete Timer;
        Timer = nullptr;
    }
    if(Timer2) {
        Timer2->stop();
        delete Timer2;
        Timer2 = nullptr;
    }
    if(UDPCheck) {
        UDPCheck->stop();
        delete UDPCheck;
        UDPCheck = nullptr;
    }
    
    // 4. 删除所有动态创建的业务对象
    delete mymodbus;     // 焊机通信模块
    delete mymodbus2;    // 抱卡通信模块
    delete transModule;  // 转译模块
    delete robot;        // 机器人模块

    delete sub;
    delete sub2;
    delete sub3;
    delete sub4;
    delete angleUpdateTimer;
    // QString filePath = rootPath + "\\current.json";
    // QFile file(filePath);
    // if (file.open(QIODevice::WriteOnly | QIODevice::Truncate)) {
    //     file.resize(0);
    //     file.close();
    // }

    // 添加：保存X_angle值到配置文件
    QSettings settings("ModbusWieldTest", "AppSettings");
    settings.setValue("LastAngle", X_angle);
    
    // 添加：保存图像文件列表到配置文件
    if (!m_img2InitialOrder.isEmpty()) {
        settings.setValue("Img2InitialOrder", m_img2InitialOrder);
    }
    
    settings.sync(); // 确保设置立即写入磁盘

    // if (m_speedCheckTimer) {
    //     m_speedCheckTimer->stop();
    //     delete m_speedCheckTimer;
    // }

    delete ui;
}


void MainWindow::setLED(QLabel *label, int color, int size)
{
    // 将label中的文字清空
    label->setText("");
    // 先设置矩形大小
    // 如果ui界面设置的label大小比最小宽度和高度小，矩形将被设置为最小宽度和最小高度；
    // 如果ui界面设置的label大小比最小宽度和高度大，矩形将被设置为最大宽度和最大高度；
    QString min_width = QString("min-width: %1px;").arg(size);              // 最小宽度：size
    QString min_height = QString("min-height: %1px;").arg(size);            // 最小高度：size
    QString max_width = QString("max-width: %1px;").arg(size);              // 最小宽度：size
    QString max_height = QString("max-height: %1px;").arg(size);            // 最小高度：size
    // 再设置边界形状及边框
    QString border_radius = QString("border-radius: %1px;").arg(size/2);    // 边框是圆角，半径为size/2
    QString border = QString("border:1px solid black;");                    // 边框为1px黑色
    // 最后设置背景颜色
    QString background = "background-color:";
    switch (color) {
    case 0:// 灰色
        background += "rgb(190,190,190)";
        break;
    case 1:// 红色
        background += "rgb(255,0,0)";
        break;
    case 2:// 绿色
        background += "rgb(0,255,0)";
        break;
    case 3: // 黄色
        background += "rgb(255,255,0)";
        break;
    default:
        break;
    }

    const QString SheetStyle = min_width + min_height + max_width + max_height + border_radius + border + background;
    label->setStyleSheet(SheetStyle);
}

void MainWindow::setDiscwidget(){
    LOGDEBUG << "groupBox_11 size:" << ui->groupBox_11->size();

    // 创建并添加discwidget到groupBox_11
    m_discWidget = new DiscWidget(ui->groupBox_11);
    m_discWidget->setObjectName(QString::fromUtf8("discWidget"));
    LOGDEBUG << "discWidget parent:" << m_discWidget->parentWidget();

    // 设置大小策略，使其随父容器变化
    m_discWidget->setSizePolicy(QSizePolicy::Expanding, QSizePolicy::Expanding);

    // 清除groupBox_11中现有的控件
    QLayoutItem *item;
    while ((item = ui->verticalLayout_34->takeAt(0)) != nullptr) {
        QWidget *widget = item->widget();
        if (widget) {
           ui->verticalLayout_34->removeWidget(widget);
           widget->hide(); // 隐藏而不是删除，以防以后需要
        }
        delete item;
    }

    // 添加discwidget到布局并设置为中心布局
    ui->verticalLayout_34->addWidget(m_discWidget, 0, Qt::AlignCenter);

    // 关键修改：设置discwidget的尺寸为groupBox_11的90%，留出边距
    int size = qMin(ui->groupBox_11->width(), ui->groupBox_11->height()) * 0.9;
    m_discWidget->setMinimumSize(size, size);
    m_discWidget->resize(size, size);

    m_discWidget->show(); // 强制显示控件
    m_discWidget->setVisible(true);

    // 强制布局更新和重绘
    ui->verticalLayout_34->update();
    m_discWidget->update();

    LOGDEBUG << "After setting, discWidget size: " << m_discWidget->size();
    LOGDEBUG << "discWidget visible: " << m_discWidget->isVisible();
}


/***
 * 焊机通信设置模块 *
***/
void MainWindow::initModbusModule()
{
    mymodbus = new ModbusTCP;
    sub = new QThread(this);

    mymodbus->moveToThread(sub);
    sub->start();

    Timer = new QTimer(this);
    Timer->setObjectName("Timer");
    Timer->start(100);

    connect(mymodbus, SIGNAL(signal_stateChanged(bool)), this, SLOT(slot_stateChanged(bool)));
    connect(mymodbus, SIGNAL(signal_readCoils(QVector<quint16>)), this, SLOT(slot_readCoils(QVector<quint16>)));
    connect(mymodbus, SIGNAL(signal_readRegisters(QVector<quint16>)), this, SLOT(slot_readRegisters(QVector<quint16>)));
    connect(Timer, &QTimer::timeout, this, &MainWindow::onTimerTimeout);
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


// void MainWindow::slot_readRegisters(QVector<quint16> valueList)
// {
//     LOGDEBUG<<"readRegisters size: "<<valueList.size();
//     ui->te_show->appendPlainText("readRegisters size: "+ QString::number(valueList.size()));
//     for(int i=0; i<valueList.size(); i++)
//     {
//         ui->te_show->appendPlainText(QTime::currentTime().toString("hh:mm:ss: ") + "读取寄存器返回数据:" + "0x"+ \
//                                      QString::number(valueList[i], 16) + "\n");
//     }
// }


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


void MainWindow::on_pb_clear_clicked()
{
    ui->te_show->clear();
}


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


/**
 * 设置数据管理模块
**/
void MainWindow::initSqlModule()
{
    db = QSqlDatabase::addDatabase("QSQLITE");
    if(!db.isValid()){
        QMessageBox::critical(this, "严重错误", "driver not loaded");
        throw "加载数据库驱动失败";
    }
    /*设置要使用的数据库*/
    db.setDatabaseName("./WieldData.db");
    /*连接数据库*/
    bool ok = db.open();
    if(!ok){
        QMessageBox::critical(this, "严重错误", db.lastError().text());
        throw "连接数据库失败";
    }

    /*执行sql语句*/
    items = QString("id,inputA,SSV,inputV,corrV,func,mode,servo_v,servo_ang,robot_v,wield_type,wield_level,wield_result,wield_line");
    model.setQuery(QString("SELECT %1 FROM Data order by id ASC;").arg(items));
    if(model.lastError().isValid()){
        LOGDEBUG<<model.lastError();
    }
    /*显示查询结果*/
    ui->tableView->setModel(&model);

    ui->cb_id->setChecked(true);
    ui->cb_inputA->setChecked(true);
    ui->cb_SSV->setChecked(true);
    ui->cb_inputV->setChecked(true);
    ui->cb_corrV->setChecked(true);
    ui->cb_func->setChecked(true);
    ui->cb_mode->setChecked(true);
    ui->cb_servov->setChecked(true);
    ui->cb_servoang->setChecked(true);
    ui->cb_robotV->setChecked(true);
    ui->cb_wieldtype->setChecked(true);
    ui->cb_wieldlevel->setChecked(true);
    ui->cb_wieldline->setChecked(true);
    ui->cb_result->setChecked(true);

    ui->le_ssV->installEventFilter(this);
    ui->le_v->installEventFilter(this);

    connect(ui->cb_bottom_2, &QCheckBox::stateChanged, this, &MainWindow::onCheckBoxStateChanged2);
    connect(ui->cb_sbottom_2, &QCheckBox::stateChanged, this, &MainWindow::onCheckBoxStateChanged2);
    connect(ui->cb_premid_2, &QCheckBox::stateChanged, this, &MainWindow::onCheckBoxStateChanged2);
    connect(ui->cb_mid_2, &QCheckBox::stateChanged, this, &MainWindow::onCheckBoxStateChanged2);
    connect(ui->cb_cover_2, &QCheckBox::stateChanged, this, &MainWindow::onCheckBoxStateChanged2);

    connect(ui->cb_lftline_2, &QCheckBox::stateChanged, this, &MainWindow::onCheckBoxStateChanged8);
    connect(ui->cb_rgtline_2, &QCheckBox::stateChanged, this, &MainWindow::onCheckBoxStateChanged8);
    connect(ui->cb_midline_2, &QCheckBox::stateChanged, this, &MainWindow::onCheckBoxStateChanged8);

    connect(ui->cb_typeV, &QCheckBox::stateChanged, this, &MainWindow::onCheckBoxStateChanged3);
    connect(ui->cb_typeLl, &QCheckBox::stateChanged, this, &MainWindow::onCheckBoxStateChanged3);
    connect(ui->cb_typeLr, &QCheckBox::stateChanged, this, &MainWindow::onCheckBoxStateChanged3);

    connect(ui->cb_sine, &QCheckBox::stateChanged, this, &MainWindow::onCheckBoxStateChanged5);
    connect(ui->cb_zigzag, &QCheckBox::stateChanged, this, &MainWindow::onCheckBoxStateChanged5);

    connect(ui->cb_lftstrait, &QCheckBox::stateChanged, this, &MainWindow::onCheckBoxStateChanged6);
    connect(ui->cb_rgtstrait, &QCheckBox::stateChanged, this, &MainWindow::onCheckBoxStateChanged6);
    connect(ui->cb_midstrait, &QCheckBox::stateChanged, this, &MainWindow::onCheckBoxStateChanged6);
    connect(ui->cb_round, &QCheckBox::stateChanged, this, &MainWindow::onCheckBoxStateChanged6);


}


//表格标题栏选择
void MainWindow::on_cb_id_stateChanged(int arg1)
{
    Q_UNUSED(arg1);
    check_items();
}

void MainWindow::on_cb_inputA_stateChanged(int arg1)
{
    Q_UNUSED(arg1);
    check_items();
}

void MainWindow::on_cb_SSV_stateChanged(int arg1)
{
    Q_UNUSED(arg1);
    check_items();
}

void MainWindow::on_cb_inputV_stateChanged(int arg1)
{
    Q_UNUSED(arg1);
    check_items();
}

void MainWindow::on_cb_corrV_stateChanged(int arg1)
{
    Q_UNUSED(arg1);
    check_items();
}

void MainWindow::on_cb_func_stateChanged(int arg1)
{
    Q_UNUSED(arg1);
    check_items();
}

void MainWindow::on_cb_mode_stateChanged(int arg1)
{
    Q_UNUSED(arg1);
    check_items();
}


void MainWindow::on_cb_servov_stateChanged(int arg1)
{
    Q_UNUSED(arg1);
    check_items();
}

void MainWindow::on_cb_servoang_stateChanged(int arg1)
{
    Q_UNUSED(arg1);
    check_items();
}

void MainWindow::on_cb_robotV_stateChanged(int arg1)
{
    Q_UNUSED(arg1);
    check_items();
}

void MainWindow::on_cb_wieldtype_stateChanged(int arg1)
{
    Q_UNUSED(arg1);
    check_items();
}

void MainWindow::on_cb_wieldlevel_stateChanged(int arg1)
{
    Q_UNUSED(arg1);
    check_items();
}


void MainWindow::on_cb_wieldline_stateChanged(int arg1)
{
    Q_UNUSED(arg1);
    check_items();
}

void MainWindow::on_cb_result_stateChanged(int arg1)
{
    Q_UNUSED(arg1);
    check_items();
}

void MainWindow::check_items()
{
    items.clear();

    if(ui->cb_id->isChecked())
        items += QString("id") + ",";
    if(ui->cb_inputA->isChecked())
        items += QString("inputA") + ",";
    if(ui->cb_SSV->isChecked())
        items += QString("SSV") + ",";
    if(ui->cb_inputV->isChecked())
        items += QString("inputV") + ",";
    if(ui->cb_corrV->isChecked())
        items += QString("corrV") + ",";
    if(ui->cb_func->isChecked())
        items += QString("func") + ",";
    if(ui->cb_mode->isChecked())
        items += QString("mode") + ",";
    if(ui->cb_servov->isChecked())
        items += QString("servo_v") + ",";
    if(ui->cb_servoang->isChecked())
        items += QString("servo_ang") + ",";
    if(ui->cb_robotV->isChecked())
        items += QString("robot_v") + ",";
    if(ui->cb_wieldtype->isChecked())
        items += QString("wield_type") + ",";
    if(ui->cb_wieldlevel->isChecked())
        items += QString("wield_level") + ",";
    if(ui->cb_wieldline->isChecked())
        items += QString("wield_line") + ",";
    if(ui->cb_result->isChecked())
        items += QString("wield_result") + ",";

    if(items.endsWith(',')){
        items[items.size()-1] = ' ';
    }
    LOGDEBUG<<items;

    model.setQuery(QString("select %1 from Data;").arg(items));
    if(model.lastError().isValid()){
        LOGDEBUG<<model.lastError();
    }
    /*显示查询结果*/
    ui->tableView->setModel(&model);

}


void MainWindow::on_pb_insert_clicked()
{
    /*获取用户输入数据*/
    int id = ui->le_ID->text().toInt();
    int inputA = ui->le_a->text().toInt();
    int SSV = ui->le_ssV->text().toInt();
    int inputV = ui->le_v->text().toInt();

    int corrV = ui->le_corrv->text().toInt();
    if((corrV<-30) || (corrV >30))
    {
        QMessageBox::critical(this, "参数错误", "电压修正在-30～30之间！");
        return;
    }
    int func = 0;
    if(ui->cb_xw->isChecked())
        func |= 1<<3;
    if(ui->cb_fc->isChecked())
        func |= 1<<2;
    if(ui->cb_dd->isChecked())
        func |= 1<<1;
    if(ui->cb_gas->isChecked())
        func |= 1;
    LOGDEBUG<<"func number:"<<func;

    int mode = 0;
    if(ui->rb_uniAC->isChecked())
        mode = 0;
    else if(ui->rb_uniIPS->isChecked())
        mode = 1;
    else if(ui->rb_job->isChecked()){
        mode = 2;
        if((inputV<10) || (inputV >50)){
            QMessageBox::critical(this, "参数错误", "电压在10～50V之间！");
            return;
        }}
    else if(ui->rb_nctrl->isChecked())
        mode = 3;
    else if(ui->rb_sctrl->isChecked()){
        mode = 4;
        if((inputV<10) || (inputV >50)){
            QMessageBox::critical(this, "参数错误", "电压在10～50V之间！");
            return;
        }}
    else{
        QMessageBox::warning(this, "警告", "选择工作模式！");
        return;
    }

    float servoV = ui->le_servoV->text().toFloat();
    servoV = std::round(servoV * 10.0f) / 10.0f;
    int servoAng = ui->le_servoAng->text().toInt();
    int robotv = ui->le_robotv->text().toInt();
    int wieldType = 3;
    if(ui->cb_typeV->isChecked()) wieldType = 0;
    if(ui->cb_typeLl->isChecked()) wieldType = 1;
    if(ui->cb_typeLr->isChecked()) wieldType = 2;

    int wieldLevel = 5;
    if(ui->cb_bottom_2->isChecked()) wieldLevel = 0;
    if(ui->cb_sbottom_2->isChecked()) wieldLevel = 1;
    if(ui->cb_premid_2->isChecked()) wieldLevel = 2;
    if(ui->cb_mid_2->isChecked()) wieldLevel = 3;
    if(ui->cb_cover_2->isChecked()) wieldLevel = 4;

    int wieldLine = 3;
    if(ui->cb_midline_2->isChecked()) wieldLine = 0;
    if(ui->cb_lftline_2->isChecked()) wieldLine = 1;
    if(ui->cb_rgtline_2->isChecked()) wieldLine = 2;

    QString result = ui->le_result_2->text();
    QSqlQuery query;
    query.prepare("INSERT INTO Data "
                  "VALUES (:id,:inputA,:SSV,:inputV,:corrV,:func,"
                  ":mode,:servo_v,:servo_ang,:robot_v,:wield_type,:wield_level,:wield_result,:wield_line)");
    query.bindValue(0, id);
    query.bindValue(1, inputA);
    query.bindValue(2, SSV);
    query.bindValue(3, inputV);
    query.bindValue(4, corrV);
    query.bindValue(5, func);
    query.bindValue(6, mode);
    query.bindValue(7, servoV);
    query.bindValue(8, servoAng);
    query.bindValue(9, robotv);
    query.bindValue(10, wieldType);
    query.bindValue(11, wieldLevel);
    query.bindValue(12, result);
    query.bindValue(13, wieldLine);
    if(!query.exec()){
        LOGDEBUG<<query.lastError().text();
        //throw query.lastError().text();
        QMessageBox::critical(this, "插入失败", query.lastError().text());
        return ;
    }
    ui->le_result_2->clear();
    /*刷新，根据checkBox选择显示*/
    check_items();

}


void MainWindow::on_tableView_pressed(const QModelIndex &index)
{
    if (!index.isValid()) {
        return; // 如果索引无效，直接返回
    }
    int row = index.row();
    QSqlRecord rec = model.record(row);
    ui->le_ID->setText(rec.value(0).toString());
    ui->le_a->setText(rec.value(1).toString());
    ui->le_ssV->setText(rec.value(2).toString());
    ui->le_v->setText(rec.value(3).toString());
    ui->le_corrv->setText(rec.value(4).toString());

    QString func = QString::number(rec.value(5).toInt(), 2)
                       .rightJustified(4, '0');
    ui->cb_xw->setChecked(func[0] == '1');
    ui->cb_fc->setChecked(func[1] == '1');
    ui->cb_dd->setChecked(func[2] == '1');
    ui->cb_gas->setChecked(func[3] == '1');

    int mode = rec.value(6).toInt();
    if(mode == 0)
        ui->rb_uniAC->setChecked(true);
    else if(mode ==1)
        ui->rb_uniIPS->setChecked(true);
    else if(mode == 2)
        ui->rb_job->setChecked(true);
    else if(mode ==3)
        ui->rb_nctrl->setChecked(true);
    else if(mode ==4)
        ui->rb_sctrl->setChecked(true);
    else
    {
        ui->rb_uniAC->setChecked(false);
        ui->rb_uniIPS->setChecked(false);
        ui->rb_job->setChecked(false);
        ui->rb_nctrl->setChecked(false);
        ui->rb_sctrl->setChecked(false);
    }
    float servoV = rec.value(7).toFloat();
    servoV = std::round(servoV * 10.0f) / 10.0f;
    ui->le_servoV->setText(QString::number(servoV));
    ui->le_servoAng->setText(rec.value(8).toString());
    ui->le_robotv->setText(rec.value(9).toString());
    int wield_type = rec.value(10).toInt();
    ui->cb_typeV->setChecked(wield_type == 0);
    ui->cb_typeLl->setChecked(wield_type == 1);
    ui->cb_typeLr->setChecked(wield_type == 2);

    int wield_level = rec.value(11).toInt();
    ui->cb_bottom_2->setChecked(wield_level == 0);
    ui->cb_sbottom_2->setChecked(wield_level == 1);
    ui->cb_premid_2->setChecked(wield_level == 2);
    ui->cb_mid_2->setChecked(wield_level == 3);
    ui->cb_cover_2->setChecked(wield_level == 4);

    int wield_line = rec.value(12).toInt();
    ui->cb_midline_2->setChecked(wield_line == 0);
    ui->cb_lftline_2->setChecked(wield_line == 1);
    ui->cb_rgtline_2->setChecked(wield_line == 2);

    QString result = rec.value(13).toString();
    ui->le_result_2->setText(result);


}


void MainWindow::on_pb_delete_clicked()
{
    bool ok;
    /*获取用户输入数据*/
    int id = ui->le_ID->text().toInt(&ok);
    if(!ok){
        QMessageBox::warning(this, "警告", "ID 字段不合法");
        return;
    }
    QSqlQuery query;
    //query.prepare("delete from employee where id=:id");
    //query.bindValue(":id", id);
    QString del = QString("delete from Data where id=%1").arg(id);
    if(!query.exec(del)){
        QMessageBox::critical(this, "删除失败", query.lastError().text());
        return;
    }
    /*刷新*/
    check_items();
}


void MainWindow::on_pb_update_clicked()
{
    bool ok;
    /*获取用户输入数据*/
    int id = ui->le_ID->text().toInt(&ok);
    if(!ok){
        QMessageBox::warning(this, "警告", "ID 字段不合法");
        return;
    }
    QSqlQuery query;
    QString del = QString("delete from Data where id=%1").arg(id);
    if(!query.exec(del)){
        QMessageBox::critical(this, "修改失败", query.lastError().text());
        return;
    }
    /*插入数据库*/
    /*获取用户输入数据*/
    int A = ui->le_a->text().toInt();
    int ssV = ui->le_ssV->text().toInt();
    int V = ui->le_v->text().toInt();
    int corrv = ui->le_corrv->text().toInt();
    if((corrv<-30) || (corrv >30)){
        QMessageBox::critical(this, "参数错误", "电压修正在-30～30之间！");
        return;
    }
    int Func = 0;
    if(ui->cb_xw->isChecked())
        Func |= (1<<3);
    if(ui->cb_fc->isChecked())
        Func |= (1<<2);
    if(ui->cb_dd->isChecked())
        Func |= (1<<1);
    if(ui->cb_gas->isChecked())
        Func |= 1;
    LOGDEBUG<<"func number:"<<Func;

    int Mode = 0;
    if(ui->rb_uniAC->isChecked())
        Mode = 0;
    else if(ui->rb_uniIPS->isChecked())
        Mode = 1;
    else if(ui->rb_job->isChecked()){
        Mode = 2;
        if((V<10) || (V >50)){
            QMessageBox::critical(this, "参数错误", "电压在10～50V之间！");
            return;
        }}
    else if(ui->rb_nctrl->isChecked())
        Mode = 3;
    else if(ui->rb_sctrl->isChecked()){
        Mode = 4;
        if((V<10) || (V >50)){
            QMessageBox::critical(this, "参数错误", "电压在10～50V之间！");
            return;
        }}
    else{
        QMessageBox::warning(this, "警告", "选择工作模式！");
        return;
    }
    float servoV = ui->le_servoV->text().toFloat();
    servoV = std::round(servoV * 10.0f) / 10.0f;
    int servoAng = ui->le_servoAng->text().toInt();
    int robotv = ui->le_robotv->text().toInt();
    int wieldType = 3;
    if(ui->cb_typeV->isChecked()) wieldType = 0;
    if(ui->cb_typeLl->isChecked()) wieldType = 1;
    if(ui->cb_typeLr->isChecked()) wieldType = 2;

    int wieldLevel = 5;
    if(ui->cb_bottom_2->isChecked()) wieldLevel = 0;
    if(ui->cb_sbottom_2->isChecked()) wieldLevel = 1;
    if(ui->cb_premid_2->isChecked()) wieldLevel = 2;
    if(ui->cb_mid_2->isChecked()) wieldLevel = 3;
    if(ui->cb_cover_2->isChecked()) wieldLevel = 4;

    int wieldLine = 3;
    if(ui->cb_midline_2->isChecked()) wieldLine = 0;
    if(ui->cb_lftline_2->isChecked()) wieldLine = 1;
    if(ui->cb_rgtline_2->isChecked()) wieldLine = 2;

    QString result = ui->le_result_2->text();

    /*插入数据库*/
    query.prepare("INSERT INTO Data "
                  "VALUES (:id,:inputA,:SSV,:inputV,:corrV,:func,"
                  ":mode,:servo_v,:servo_ang,:robotv,:wieldType,:wieldLevel,:wieldresult,:wieldline)");
    query.bindValue(0, id);
    query.bindValue(1, A);
    query.bindValue(2, ssV);
    query.bindValue(3, V);
    query.bindValue(4, corrv);
    query.bindValue(5, Func);
    query.bindValue(6, Mode);
    query.bindValue(7, servoV);
    query.bindValue(8, servoAng);
    query.bindValue(9, robotv);
    query.bindValue(10, wieldType);
    query.bindValue(11, wieldLevel);
    query.bindValue(12, result);
    query.bindValue(13, wieldLine);
    if(!query.exec()){
        LOGDEBUG<<query.lastError().text();
        //throw query.lastError().text();
        QMessageBox::critical(this, "修改失败", query.lastError().text());
        return ;
    }
    ui->le_result_2->clear();
    /*刷新*/
    check_items();
}


void MainWindow::on_pb_select_clicked()
{
    bool ok;
    int id = ui->le_ID->text().toInt(&ok);
    if(!ok){
        QMessageBox::warning(this, "警告", "ID 字段不合法");
        return;
    }

    model.setQuery(QString("select * from Data where id=%1").arg(id));
}


//数据管理页面 一元化模式下禁止输入送丝速度和电压
void MainWindow::on_rb_uniAC_clicked()
{
    set_le();
}

void MainWindow::on_rb_uniIPS_clicked()
{
    set_le();
}

void MainWindow::on_rb_job_clicked()
{
    set_le();
}

void MainWindow::on_rb_nctrl_clicked()
{
    set_le();
}

void MainWindow::on_rb_sctrl_clicked()
{
    set_le();
}

void MainWindow::set_le()
{
    if(ui->rb_uniAC->isChecked() || ui->rb_uniIPS->isChecked())
    {
        ui->le_v->clear();
        ui->le_ssV->clear();
        ui->le_v->setReadOnly(true);
        ui->le_ssV->setReadOnly(true);
    }
    else
    {
        ui->le_v->setReadOnly(false);
        ui->le_ssV->setReadOnly(false);
    }
}



/**
 * 参数设置模块
**/
void MainWindow::on_pb_Call_clicked()
{
    bool ok;
    int id = ui->le_id->text().toInt(&ok);
    if(!ok){
        QMessageBox::warning(this, "警告", "ID字段不合法");
        return;
    }
    QSqlQuery query(QString("select * from Data where id == %1").arg(id));
    if(query.exec())
    {
        while(query.next())
        {
            ui->le_inputA->setText(query.value(1).toString());
            ui->le_SSV->setText(query.value(2).toString());
            ui->le_inputV->setText(query.value(3).toString());
            ui->le_corrV->setText(query.value(4).toString());
            float servov = query.value(7).toFloat();
            servov = std::round(servov * 10.0f) / 10.0f;
            ui->le_servov->setText(QString::number(servov));
            ui->le_servoang->setText(query.value(8).toString());

            QString func = QString::number(query.value(5).toInt(),2)
                               .rightJustified(4,'0');
            ui->cb_Seekpos->setChecked(func[0] == '1');
            ui->cb_Revdraw->setChecked(func[1] == '1');
            ui->cb_Jogfeed->setChecked(func[2] == '1');
            ui->cb_Gascheck->setChecked(func[3] == '1');

            int mode = query.value(6).toInt();
            ui->rb_ACunify->setAutoExclusive(false);
            ui->rb_Ipsunify->setAutoExclusive(false);
            ui->rb_JOB->setAutoExclusive(false);
            ui->rb_Nearctrl->setAutoExclusive(false);
            ui->rb_Sepctrl->setAutoExclusive(false);
            if(mode == 0)
                ui->rb_ACunify->setChecked(true);
            else if(mode ==1)
                ui->rb_Ipsunify->setChecked(true);
            else if(mode == 2)
                ui->rb_JOB->setChecked(true);
            else if(mode ==3)
                ui->rb_Nearctrl->setChecked(true);
            else if(mode ==4)
                ui->rb_Sepctrl->setChecked(true);
            else
            {
                ui->rb_ACunify->setChecked(false);
                ui->rb_Ipsunify->setChecked(false);
                ui->rb_JOB->setChecked(false);
                ui->rb_Nearctrl->setChecked(false);
                ui->rb_Sepctrl->setChecked(false);
            }
            ui->rb_ACunify->setAutoExclusive(true);
            ui->rb_Ipsunify->setAutoExclusive(true);
            ui->rb_JOB->setAutoExclusive(true);
            ui->rb_Nearctrl->setAutoExclusive(true);
            ui->rb_Sepctrl->setAutoExclusive(true);

            int robotv = query.value(9).toInt();
            ui->sld_robotV->setValue(robotv);

            int wieldType = query.value(10).toInt();
            ui->cb_V->setChecked(wieldType == 0);
            ui->cb_Ll->setChecked(wieldType == 1);
            ui->cb_Lr->setChecked(wieldType == 2);

            int wieldLevel = query.value(11).toInt();
            ui->cb_bottom->setChecked(wieldLevel == 0);
            ui->cb_sbottom->setChecked(wieldLevel == 1);
            ui->cb_premid->setChecked(wieldLevel == 2);
            ui->cb_mid->setChecked(wieldLevel == 3);
            ui->cb_cover->setChecked(wieldLevel == 4);

            int wieldLine = query.value(12).toInt();
            ui->cb_midline->setChecked(wieldLine == 0);
            ui->cb_lftline->setChecked(wieldLine == 1);
            ui->cb_rgtline->setChecked(wieldLine == 2);

            QString result = query.value(13).toString();
            ui->le_result->setText(result);
        }
    }
    else{
        LOGDEBUG<< "Call query error:" << query.lastError().text();
    }
}



void MainWindow::on_pb_update_2_clicked()
{
    bool ok;
    /*获取用户输入数据*/
    int id = ui->le_id->text().toInt(&ok);
    if(!ok){
        QMessageBox::warning(this, "警告", "ID 字段不合法");
        return;
    }
    QSqlQuery query;
    QString del = QString("delete from Data where id=%1").arg(id);
    if(!query.exec(del)){
        QMessageBox::critical(this, "修改失败", query.lastError().text());
        return;
    }
    /*插入数据库*/
    /*获取用户输入数据*/
    int A = ui->le_inputA->text().toInt();
    int ssV = ui->le_SSV->text().toInt();
    int V = ui->le_inputV->text().toInt();
    int corrv = ui->le_corrV->text().toInt();
    if((corrv<-30) || (corrv >30)){
        QMessageBox::critical(this, "参数错误", "电压修正在-30～30之间！");
        return;
    }
    int Func = 0;
    if(ui->cb_Seekpos->isChecked())
        Func |= (1<<3);
    if(ui->cb_Revdraw->isChecked())
        Func |= (1<<2);
    if(ui->cb_Jogfeed->isChecked())
        Func |= (1<<1);
    if(ui->cb_Gascheck->isChecked())
        Func |= 1;
    LOGDEBUG<<"func number:"<<Func;

    int Mode = 0;
    if(ui->rb_ACunify->isChecked())
        Mode = 0;
    else if(ui->rb_Ipsunify->isChecked())
        Mode = 1;
    else if(ui->rb_JOB->isChecked()){
        Mode = 2;
        if((V<10) || (V >50)){
            QMessageBox::critical(this, "参数错误", "电压在10～50V之间！");
            return;
        }}
    else if(ui->rb_Nearctrl->isChecked())
        Mode = 3;
    else if(ui->rb_Sepctrl->isChecked()){
        Mode = 4;
        if((V<10) || (V >50)){
            QMessageBox::critical(this, "参数错误", "电压在10～50V之间！");
            return;
        }}
    else{
        QMessageBox::warning(this, "警告", "选择工作模式！");
        return;
    }
    float servoV = ui->le_servov->text().toFloat();
    servoV = std::round(servoV * 10.0f) / 10.0f;
    int servoAng = ui->le_servoang->text().toInt();
    int robotv = ui->sld_robotV->value();
    int wieldType = 3;
    if(ui->cb_V->isChecked()) wieldType = 0;
    if(ui->cb_Ll->isChecked()) wieldType = 1;
    if(ui->cb_Lr->isChecked()) wieldType = 2;

    int wieldLevel = 5;
    if(ui->cb_bottom->isChecked()) wieldLevel = 0;
    if(ui->cb_sbottom->isChecked()) wieldLevel = 1;
    if(ui->cb_premid->isChecked()) wieldLevel = 2;
    if(ui->cb_mid->isChecked()) wieldLevel = 3;
    if(ui->cb_cover->isChecked()) wieldLevel = 4;

    int wieldLine = 3;
    if(ui->cb_midline->isChecked()) wieldLine = 0;
    if(ui->cb_lftline->isChecked()) wieldLine = 1;
    if(ui->cb_rgtline->isChecked()) wieldLine = 2;

    QString result = ui->le_result->text();

    /*插入数据库*/
    query.prepare("INSERT INTO Data "
                  "VALUES (:id,:inputA,:SSV,:inputV,:corrV,:func,"
                  ":mode,:servo_v,:servo_ang,:robotv,:wieldType,:wieldLevel,:wieldresult,:wieldline)");
    query.bindValue(0, id);
    query.bindValue(1, A);
    query.bindValue(2, ssV);
    query.bindValue(3, V);
    query.bindValue(4, corrv);
    query.bindValue(5, Func);
    query.bindValue(6, Mode);
    query.bindValue(7, servoV);
    query.bindValue(8, servoAng);
    query.bindValue(9, robotv);
    query.bindValue(10, wieldType);
    query.bindValue(11, wieldLevel);
    query.bindValue(12, result);
    query.bindValue(13, wieldLine);
    if(!query.exec()){
        LOGDEBUG<<query.lastError().text();
        //throw query.lastError().text();
        QMessageBox::critical(this, "修改失败", query.lastError().text());
        return ;
    }
    ui->le_result->clear();
    /*刷新*/
    check_items();
}


void MainWindow::on_pb_save_clicked()
{
    /*获取用户输入数据*/
    int id = ui->le_id->text().toInt();
    int inputA = ui->le_inputA->text().toInt();
    int SSV = ui->le_SSV->text().toInt();
    int inputV = ui->le_inputV->text().toInt();
    if(ui->rb_ACunify->isChecked() || ui->rb_Ipsunify->isChecked()){
        inputV = 0;
    }else{
        if((inputV<10) || (inputV >50)){
            QMessageBox::critical(this, "参数错误", "电压在10～50V之间！");
            return;
    }}
    int corrV = ui->le_corrV->text().toInt();
    if((corrV<-30) || (corrV >30)){
        QMessageBox::critical(this, "参数错误", "电压修正在-30～30之间！");
        return;
    }
    int func = 0;
    if(ui->cb_Seekpos->isChecked())
        func |= 1<<3;
    if(ui->cb_Revdraw->isChecked())
        func |= 1<<2;
    if(ui->cb_Jogfeed->isChecked())
        func |= 1<<1;
    if(ui->cb_Gascheck->isChecked())
        func |= 1;
    LOGDEBUG<<"func number:"<<func;

    int mode = 0;
    if(ui->rb_ACunify->isChecked())
        mode = 0;
    else if(ui->rb_Ipsunify->isChecked())
        mode = 1;
    else if(ui->rb_JOB->isChecked())
        mode = 2;
    else if(ui->rb_Nearctrl->isChecked())
        mode = 3;
    else if(ui->rb_Sepctrl->isChecked())
        mode = 4;
    else{
        QMessageBox::warning(this, "警告", "选择工作模式！");
        return;
    }

    float servov = ui->le_servov->text().toFloat();
    servov = std::round(servov * 10.0f) / 10.0f;
    int servoang = ui->le_servoang->text().toInt();
    int robotv = ui->sld_robotV->value();

    int wieldtype = 3;
    if(ui->cb_V->isChecked()) wieldtype = 0;
    if(ui->cb_Ll->isChecked()) wieldtype = 1;
    if(ui->cb_Lr->isChecked()) wieldtype = 2;

    int wieldLevel = 5;
    if(ui->cb_bottom->isChecked()) wieldLevel = 0;
    if(ui->cb_sbottom->isChecked()) wieldLevel = 1;
    if(ui->cb_premid->isChecked()) wieldLevel = 2;
    if(ui->cb_mid->isChecked()) wieldLevel = 3;
    if(ui->cb_cover->isChecked()) wieldLevel = 4;


    int wieldLine = 3;
    if(ui->cb_midline->isChecked()) wieldLine = 0;
    if(ui->cb_lftline->isChecked()) wieldLine = 1;
    if(ui->cb_rgtline->isChecked()) wieldLine = 2;

    QString result = ui->le_result->text();

    QSqlQuery query;
    query.prepare("INSERT INTO Data "
                  "VALUES (:id,:inputA,:SSV,:inputV,:corrV,:func,"
                  ":mode,:servo_v,:servo_ang,:robotv,:wieldtype,:wieldlevel,:wieldresult,:wieldline)");
    query.bindValue(0, id);
    query.bindValue(1, inputA);
    query.bindValue(2, SSV);
    query.bindValue(3, inputV);
    query.bindValue(4, corrV);
    query.bindValue(5, func);
    query.bindValue(6, mode);
    query.bindValue(7, servov);
    query.bindValue(8, servoang);
    query.bindValue(9, robotv);
    query.bindValue(10, wieldtype);
    query.bindValue(11, wieldLevel);
    query.bindValue(12, result);
    query.bindValue(13, wieldLine);
    if(!query.exec()){
        LOGDEBUG<<query.lastError().text();
        //throw query.lastError().text();
        QMessageBox::critical(this, "保存失败", query.lastError().text());
        return ;
    }
    ui->le_result->clear();
    /*刷新，根据checkBox选择显示*/
    check_items();
}

//参数设置页面 一元化模式禁止输入送丝和电压
void MainWindow::set_line()
{
    if(ui->rb_ACunify->isChecked() || ui->rb_Ipsunify->isChecked())
    {
        ui->le_inputV->clear();
        ui->le_SSV->clear();
        ui->le_inputV->setReadOnly(true);
        ui->le_SSV->setReadOnly(true);
    }
    else
    {
        ui->le_inputV->setReadOnly(false);
        ui->le_SSV->setReadOnly(false);
    }
}

void MainWindow::on_rb_ACunify_clicked()
{
    set_line();
}

void MainWindow::on_rb_Ipsunify_clicked()
{
    set_line();
}

void MainWindow::on_rb_JOB_clicked()
{
    set_line();
}

void MainWindow::on_rb_Nearctrl_clicked()
{
    set_line();
}

void MainWindow::on_rb_Sepctrl_clicked()
{
    set_line();
}


/**参数设置-转译模块**/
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


void MainWindow::on_pb_execute_clicked()
{
    trans.clear();
    int mode = 0;
    if(ui->rb_ACunify->isChecked())
    {
        mode = 0;
        int corrV = ui->le_corrV->text().toInt();
        if((corrV<-30) || (corrV >30)){
            QMessageBox::critical(this, "参数错误", "电压修正在-30～30之间！");
            return;
        }
        trans.append(corrV);
    }
    else if(ui->rb_Ipsunify->isChecked())
    {
        mode = 1;
        int corrV = ui->le_corrV->text().toInt();
        if((corrV<-30) || (corrV >30)){
            QMessageBox::critical(this, "参数错误", "电压修正在-30～30之间！");
            return;
        }
        trans.append(corrV);
    }
    else if(ui->rb_JOB->isChecked()){
        //mode = 2;
        QMessageBox::critical(this, "JOB模式", "暂未开放");
        return;
    }
    else if(ui->rb_Nearctrl->isChecked())
    {
        //mode = 3;
        QMessageBox::critical(this, "近控模式", "请直接使用送丝旋钮");
        return;
    }

    else if(ui->rb_Sepctrl->isChecked())
    {
        mode = 4;
        if(ui->le_inputV->text().isEmpty()){
            QMessageBox::critical(this, "参数错误", "必须输入电压！");
            return;
        }
        else{
            int inputV = ui->le_inputV->text().toInt();
            trans.append(inputV);
        }
        int inputV = ui->le_inputV->text().toInt();
        trans.append(inputV);
    }
    else{
        QMessageBox::warning(this, "警告", "选择工作模式！");
        return;
    }

    if(ui->le_inputA->text().isEmpty()){
        QMessageBox::critical(this, "参数错误", "必须输入电流！");
        return;
    }
    else{
        int inputA = ui->le_inputA->text().toInt();
        trans.append(inputA);
    }

    int func = 0;
    if(ui->cb_Seekpos->isChecked())
        func |= 1<<3;
    if(ui->cb_Revdraw->isChecked())
        func |= 1<<2;
    if(ui->cb_Jogfeed->isChecked())
        func |= 1<<1;
    if(ui->cb_Gascheck->isChecked())
        func |= 1;
    trans.append(func);
    trans.append(mode);
    trans.append(1);
    emit signal_trans(trans);

    float servov = ui->le_servov->text().toFloat();
    servov = std::round(servov * 10.0f) / 10.0f;
    int servoang = ui->le_servoang->text().toInt();
    //X_angle += servoang;
    //ui->le_Angle->setText(QString::number(X_angle));
    //ui->le_Angle_2->setText(QString::number(X_angle));
    startServo(servov, servoang);
    //rm_set_install_pose(robot->handle, X_angle, 0, 0);

    robot->setVolumn(ui->sld_robotV->value());

    LOGDEBUG<<"execute size:"<<trans.size();
}

void MainWindow::on_pb_setInsAngle_clicked()
{
    int angle = ui->le_Angle->text().toInt();
    //rm_set_install_pose(robot->handle, angle, 0, 0);
    X_angle = angle;
    accumulatedAngle = angle;
    emit accumulated_Angle(accumulatedAngle);
}

void MainWindow::on_cb_Gascheck_stateChanged(int arg1)
{
    trans.clear();

    if(ui->cb_Gascheck->isChecked()){
        int corrV = ui->le_corrV->text().toInt();
        if((corrV<-30) || (corrV >30)){
            QMessageBox::critical(this, "参数错误", "电压修正在-30～30之间！");
            return;
        }
        trans.append(corrV);

        int inputA = 0;
        trans.append(inputA);

        int func = 0;
        func |= 1;
        trans.append(func);
        int mode = 0;
        trans.append(mode);
        trans.append(0);   //实验一下，观察是0还是1开始送气

        emit signal_trans(trans);
    }else{
        trans = {0,0,0,0,3};
        emit signal_trans(trans);
        if(Timer2){Timer2->stop();}
    }

}

void MainWindow::on_cb_Revdraw_stateChanged(int arg1)
{
    trans.clear();

    if(ui->cb_Revdraw->isChecked()){
        int corrV = ui->le_corrV->text().toInt();
        if((corrV<-30) || (corrV >30)){
            QMessageBox::critical(this, "参数错误", "电压修正在-30～30之间！");
            return;
        }
        trans.append(corrV);

        int inputA = 0;
        trans.append(inputA);

        int func = 0;
        func |= 1<<2;
        trans.append(func);
        int mode = 0;
        trans.append(mode);
        trans.append(0);   //实验一下，观察是0还是1开始送气

        emit signal_trans(trans);
    }else{
        trans = {0,0,0,0,3};
        emit signal_trans(trans);
        if(Timer2){Timer2->stop();}
    }
}

void MainWindow::on_cb_Jogfeed_stateChanged(int arg1)
{
    trans.clear();

    if(ui->cb_Jogfeed->isChecked()){
        int corrV = ui->le_corrV->text().toInt();
        if((corrV<-30) || (corrV >30)){
            QMessageBox::critical(this, "参数错误", "电压修正在-30～30之间！");
            return;
        }
        trans.append(corrV);

        int inputA = 0;
        trans.append(inputA);

        int func = 0;
        func |= 1<<1;
        trans.append(func);
        int mode = 0;
        trans.append(mode);
        trans.append(0);   //实验一下，观察是0还是1开始送气

        emit signal_trans(trans);

    }else{
        trans = {0,0,0,0,3};
        emit signal_trans(trans);
        if(Timer2){Timer2->stop();}
    }
}


void MainWindow::on_pb_reset_clicked()
{
    trans.clear();
    trans = {0,0,0,0,2};
    emit signal_trans(trans);
    if(Timer2){Timer2->stop();}
    LOGDEBUG<<"reset size:"<<trans.size();
}

void MainWindow::on_pb_stop_clicked()
{
    trans.clear();
    trans = {0,0,0,0,3};
    emit signal_trans(trans);
    if(Timer2){Timer2->stop();}
    stopServo();
    LOGDEBUG<<"stop size:"<<trans.size();
}


void MainWindow::on_pb_test_clicked()
{
    trans.clear();
    int mode = 0;
    if(ui->rb_ACunify->isChecked())
    {
        mode = 0;
        int corrV = ui->le_corrV->text().toInt();
        if((corrV<-30) || (corrV >30)){
            QMessageBox::critical(this, "参数错误", "电压修正在-30～30之间！");
            return;
        }
        trans.append(corrV);
    }
    else if(ui->rb_Ipsunify->isChecked())
    {
        mode = 1;
        int corrV = ui->le_corrV->text().toInt();
        if((corrV<-30) || (corrV >30)){
            QMessageBox::critical(this, "参数错误", "电压修正在-30～30之间！");
            return;
        }
        trans.append(corrV);
    }
    else if(ui->rb_JOB->isChecked()){
        //mode = 2;
        QMessageBox::critical(this, "JOB模式", "暂未开放");
        return;
    }
    else if(ui->rb_Nearctrl->isChecked())
    {
        //mode = 3;
        QMessageBox::critical(this, "近控模式", "请直接使用送丝旋钮");
        return;
    }

    else if(ui->rb_Sepctrl->isChecked())
    {
        mode = 4;
        if(ui->le_inputV->text().isEmpty()){
            QMessageBox::critical(this, "参数错误", "必须输入电压！");
            return;
        }
        else{
            int inputV = ui->le_inputV->text().toInt();
            trans.append(inputV);
        }
        int inputV = ui->le_inputV->text().toInt();
        trans.append(inputV);
    }
    else{
        QMessageBox::warning(this, "警告", "选择工作模式！");
        return;
    }

    if(ui->le_inputA->text().isEmpty()){
        QMessageBox::critical(this, "参数错误", "必须输入电流！");
        return;
    }
    else{
        int inputA = ui->le_inputA->text().toInt();
        trans.append(inputA);
    }

    int func = 0;
    if(ui->cb_Seekpos->isChecked())
        func |= 1<<3;
    if(ui->cb_Revdraw->isChecked())
        func |= 1<<2;
    if(ui->cb_Jogfeed->isChecked())
        func |= 1<<1;
    if(ui->cb_Gascheck->isChecked())
        func |= 1;
    trans.append(func);
    trans.append(mode);
    trans.append(0);
    emit signal_trans(trans);

    LOGDEBUG<<"test size:"<<trans.size();
    
    // 发送完测试信息后，开始读取焊接参数
    // 先重置参数
    currentParams.reset();
    // 开始读取电压数据（读取流程会在slot_readRegisters中继续）
    readVoltageData();
}

// 读取焊接电压数据
void MainWindow::readVoltageData() {
    currentReadType = READ_VOLTAGE;
    bool success = mymodbus->readModbusData(4, 32, 16); // A33-A48对应地址32-47
    if (!success) {
        LOGDEBUG << "读取电压数据失败";
        currentReadType = READ_NONE;
    }
}

// 读取焊接电流数据
void MainWindow::readCurrentData() {
    currentReadType = READ_CURRENT;
    bool success = mymodbus->readModbusData(4, 48, 16); // A49-A64对应地址48-63
    if (!success) {
        LOGDEBUG << "读取电流数据失败";
        currentReadType = READ_NONE;
    }
}

// 读取送丝机电流数据
void MainWindow::readFeederCurrentData() {
    currentReadType = READ_FEEDER_CURRENT;
    bool success = mymodbus->readModbusData(4, 64, 8); // A65-A72对应地址64-71
    if (!success) {
        LOGDEBUG << "读取送丝机电流数据失败";
        currentReadType = READ_NONE;
    }
}

// 读取送丝机速度数据
void MainWindow::readFeederSpeedData() {
    currentReadType = READ_FEEDER_SPEED;
    bool success = mymodbus->readModbusData(4, 80, 16); // E81-E96对应地址80-95
    if (!success) {
        LOGDEBUG << "读取送丝机速度数据失败";
        currentReadType = READ_NONE;
    }
}

// 保存焊接参数到JSON文件
void MainWindow::saveWeldingParamsToJson() {
    if (!currentParams.isComplete) {
        LOGDEBUG << "参数不完整，无法保存";
        return;
    }
    
    // 准备JSON文件路径
    QString jsonFilePath = QCoreApplication::applicationDirPath() + "/welding_data.json";
    
    // 创建新的参数对象
    QJsonObject paramsObj;
    paramsObj["timestamp"] = QDateTime::currentDateTime().toString("yyyy-MM-dd hh:mm:ss.zzz");
    paramsObj["voltage"] = currentParams.voltage;
    paramsObj["current"] = currentParams.current;
    paramsObj["feederCurrent"] = currentParams.feederCurrent;
    paramsObj["feederSpeed"] = currentParams.feederSpeed;
    
    // 创建JSON文档
    QJsonDocument doc(paramsObj);
    
    // 以追加方式打开文件
    QFile file(jsonFilePath);
    if (file.open(QIODevice::WriteOnly | QIODevice::Append | QIODevice::Text)) {
        // 写入JSON对象，每行一个
        file.write(doc.toJson(QJsonDocument::Compact));
        file.write("\n");
        file.close();
        LOGDEBUG << "焊接参数已保存到JSON文件: " << jsonFilePath;
        ui->te_show->appendPlainText(QTime::currentTime().toString("hh:mm:ss ") + "焊接参数已保存到JSON文件");
    } else {
        LOGDEBUG << "无法打开JSON文件进行写入: " << jsonFilePath;
    }
    
    // 重置参数
    currentParams.reset();
}

// 从quint16向量重构为32位整数的辅助函数
int reconstructFromVector(const QVector<quint16> &valueList, int startIndex = 0) {
    if (valueList.size() >= startIndex + 2) {
        // 类似于intToVector的反向操作：低16位 + (高16位 << 16)
        int result = static_cast<int>(valueList[startIndex]) | 
                    (static_cast<int>(valueList[startIndex + 1]) << 16);
        return result;
    }
    return 0; // 数据不足时返回0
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
            int rawVoltage = reconstructFromVector(valueList);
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
            int rawCurrent = reconstructFromVector(valueList);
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
            int rawFeederCurrent = reconstructFromVector(valueList);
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
            int rawFeederSpeed = reconstructFromVector(valueList);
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

void MainWindow::on_pb_execute_2_clicked()
{
    trans.clear();
    int mode = 0;
    if(ui->rb_ACunify->isChecked())
    {
        mode = 0;
        int corrV = ui->le_corrV->text().toInt();
        if((corrV<-30) || (corrV >30)){
            QMessageBox::critical(this, "参数错误", "电压修正在-30～30之间！");
            return;
        }
        trans.append(corrV);
    }
    else if(ui->rb_Ipsunify->isChecked())
    {
        mode = 1;
        int corrV = ui->le_corrV->text().toInt();
        if((corrV<-30) || (corrV >30)){
            QMessageBox::critical(this, "参数错误", "电压修正在-30～30之间！");
            return;
        }
        trans.append(corrV);
    }
    else if(ui->rb_JOB->isChecked()){
        //mode = 2;
        QMessageBox::critical(this, "JOB模式", "暂未开放");
        return;
    }
    else if(ui->rb_Nearctrl->isChecked())
    {
        //mode = 3;
        QMessageBox::critical(this, "近控模式", "请直接使用送丝旋钮");
        return;
    }

    else if(ui->rb_Sepctrl->isChecked())
    {
        mode = 4;
        if(ui->le_inputV->text().isEmpty()){
            QMessageBox::critical(this, "参数错误", "必须输入电压！");
            return;
        }
        else{
            int inputV = ui->le_inputV->text().toInt();
            trans.append(inputV);
        }
        int inputV = ui->le_inputV->text().toInt();
        trans.append(inputV);
    }
    else{
        QMessageBox::warning(this, "警告", "选择工作模式！");
        return;
    }

    if(ui->le_inputA->text().isEmpty()){
        QMessageBox::critical(this, "参数错误", "必须输入电流！");
        return;
    }
    else{
        int inputA = ui->le_inputA->text().toInt();
        trans.append(inputA);
    }

    int func = 0;
    if(ui->cb_Seekpos->isChecked())
        func |= 1<<3;
    if(ui->cb_Revdraw->isChecked())
        func |= 1<<2;
    if(ui->cb_Jogfeed->isChecked())
        func |= 1<<1;
    if(ui->cb_Gascheck->isChecked())
        func |= 1;
    trans.append(func);
    trans.append(mode);
    trans.append(1);
    emit signal_trans(trans);

    robot->setVolumn(ui->sld_robotV->value());

    LOGDEBUG<<"execute size:"<<trans.size();
}

void MainWindow::on_pb_stop_2_clicked()
{
    trans.clear();
    trans = {0,0,0,0,3};
    emit signal_trans(trans);
    if(Timer2){Timer2->stop();}
}


/*
*设置抱卡通信模块*
*/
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
 * 设置机械臂与激光模块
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


}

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

void MainWindow::initMagnify()
{
    // 初始化放大显示小部件
    m_zoomWidget = new QLabel(this);
    m_zoomWidget->setWindowFlags(Qt::FramelessWindowHint | Qt::ToolTip);
    m_zoomWidget->setAttribute(Qt::WA_TranslucentBackground);
    m_zoomWidget->setAlignment(Qt::AlignCenter);
    m_zoomWidget->setFixedSize(m_zoomWidgetSize, m_zoomWidgetSize);
    m_zoomWidget->hide();

    ptworld = new Pix2World;
}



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

void MainWindow::on_seamDataReceived(const QByteArray &seamData)
{
    // 主线程收到机械臂的 seamData，转发给激光计算
    Lasersocket->write(seamData);
    ui->lasertrans->appendPlainText("发送"+ seamData +"到激光");
    // if (taskId==100){
    //     on_stopSendButton_clicked();
    // }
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



void MainWindow::on_sb_job_valueChanged(int arg1)
{
    taskId = arg1;
    QByteArray ca = QString("(2,%1)").arg(taskId).toUtf8();
    Lasersocket->write(ca);
    LOGDEBUG << "数据发送成功，内容:" << ca;
}


void MainWindow::on_sb_jobId_valueChanged(int arg1)
{
    taskId = arg1;
    QByteArray ca = QString("(2,%1)").arg(taskId).toUtf8();
    Lasersocket->write(ca);
}


void MainWindow::on_pb_clrRobotsend_clicked()
{
    ui->robotsend->clear();
}

void MainWindow::on_pb_clearlstrans_clicked()
{
    ui->lasertrans->clear();
}


void MainWindow::showCameraImage(cv::Mat mat)
{
    cv::Mat img = mat.clone();
    cvtColor(img, img, cv::COLOR_BGR2RGB);
    auto Img=mat_to_image(mat);
    QPixmap _pix = QPixmap::fromImage(Img).scaled(ui->Imglabel->size(), Qt::KeepAspectRatio, Qt::SmoothTransformation);
    ui->Imglabel->setPixmap(_pix);
}


void MainWindow::on_btn_start_get_img_clicked()
{
    ui->Imglabel->clear();
    if(!getImage){
        ui->btn_start_get_img->setText("关闭摄像");
        laser_cameraThread=new Laser_CameraThread;
        connect(laser_cameraThread,&Laser_CameraThread::showCameraImage,this,&MainWindow::showCameraImage);
        laser_cameraThread->start();
        getImage = true;
    }else{
        ui->btn_start_get_img->setText("打开摄像");
        if(laser_cameraThread!=nullptr){
            laser_cameraThread->stop_grab_img();
            laser_cameraThread->wait();
            delete laser_cameraThread;
            laser_cameraThread = nullptr;
        }
        getImage = false;
    }
}


QImage MainWindow::mat_to_image(const cv::Mat &mat)
{
    if(mat.type() == CV_8UC1)
    {
        QImage image_tempsave = QImage(mat.cols,mat.rows, QImage::Format_Indexed8);
        image_tempsave.setColorCount(256);
        for(int i = 0; i < 256; i++)
        {
            image_tempsave.setColor(i, qRgb(i, i, i));
        }
        uchar *pSrc = mat.data;
        for(int row = 0; row < mat.rows; row ++)
        {
            uchar *pDest = image_tempsave.scanLine(row);
            memcpy(pDest, pSrc, mat.cols);
            pSrc += mat.step;
        }
        return image_tempsave;
    } else if(mat.type() == CV_8UC2)
    {

        mat.convertTo(mat, CV_8UC1);
        QImage img = QImage((const uchar*)(mat.data),mat.cols, mat.rows, mat.step,QImage::Format_Grayscale8);
        return img.copy();
    }
    else if(mat.type() == CV_8UC3)
    {

        QImage image((uchar*)(mat.data), mat.cols, mat.rows,mat.step,QImage::Format_RGB888);
        return image;
    }
    else if(mat.type() == CV_8UC4)
    {
        const uchar *pSrc = (const uchar*)mat.data;
        QImage image(pSrc, mat.cols, mat.rows, mat.step, QImage::Format_ARGB32);
        return image.copy();
    }
    else
    {
        return QImage();
    }
}

void MainWindow::on_pb_savelastImg_clicked()
{
    // 获取当前显示的图片
    QPixmap pixmap = ui->Imglabel->pixmap();
    if (pixmap.isNull()) {
        ui->te_show->appendPlainText(QTime::currentTime().toString("hh:mm:ss") + " 错误：没有可保存的图片");
        return;
    }

    // 获取机械臂当前位姿
    rm_current_arm_state_t current_state;
    int ret = rm_get_current_arm_state(robot->handle, &current_state);
    if (ret != 0) {
        ui->te_show->appendPlainText(QTime::currentTime().toString("hh:mm:ss") + " 错误：无法获取机械臂位姿");
        return;
    }

    // 调整图像大小
    QPixmap resizedPixmap = pixmap.scaled(1280, 1024, Qt::KeepAspectRatio, Qt::SmoothTransformation);

    // 获取当前位姿（单位：米）
    float x_base = current_state.pose.position.x;
    float y_base = current_state.pose.position.y;
    float z_base = current_state.pose.position.z;
    float Rx = current_state.pose.euler.rx;
    float Ry = current_state.pose.euler.ry;
    float Rz = current_state.pose.euler.rz;

    // 构造位姿字符串
    QString poseStr = QString("%1,%2,%3,%4,%5,%6").arg(x_base, 0, 'f', 7).arg(y_base, 0, 'f', 7).arg(z_base, 0, 'f', 7)
                     .arg(Rx, 0, 'f', 7).arg(Ry, 0, 'f', 7).arg(Rz, 0, 'f', 7);

    // 保存到img文件夹
    QString imgFolderPath = "D:\\Qtfiles\\ModbusWieldTest_exe_4\\img";
    QDir imgDir(imgFolderPath);
    if (!imgDir.exists()) {
        imgDir.mkpath(".");
    }
    QString imgFilePath = imgFolderPath + "/" + poseStr + ".png";
    if (resizedPixmap.save(imgFilePath)) {
        ui->te_show->appendPlainText(QTime::currentTime().toString("hh:mm:ss") + " 成功保存图片到：" + imgFilePath);
    } else {
        ui->te_show->appendPlainText(QTime::currentTime().toString("hh:mm:ss") + " 错误：保存图片到img文件夹失败");
    }

    // 保存到img2文件夹
    QString img2FolderPath = sourceFileDir + "\\img2";
    QDir img2Dir(img2FolderPath);
    if (!img2Dir.exists()) {
        img2Dir.mkpath(".");
    }
    QString img2FilePath = img2FolderPath + "/" + poseStr + ".png";
    if (resizedPixmap.save(img2FilePath)) {
        ui->te_show->appendPlainText(QTime::currentTime().toString("hh:mm:ss") + " 成功保存图片到：" + img2FilePath);
        
        // 将图片路径添加到帧序列
        if (!img2ImageList.contains(img2FilePath)) {
            img2ImageList.append(img2FilePath);
            
            // 如果是第一次添加，同时更新初始顺序
            if (m_img2InitialOrder.isEmpty()) {
                m_img2InitialOrder = img2ImageList;
            }
            
            ui->te_show->appendPlainText(QTime::currentTime().toString("hh:mm:ss") + " 成功将图片添加到帧序列");
        }
    } else {
        ui->te_show->appendPlainText(QTime::currentTime().toString("hh:mm:ss") + " 错误：保存图片到img2文件夹失败");
    }

    // 在JSON文件末尾补充全0帧
    QString jsonFilePath = "D:/QTfiles/ModbusWieldTest_exe_4/GetWavePoint_exe/converted_weld_data.json";
    QFile jsonFile(jsonFilePath);
    if (jsonFile.open(QIODevice::ReadWrite | QIODevice::Text)) {
        QTextStream stream(&jsonFile);
        QString jsonContent = stream.readAll();
        jsonFile.close();
        
        // 创建全0帧数据
        nlohmann::json zeroFrame = nlohmann::json::array();
        
        // 创建四个全0点
        for (const std::string& label : {"LT", "RT", "LB", "RB"}) {
            nlohmann::json zeroPoint = nlohmann::json::array();
            zeroPoint.push_back(0.0); // x
            zeroPoint.push_back(0.0); // y
            zeroPoint.push_back(0.0); // z
            zeroPoint.push_back(0.0); // Rx
            zeroPoint.push_back(0.0); // Ry
            zeroPoint.push_back(0.0); // Rz
            zeroPoint.push_back(label);
            zeroFrame.push_back(zeroPoint);
        }
        
        // 解析现有JSON
        nlohmann::json jsonData;
        try {
            jsonData = nlohmann::json::parse(jsonContent.toStdString());
            
            // 将全0帧添加到pose数组末尾
            jsonData["pose"].push_back(zeroFrame);
            
            // 写回文件
            if (jsonFile.open(QIODevice::WriteOnly | QIODevice::Text)) {
                QTextStream outStream(&jsonFile);
                outStream << QString::fromStdString(jsonData.dump(2));
                jsonFile.close();
                ui->te_show->appendPlainText(QTime::currentTime().toString("hh:mm:ss") + " 成功在JSON文件末尾添加全0帧");
            } else {
                ui->te_show->appendPlainText(QTime::currentTime().toString("hh:mm:ss") + " 错误：无法写入JSON文件");
            }
        } catch (const nlohmann::json::exception& e) {
            ui->te_show->appendPlainText(QTime::currentTime().toString("hh:mm:ss") + " 错误：解析JSON文件失败：" + QString::fromStdString(e.what()));
        }
    } else {
        ui->te_show->appendPlainText(QTime::currentTime().toString("hh:mm:ss") + " 错误：无法打开JSON文件");
    }
}


/**直焊缝扫描取点执行函数**/
void MainWindow::straightImage()
{
    QPixmap pixmap = ui->Imglabel->pixmap();
    rm_current_arm_state_t current_state;
    int ret = rm_get_current_arm_state(robot->handle, &current_state);

    if (!pixmap.isNull() && ret == 0)
    {
        qint64 captureTimestamp = QDateTime::currentMSecsSinceEpoch();
        // 调整图像大小
        QPixmap resizedPixmap = pixmap.scaled(1280, 1024, Qt::KeepAspectRatio, Qt::SmoothTransformation);

        // 获取当前位姿（单位：米）
        float x_base = current_state.pose.position.x;
        float y_base = current_state.pose.position.y;
        float z_base = current_state.pose.position.z;
        float Rx = current_state.pose.euler.rx;
        float Ry = current_state.pose.euler.ry;
        float Rz = current_state.pose.euler.rz;

        // 用于空间坐标转换的基准坐标（毫米单位）
        QVector3D base_coord(x_base * 1000, y_base * 1000, z_base * 1000);
        QString pose = QString("%1,%2,%3,%4,%5,%6,").arg(x_base,0,'f',7).arg(y_base,0,'f',7).arg(z_base,0,'f',7).arg(Rx,0,'f',7).arg(Ry,0,'f',7).arg(Rz,0,'f',7);

        // 转换为OpenCV图像
        QImage image = resizedPixmap.toImage();

        // 创建一个存储BGR格式的Mat
        cv::Mat converted;

        // 检查图像格式并进行相应转换
        if (image.format() == QImage::Format_ARGB32) {
            // 4通道图像转换为3通道BGR
            cv::Mat rgbaMat(image.height(), image.width(), CV_8UC4, image.bits(), image.bytesPerLine());
            cv::cvtColor(rgbaMat, converted, cv::COLOR_BGRA2BGR);
        } else if (image.format() == QImage::Format_RGB32 ||
                   image.format() == QImage::Format_ARGB32_Premultiplied) {
            // 32位格式(ARGB)转换为3通道BGR
            cv::Mat argbMat(image.height(), image.width(), CV_8UC4, image.bits(), image.bytesPerLine());
            cv::cvtColor(argbMat, converted, cv::COLOR_BGRA2BGR);
        } else if (image.format() == QImage::Format_RGB888) {
            // 24位RGB格式转换为3通道BGR
            cv::Mat rgbMat(image.height(), image.width(), CV_8UC3, image.bits(), image.bytesPerLine());
            // 注意：QImage的RGB888格式是RGB顺序，而OpenCV默认是BGR顺序
            cv::cvtColor(rgbMat, converted, cv::COLOR_RGB2BGR);
        } else if (image.format() == QImage::Format_Grayscale8) {
            // 单通道灰度图转换为3通道BGR
            cv::Mat grayMat(image.height(), image.width(), CV_8UC1, image.bits(), image.bytesPerLine());
            cv::cvtColor(grayMat, converted, cv::COLOR_GRAY2BGR);
        } else {
            // 其他格式先转换为RGB888，再转换为BGR
            image = image.convertToFormat(QImage::Format_RGB888);
            cv::Mat rgbMat(image.height(), image.width(), CV_8UC3, image.bits(), image.bytesPerLine());
            cv::cvtColor(rgbMat, converted, cv::COLOR_RGB2BGR);
        }

        // 确保深拷贝数据以确保内存安全
        converted = converted.clone();

        // 执行预处理和 FROSAC 算法
        vector<vector<Point>> D_vec;
        vector<cv::Point> D = frosac_preprocess(converted, pose);
        if(ui->cb_V->isChecked()) {D = compressPoints(D);}
        vector<Line> lines = FROSAC(D, D_vec);
        if(lines.size() < 2) {
            LOGDEBUG << tr("No Enough Lines") << tr("未检测到足够的直线来计算交点。");
            return;
        }else if(lines.size() >= 5 ){
            LOGDEBUG << tr("Too Much Lines") << tr("交叉线太多。");
            return;
        }

        cv::Point2f lt, rt, lb, rb, midPoint;
        auto compareX = [](const cv::Point& a, const cv::Point& b) { return a.x < b.x; };

        //以下V口焊缝与搭接分类，对于V口，包含四条、三条直线两种情况
        //对于搭接，可能需对3个点进行另外处理，包含两条直线、三条直线两种情况
        if(lines.size()==4){
            double a2=0.0 , a3=0.0;
            for(const auto &point:D_vec[2]){
                a2 += point.x;
            }
            for(const auto &point:D_vec[3]){
                a3 += point.x;
            }
            a2 /= D_vec[2].size();
            a3 /= D_vec[2].size();
            if(a2>a3){
                std::swap(lines[2],lines[3]);
                std::swap(D_vec[2],D_vec[3]);
            }
            lt = computeIntersection(lines[0], lines[1]);
            rt = computeIntersection(lines[0], lines[3]);
            auto minIt = std::min_element(D_vec[3].begin(), D_vec[3].end(), compareX);
            rb = static_cast<cv::Point2f>(*minIt); // 解引用迭代器并转换类型
            auto maxIt = std::max_element(D_vec[1].begin(), D_vec[1].end(), compareX);
            lb = static_cast<cv::Point2f>(*maxIt); // 解引用迭代器并转换类型
        }else if(lines.size()==3){
            std::sort(D_vec[0].begin(),D_vec[0].end(),compareX);
            std::sort(D_vec[1].begin(),D_vec[1].end(),compareX);
            std::sort(D_vec[2].begin(),D_vec[2].end(),compareX);
            if(ui->cb_Ll->isChecked()||ui->cb_Lr->isChecked()){
                cv::Point2f L = D_vec[0].back();
                cv::Point2f R = D_vec[2].front();
                if(L.y > R.y){
                    lt = D_vec[0][D_vec[0].size()-1-D_vec[1].size()];
                    lb = L;
                    rt = R;
                    rb = lb;
                }else{
                    lt = L;
                    lb = R;
                    rt = D_vec[2][0+D_vec[1].size()];
                    rb = lb;
                }
            }else{

                cv::Point2f inter = computeIntersection(lines[2], lines[1]);
                lt = computeIntersection(lines[0], lines[1]);
                //lb = D_vec[1].back().y< inter.y ?D_vec[1].back():D_vec[1][D_vec[1].size()-20];
                lb = inter;
                //lb = D_vec[1].back();
                rt = computeIntersection(lines[2], lines[0]);
                //rb = D_vec[2].front().y<inter.y?D_vec[2].front() :D_vec[2][20];
                rb = lb;
            }
        }else if(lines.size()==2){
            std::sort(D_vec[0].begin(),D_vec[0].end(),compareX);
            std::sort(D_vec[1].begin(),D_vec[1].end(),compareX);
            cv::Point2f L = D_vec[0].back();
            cv::Point2f R = D_vec[1].front();
            if(abs(L.x-R.x) >= 100){
                return;
            }else{
                if(L.y>R.y){
                    lt = D_vec[0][D_vec[0].size()-1-int(cv::norm(L-R))];
                    lb = L;
                    rt = R;
                    rb = lb;
                }else{
                    lt = L;
                    lb = R;
                    rt = D_vec[1][0+int(cv::norm(L-R))];
                    rb = lb;
                }
            }
        }

        nlohmann::json currentPoseGroup = nlohmann::json::array();

        auto isValidPoint = [&](const cv::Point2f& pt){
            return (pt.x > 0 && pt.y > 0 && pt.x < 1280 && pt.y < 1024);
        };

        // 转换并存储四个点 =======================
        auto convertAndAddPoint = [&](const cv::Point2f& pt, const std::string& label) {
            if (isValidPoint(pt)) {
                // 转换像素坐标为空间坐标
                QString result = ptworld->pt2World(pt.x, pt.y, base_coord, Rx, Ry, Rz);


                // 解析结果并转换为米单位
                QStringList coords = result.remove("(").remove(")").split(",");
                if (coords.size() == 3) {
                    double x = coords[0].toDouble() / 1000.0;
                    double y = coords[1].toDouble() / 1000.0;
                    double z = coords[2].toDouble() / 1000.0;

                    // 创建点数据: [x, y, z, Rx, Ry, Rz, label]
                    nlohmann::json pointData = nlohmann::json::array();
                    pointData.push_back(x);
                    pointData.push_back(y);
                    pointData.push_back(z);
                    pointData.push_back(Rx);
                    pointData.push_back(Ry);
                    pointData.push_back(Rz);
                    pointData.push_back(label);

                    currentPoseGroup.push_back(pointData);
                }else{
                    LOGDEBUG << tr("pt2World Transform Failed") ;
                }
            }else{
                LOGDEBUG << tr("pt Wrong:") ;
            }
        };

        // 转换四个点
        convertAndAddPoint(lt, "LT");
        convertAndAddPoint(rt, "RT");
        convertAndAddPoint(lb, "LB");
        convertAndAddPoint(rb, "RB");

        // 如果成功转换了所有四个点，添加到JSON
        if (currentPoseGroup.size() == 4) {
            auto pixelTo3D = [&](const cv::Point2f& pt) -> std::optional<cv::Point3d>
            {
                if (pt.x <= 0 || pt.y <= 0 || pt.x >= 1280 || pt.y >= 1024)
                    return std::nullopt;

                QString q = ptworld->pt2World(pt.x, pt.y, base_coord, Rx, Ry, Rz);
                QStringList c = q.remove('(').remove(')').split(',');
                if (c.size() != 3) return std::nullopt;

                return cv::Point3d(c[0].toDouble() / 1000.0,
                                   c[1].toDouble() / 1000.0,
                                   c[2].toDouble() / 1000.0);
            };
            //第二部分写入的方法
            auto appendPose = [&](const cv::Point3d& p3, const std::string& label) {
                nlohmann::json j = { p3.x, p3.y, p3.z, Rx, Ry, Rz, label };
                // 检查是否存在相同label的元素
                for (auto& item : currentPoseGroup) {
                    // 假设label存储在json对象的最后一个元素
                    if (item.size() > 0 && item.back() == label) {
                        item = j;  // 覆盖原数据
                        break;
                    }
                }
            };
            //转换
            std::optional<cv::Point3d> lt3 = pixelTo3D(lt);
            std::optional<cv::Point3d> rt3 = pixelTo3D(rt);
            std::optional<cv::Point3d> lb3 = pixelTo3D(lb);
            std::optional<cv::Point3d> rb3 = pixelTo3D(rb);
            //保证和原来的代码一致，改个名
            cv::Point3d LT = *lt3;
            cv::Point3d RT = *rt3;
            cv::Point3d LB = *lb3;
            cv::Point3d RB = *rb3;
            //返回都有效的情况下进行放缩
            if (!(!lt3 || !rt3 || !lb3 || !rb3)){
                //计算两段各自长度，根据搭接类型进行调节
                double LB2LT = std::sqrt((LB.x-LT.x)*(LB.x-LT.x)+(LB.y-LT.y)*(LB.y-LT.y)+(LB.z-LT.z)*(LB.z-LT.z));
                double RB2RT = std::sqrt((RB.x-RT.x)*(RB.x-RT.x)+(RB.y-RT.y)*(RB.y-RT.y)+(RB.z-RT.z)*(RB.z-RT.z));
                if (ui->cb_Ll->isChecked())
                {
                    // 让 RT-RB 的距离 = LB-LT 的距离
                    double targetLen = LB2LT;
                    double curLen    = RB2RT;
                    if (curLen > 1e-6)          // 避免除零
                    {
                        double scale = targetLen / curLen;
                        RT = RB + (RT - RB) * scale;
                    }
                }else if (ui->cb_Lr->isChecked())
                {
                    double targetLen = RB2RT;
                    double curLen    = LB2LT;
                    if (curLen > 1e-6)
                    {
                        double scale = targetLen / curLen;
                        LT = LB + (LT - LB) * scale;
                    }
                }
            }
            //插入到局部文本
            appendPose(LT, "LT");
            appendPose(RT, "RT");
            appendPose(LB, "LB");
            appendPose(RB, "RB");

            m_outputJson["pose"].push_back(currentPoseGroup);
            LOGDEBUG << "pose 4d added";
            // 构造保存路径
            QString filePath = QString("D:\\Qtfiles\\ModbusWieldTest_exe_4\\img\\%1.png").arg(pose);
            // 保存图像
            if (!resizedPixmap.save(filePath)){
                LOGDEBUG << tr("Save Failed") << tr("Failed to save the image.");
                return;
            }
            else{
                LOGDEBUG << QString("Image saved successfully to %1").arg(filePath);
            }
            drawLines(converted, lines, filePath.toUtf8().toStdString(), lt, rt, lb, rb, cv::Scalar(0, 0, 255), 2);

            // 实时控制：计算并发送中点(基于lb rb 像素中点转换)
            if (isValidPoint(lb) && isValidPoint(rb)) {
                cv::Point2f midPoint((lb.x + rb.x)/2, (lb.y + rb.y)/2);
                QString result = ptworld->pt2World(midPoint.x, midPoint.y, base_coord, Rx, Ry, Rz);
                QStringList coords = result.remove("(").remove(")").split(",");
                rm_pose_t current;
                current.position.x = coords[0].toDouble()/1000.0;
                current.position.y = coords[1].toDouble()/1000.0;
                current.position.z = coords[2].toDouble()/1000.0;
                current.euler.rx = Rx;
                current.euler.ry = Ry;
                current.euler.rz = Rz;

                emit sendBotDataToClient(current);
                LOGDEBUG << QString("跟踪获取耗时：%1ms").arg(QDateTime::currentMSecsSinceEpoch() - captureTimestamp);
            }
        }
    }else{
        LOGDEBUG << QString("没有图片或机械臂求解错误:%1").arg(ret);
        return;
    }
}


void MainWindow::roundImage()
{
    // 获取 QLabel 上的 QPixmap
    QPixmap pixmap = ui->Imglabel->pixmap();
    rm_current_arm_state_t current_state;
    int ret = rm_get_current_arm_state(robot->handle, &current_state);

    if (!pixmap.isNull() && ret == 0)
    {
        qint64 captureTimestamp = QDateTime::currentMSecsSinceEpoch();
        // 调整图像大小为 1280x1024
        QPixmap resizedPixmap = pixmap.scaled(1280, 1024, Qt::KeepAspectRatio, Qt::SmoothTransformation);

        // 获取当前机械臂位姿作为图片名
        float x_base = current_state.pose.position.x;
        float y_base = current_state.pose.position.y;
        float z_base = current_state.pose.position.z;
        float Rx = current_state.pose.euler.rx;
        float Ry = current_state.pose.euler.ry;
        float Rz = current_state.pose.euler.rz;
        // 用于空间坐标转换的基准坐标（毫米单位）
        QVector3D base_coord(x_base * 1000, y_base * 1000, z_base * 1000);
        QString pose = QString("%1,%2,%3,%4,%5,%6,").arg(x_base,0,'f',7).arg(y_base,0,'f',7).arg(z_base,0,'f',7).arg(Rx,0,'f',7).arg(Ry,0,'f',7).arg(Rz,0,'f',7);

        // 转换为OpenCV图像
        QImage image = resizedPixmap.toImage();

        // 创建一个存储BGR格式的Mat
        cv::Mat converted;

        // 检查图像格式并进行相应转换
        if (image.format() == QImage::Format_ARGB32) {
            // 4通道图像转换为3通道BGR
            cv::Mat rgbaMat(image.height(), image.width(), CV_8UC4, image.bits(), image.bytesPerLine());
            cv::cvtColor(rgbaMat, converted, cv::COLOR_BGRA2BGR);
        } else if (image.format() == QImage::Format_RGB32 ||
                   image.format() == QImage::Format_ARGB32_Premultiplied) {
            // 32位格式(ARGB)转换为3通道BGR
            cv::Mat argbMat(image.height(), image.width(), CV_8UC4, image.bits(), image.bytesPerLine());
            cv::cvtColor(argbMat, converted, cv::COLOR_BGRA2BGR);
        } else if (image.format() == QImage::Format_RGB888) {
            // 24位RGB格式转换为3通道BGR
            cv::Mat rgbMat(image.height(), image.width(), CV_8UC3, image.bits(), image.bytesPerLine());
            // 注意：QImage的RGB888格式是RGB顺序，而OpenCV默认是BGR顺序
            cv::cvtColor(rgbMat, converted, cv::COLOR_RGB2BGR);
        } else if (image.format() == QImage::Format_Grayscale8) {
            // 单通道灰度图转换为3通道BGR
            cv::Mat grayMat(image.height(), image.width(), CV_8UC1, image.bits(), image.bytesPerLine());
            cv::cvtColor(grayMat, converted, cv::COLOR_GRAY2BGR);
        } else {
            // 其他格式先转换为RGB888，再转换为BGR
            image = image.convertToFormat(QImage::Format_RGB888);
            cv::Mat rgbMat(image.height(), image.width(), CV_8UC3, image.bits(), image.bytesPerLine());
            cv::cvtColor(rgbMat, converted, cv::COLOR_RGB2BGR);
        }

        // 确保深拷贝数据以确保内存安全
        converted = converted.clone();

        // 执行预处理和 FROSAC 算法
        vector<vector<Point>> D_vec;
        vector<cv::Point> D = frosac_preprocess(converted, pose);
        vector<Line> lines = FROSAC(D, D_vec);
        if(lines.size() < 2) {
            LOGDEBUG << tr("No Enough Lines") << tr("未检测到足够的直线来计算交点。");
            return;
        }else if(lines.size() >= 4 ){
            LOGDEBUG << tr("Too Much Lines") << tr("交叉线太多。");
            return;
        }

        cv::Point2f lt, rt, lb, rb, midPoint;
        auto compareX = [](const cv::Point& a, const cv::Point& b) { return a.x < b.x; };

        //以下V口焊缝与搭接分类，对于V口，包含四条、三条直线两种情况
        //对于搭接，可能需对3个点进行另外处理，包含两条直线、三条直线两种情况
        if(lines.size()==3){

            std::sort(D_vec[0].begin(),D_vec[0].end(),compareX);
            std::sort(D_vec[1].begin(),D_vec[1].end(),compareX);
            std::sort(D_vec[2].begin(),D_vec[2].end(),compareX);
            if(D_vec[0].size()>200 && D_vec[2].size()>300){
                cv::Point2f L = D_vec[0].back();
                cv::Point2f R = D_vec[2].front();
                if(L.y > R.y){
                    lt = D_vec[0][D_vec[0].size()-1-D_vec[1].size()];
                    lb = L;
                    rt = R;
                    rb = lb;
                }else{
                    lt = L;
                    lb = R;
                    rt = D_vec[2][0+D_vec[1].size()];
                    rb = lb;
                }
            }else{
                cv::Point2f inter = computeIntersection(lines[2], lines[1]);
                lt = computeIntersection(lines[0], lines[1]);
                //lb = D_vec[1].back().y< inter.y ?D_vec[1].back():D_vec[1][D_vec[1].size()-20];
                lb = inter;
                //lb = D_vec[1].back();
                rt = computeIntersection(lines[2], lines[0]);
                //rb = D_vec[2].front().y<inter.y?D_vec[2].front() :D_vec[2][20];
                rb = lb;
            }
        }else if(lines.size()==2){
            std::sort(D_vec[0].begin(),D_vec[0].end(),compareX);
            std::sort(D_vec[1].begin(),D_vec[1].end(),compareX);
            cv::Point2f L = D_vec[0].back();
            cv::Point2f R = D_vec[1].front();
            if(L.y>R.y){
                lt = D_vec[0][D_vec[0].size()-1-int(cv::norm(L-R))];
                lb = L;
                rt = R;
                rb = lb;
            }else{
                lt = L;
                lb = R;
                rt = D_vec[1][0+int(cv::norm(L-R))];
                rb = lb;
            }
        }

        nlohmann::json currentPoseGroup = nlohmann::json::array();

        auto isValidPoint = [&](const cv::Point2f& pt){
            return (pt.x > 0 && pt.y > 0 && pt.x < 1280 && pt.y < 1024);
        };

        // 转换并存储四个点 =======================
        auto convertAndAddPoint = [&](const cv::Point2f& pt, const std::string& label) {
            if (isValidPoint(pt)) {
                // 转换像素坐标为空间坐标
                QString result = ptworld->pt2World(pt.x, pt.y, base_coord, Rx, Ry, Rz);

                // 解析结果并转换为米单位
                QStringList coords = result.remove("(").remove(")").split(",");
                if (coords.size() == 3) {
                    double x = coords[0].toDouble() / 1000.0;
                    double y = coords[1].toDouble() / 1000.0;
                    double z = coords[2].toDouble() / 1000.0;

                    // 创建点数据: [x, y, z, Rx, Ry, Rz, label]
                    nlohmann::json pointData = nlohmann::json::array();
                    pointData.push_back(x);
                    pointData.push_back(y);
                    pointData.push_back(z);
                    pointData.push_back(Rx);
                    pointData.push_back(Ry);
                    pointData.push_back(Rz);
                    pointData.push_back(label);

                    currentPoseGroup.push_back(pointData);
                }
            }
        };

        // 转换四个点
        convertAndAddPoint(lt, "LT");
        convertAndAddPoint(rt, "RT");
        convertAndAddPoint(lb, "LB");
        convertAndAddPoint(rb, "RB");

        // 如果成功转换了所有四个点，添加到JSON
        if (currentPoseGroup.size() == 4) {
            auto pixelTo3D = [&](const cv::Point2f& pt) -> std::optional<cv::Point3d>
            {
                if (pt.x <= 0 || pt.y <= 0 || pt.x >= 1280 || pt.y >= 1024)
                    return std::nullopt;

                QString q = ptworld->pt2World(pt.x, pt.y, base_coord, Rx, Ry, Rz);
                QStringList c = q.remove('(').remove(')').split(',');
                if (c.size() != 3) return std::nullopt;

                return cv::Point3d(c[0].toDouble() / 1000.0,
                                   c[1].toDouble() / 1000.0,
                                   c[2].toDouble() / 1000.0);
            };
            //第二部分写入的方法
            auto appendPose = [&](const cv::Point3d& p3, const std::string& label) {
                nlohmann::json j = { p3.x, p3.y, p3.z, Rx, Ry, Rz, label };
                // 检查是否存在相同label的元素
                for (auto& item : currentPoseGroup) {
                    // 假设label存储在json对象的最后一个元素
                    if (item.size() > 0 && item.back() == label) {
                        item = j;  // 覆盖原数据
                        break;
                    }
                }
            };
            //转换
            std::optional<cv::Point3d> lt3 = pixelTo3D(lt);
            std::optional<cv::Point3d> rt3 = pixelTo3D(rt);
            std::optional<cv::Point3d> lb3 = pixelTo3D(lb);
            std::optional<cv::Point3d> rb3 = pixelTo3D(rb);
            //保证和原来的代码一致，改个名
            cv::Point3d LT = *lt3;
            cv::Point3d RT = *rt3;
            cv::Point3d LB = *lb3;
            cv::Point3d RB = *rb3;
            //返回都有效的情况下进行放缩
            if (!(!lt3 || !rt3 || !lb3 || !rb3)){
                //计算两段各自长度，根据搭接类型进行调节
                double LB2LT = std::sqrt((LB.x-LT.x)*(LB.x-LT.x)+(LB.y-LT.y)*(LB.y-LT.y)+(LB.z-LT.z)*(LB.z-LT.z));
                double RB2RT = std::sqrt((RB.x-RT.x)*(RB.x-RT.x)+(RB.y-RT.y)*(RB.y-RT.y)+(RB.z-RT.z)*(RB.z-RT.z));
                if (ui->cb_Ll->isChecked())
                {
                    // 让 RT-RB 的距离 = LB-LT 的距离
                    double targetLen = LB2LT;
                    double curLen    = RB2RT;
                    if (curLen > 1e-6)          // 避免除零
                    {
                        double scale = targetLen / curLen;
                        RT = RB + (RT - RB) * scale;
                    }
                }else if (ui->cb_Lr->isChecked())
                {
                    double targetLen = RB2RT;
                    double curLen    = LB2LT;
                    if (curLen > 1e-6)
                    {
                        double scale = targetLen / curLen;
                        LT = LB + (LT - LB) * scale;
                    }
                }
            }
            //插入到局部文本
            appendPose(LT, "LT");
            appendPose(RT, "RT");
            appendPose(LB, "LB");
            appendPose(RB, "RB");

            // 计算相位差 - 识别点与机械臂底座在YZ平面内的角度差
            if (!(!lt3 || !rt3 || !lb3 || !rb3)) {
                // 选择一个有效的点（这里选择LB RB中点）
                cv::Point3d selectedPoint;
                selectedPoint.x = (LB.x + RB.x) / 2.0;
                selectedPoint.y = (LB.y + RB.y) / 2.0;
                selectedPoint.z = (LB.z + RB.z) / 2.0;

                // 获取机械臂底座中心点坐标（base_coord是从机械臂获取的当前位姿）
                double angleBase = accumulatedAngle + ServoStartangle;
                angleBase = fmodf(angleBase, 360.0f);
                if (angleBase < 0) {
                    angleBase += 360.0f;
                }
                double angleBaseRad = angleBase * M_PI / 180.0; // 转换为0-2π弧度

                // 计算两个向量与Y轴的夹角（弧度）
                double anglePoint = atan2(selectedPoint.z, selectedPoint.y); // 识别点连线与Y轴夹角

                // 优化的角度规约方法，确保角度在0-2π范围内
                anglePoint = fmod(anglePoint, 2 * M_PI); // 获取角度除以2π的余数
                if (anglePoint < 0) {
                    anglePoint += 2 * M_PI; // 如果余数为负，加上2π
                }

                // 计算基于劣弧的角度差
                // 先计算原始差值
                double phaseDiffRad = angleBaseRad - anglePoint;
                // 调整到-π到π范围（劣弧）
                if (phaseDiffRad > M_PI) {
                    phaseDiffRad -= 2 * M_PI;
                } else if (phaseDiffRad < -M_PI) {
                    phaseDiffRad += 2 * M_PI;
                }
                if (!firstFrameRecorded) {
                    firstFramePhaseDiff = phaseDiffRad;
                    firstFrameRecorded = true;
                    LOGDEBUG << "已记录第一帧相位差：" << firstFramePhaseDiff << "弧度";
                }

                // 将相位差添加到JSON中
                // 创建一个包含相位差的JSON对象
                nlohmann::json phaseDiffData = nlohmann::json::array();
                phaseDiffData.push_back(phaseDiffRad);
                phaseDiffData.push_back("phase_diff");
                currentPoseGroup.push_back(phaseDiffData);

                LOGDEBUG << QString("计算得到相位差: %1弧度").arg(phaseDiffRad);

                // 根据相位差计算焊枪区域并更新discWidget显示
                // 将相位差从弧度转换为角度
                double phaseDiffDeg = phaseDiffRad * 180.0 / M_PI;

                // 根据公式计算焊枪角度：discwidget = accumulatedangle + 90 - 相位差
                float torchAngle = angleBase - phaseDiffDeg;
                //float torchAngle = accumulatedAngle;
                torchAngle = fmodf(torchAngle, 360.0f);
                if (torchAngle < 0) {
                    torchAngle += 360.0f;
                }
                // 更新discWidget显示
                m_discWidget->updateRegionByAngle(torchAngle);
            }

            m_outputJson["pose"].push_back(currentPoseGroup);
            LOGDEBUG << "pose 4d added";
            emit imageRecognitionSucceeded();
            // 构造保存路径
            QString filePath = QString("D:\\Qtfiles\\ModbusWieldTest_exe_4\\img\\%1.png").arg(pose);
            // 保存图像
            if (!resizedPixmap.save(filePath)){
                LOGDEBUG << tr("Save Failed") << tr("Failed to save the image.");
                return;
            }
            else{
                LOGDEBUG << QString("Image saved successfully to %1").arg(filePath);
            }
            drawLines(converted, lines, filePath.toUtf8().toStdString(), lt, rt, lb, rb, cv::Scalar(0, 0, 255), 2);
            LOGDEBUG << QString("识别本帧耗时：%1ms").arg(QDateTime::currentMSecsSinceEpoch() - captureTimestamp);
        }
    }
    else{
        LOGDEBUG << tr("No Image") << tr("No image to save.");
    }
}


//事件过滤
bool MainWindow::eventFilter(QObject *obj, QEvent *event)
{
    if (obj == ui->Imglabel) {
        if (event->type() == QEvent::MouseButtonPress) { //鼠标按下，显示放大窗口
            QMouseEvent *mouseEvent = static_cast<QMouseEvent*>(event);
            if (mouseEvent->button() == Qt::LeftButton) {
                m_mousePos = mouseEvent->pos();
                m_isDragging = true;  //通过这个bool值决定鼠标是否在按下拖动状态

                // 获取当前显示的图像
                m_currentPixmap = ui->Imglabel->pixmap();
                if (!m_currentPixmap.isNull()) {
                    updateZoomWidget();
                    m_zoomWidget->show();
                }
                return true;
            }
        } else if (event->type() == QEvent::MouseMove && m_isDragging) {//鼠标按下移动，不断刷新显示放大窗口
            QMouseEvent *mouseEvent = static_cast<QMouseEvent*>(event);
            m_mousePos = mouseEvent->pos();
            updateZoomWidget();
            return true;
        } else if (event->type() == QEvent::MouseButtonRelease) { //鼠标松开，计算拖动时最后一刻的鼠标位置坐标
            QMouseEvent *mouseEvent = static_cast<QMouseEvent*>(event);
            if (mouseEvent->button() == Qt::LeftButton && m_isDragging) {
                m_isDragging = false;
                m_zoomWidget->hide();

                // 处理鼠标释放事件，获取像素坐标
                if (!m_currentPixmap.isNull()) {
                    // 获取标签和图像的尺寸
                    QSize labelSize = ui->Imglabel->size();
                    QSize imageSize = m_currentPixmap.size();

                    // 计算图像在标签中的实际显示区域
                    QRect imageRect = calculateScaledImageRect(labelSize, imageSize);
                    LOGDEBUG << "ImageRect: " << imageRect << "ImageSize: " << imageSize;

                    // 检查点击是否在图像区域内
                    if (imageRect.contains(m_mousePos)) {
                        // 将点击坐标转换为图像上的相对坐标
                        QPointF relativePos(
                            (m_mousePos.x() - imageRect.left()) / static_cast<double>(imageRect.width()),
                            (m_mousePos.y() - imageRect.top()) / static_cast<double>(imageRect.height())
                            );

                        // 根据目标范围缩放坐标
                        double targetWidth = 1280;
                        double targetHeight = 1024;
                        QPointF imagePos(
                            relativePos.x() * targetWidth,
                            relativePos.y() * targetHeight
                            );

                        // 输出或使用计算得到的图像坐标
                        LOGDEBUG << "Image coordinates (X,Y):" << imagePos.x() << "," << imagePos.y();
                        ui->X_edt->setText(QString::number(imagePos.x()));
                        ui->Y_edt->setText(QString::number(imagePos.y()));
                        rm_current_arm_state_t current_state;
                        rm_get_current_arm_state(robot->handle, &current_state);
                        float x = current_state.pose.position.x * 1000;
                        float y = current_state.pose.position.y * 1000;
                        float z = current_state.pose.position.z * 1000;
                        QVector3D base_coord(x, y, z);
                        float Rx = current_state.pose.euler.rx;
                        float Ry = current_state.pose.euler.ry;
                        float Rz = current_state.pose.euler.rz;
                        ui->le_pt2world->setText(ptworld->pt2World(imagePos.x(), imagePos.y(),base_coord,Rx,Ry,Rz));

                        updtConPtJson = ui->rb_lt->isChecked() || ui->rb_rt->isChecked()
                                        || ui->rb_lb->isChecked() || ui->rb_rb->isChecked();
                        if(updtConPtJson){
                            updateCovertedPointInJSON();
                        }
                    }
                }
                return true;
            }
        } else if (event->type() == QEvent::Leave && m_isDragging) {
            // 鼠标离开标签时隐藏放大窗口
            m_zoomWidget->hide();
            return true;
        } else if (event->type() == QEvent::Enter && m_isDragging) {
            // 鼠标回到标签时显示放大窗口
            updateZoomWidget();
            m_zoomWidget->show();
            return true;
        }
    }

    if (obj->isWidgetType() && event->type() == QEvent::Enter) {
        QToolTip::showText(QCursor::pos(), "点击图像界面取点");
    } else if (obj->isWidgetType() && event->type() == QEvent::Leave) {
        QToolTip::hideText();
    }

    return QWidget::eventFilter(obj, event);
}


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


QRect MainWindow::calculateScaledImageRect(const QSize &labelSize, const QSize &imageSize)
{
    // 计算缩放后的图像尺寸（保持纵横比）
    double widthRatio = static_cast<double>(labelSize.width()) / imageSize.width();
    double heightRatio = static_cast<double>(labelSize.height()) / imageSize.height();
    double scaleFactor = qMin(widthRatio, heightRatio);

    int scaledWidth = qRound(imageSize.width() * scaleFactor);
    int scaledHeight = qRound(imageSize.height() * scaleFactor);

    // 计算居中位置
    int x = (labelSize.width() - scaledWidth) / 2;
    int y = (labelSize.height() - scaledHeight) / 2;

    return QRect(x, y, scaledWidth, scaledHeight);
}


// 更新放大窗口的内容和位置
void MainWindow::updateZoomWidget()
{
    // 如果当前没有图像，直接返回
    if (m_currentPixmap.isNull()) return;

    // 将鼠标在标签上的相对坐标转换为全局屏幕坐标
    QPoint globalPos = ui->Imglabel->mapToGlobal(m_mousePos);
    // 设置放大窗口的位置，在鼠标位置右下方偏移10像素，避免遮挡鼠标
    QPoint widgetPos = globalPos + QPoint(10, 10);

    // 获取图像标签和原始图像的尺寸
    QSize labelSize = ui->Imglabel->size();        // 标签的显示尺寸
    QSize imageSize = m_currentPixmap.size();      // 原始图像的尺寸

    // 计算图像在标签中的实际显示区域（考虑缩放和居中）
    QRect imageRect = calculateScaledImageRect(labelSize, imageSize);

    // 如果鼠标不在图像区域内，直接返回
    if (!imageRect.contains(m_mousePos)) return;

    // 计算鼠标在图像上的相对位置（0-1之间的值）
    QPointF relativePos(
        (m_mousePos.x() - imageRect.left()) / static_cast<double>(imageRect.width()),
        (m_mousePos.y() - imageRect.top()) / static_cast<double>(imageRect.height())
    );

    // 将相对位置转换为原始图像上的实际像素坐标
    QPoint imagePos(
        relativePos.x() * imageSize.width(),
        relativePos.y() * imageSize.height()
    );

    // 计算要放大的区域大小
    // m_zoomWidgetSize 是放大窗口的显示大小
    // m_zoomFactor 是放大倍数
    int zoomAreaSize = m_zoomWidgetSize / m_zoomFactor;

    // 创建要放大的矩形区域，以鼠标位置为中心
    QRect zoomRect(
        qMax(0, imagePos.x() - zoomAreaSize/2),           // 左边界，确保不小于0
        qMax(0, imagePos.y() - zoomAreaSize/2),           // 上边界，确保不小于0
        zoomAreaSize,                                     // 宽度
        zoomAreaSize                                      // 高度
    );

    // 确保放大区域不会超出图像边界
    zoomRect.setRight(qMin(imageSize.width() - 1, zoomRect.right()));    // 右边界
    zoomRect.setBottom(qMin(imageSize.height() - 1, zoomRect.bottom())); // 下边界

    // 从原图中提取指定区域并放大到指定大小
    QPixmap zoomedPixmap = m_currentPixmap.copy(zoomRect).scaled(
        m_zoomWidgetSize, m_zoomWidgetSize,              // 目标大小
        Qt::KeepAspectRatio,                            // 保持纵横比
        Qt::SmoothTransformation                        // 使用平滑变换
    );

    // 创建一个稍大的透明背景，用于绘制边框
    QPixmap framePixmap(m_zoomWidgetSize + 4, m_zoomWidgetSize + 4);
    framePixmap.fill(Qt::transparent);                  // 填充透明色

    // 创建画笔，用于绘制边框和十字线
    QPainter painter(&framePixmap);
    // 在透明背景上绘制放大的图像，留出2像素的边距
    painter.drawPixmap(2, 2, zoomedPixmap);

    // 绘制红色十字线，帮助定位中心点
    painter.setPen(QPen(Qt::red, 1));
    painter.drawLine(m_zoomWidgetSize/2 + 2, 0, m_zoomWidgetSize/2 + 2, m_zoomWidgetSize + 4);  // 垂直线
    painter.drawLine(0, m_zoomWidgetSize/2 + 2, m_zoomWidgetSize + 4, m_zoomWidgetSize/2 + 2);  // 水平线

    // 绘制黑色边框
    painter.setPen(QPen(Qt::black, 2));
    painter.drawRect(0, 0, m_zoomWidgetSize + 3, m_zoomWidgetSize + 3);
    painter.end();  // 结束绘制

    // 将处理好的图像设置到放大窗口
    m_zoomWidget->setPixmap(framePixmap);

    // 获取鼠标所在位置的屏幕
    QScreen *screen = QGuiApplication::screenAt(globalPos);
    if (!screen) {
        // 如果获取失败，使用主屏幕
        screen = QGuiApplication::primaryScreen();
    }
    // 获取屏幕的几何信息
    QRect screenRect = screen->geometry();

    // 确保放大窗口不会超出屏幕边界
    if (widgetPos.x() + m_zoomWidgetSize > screenRect.right()) {
        // 如果会超出右边界，将窗口放在鼠标左侧
        widgetPos.setX(globalPos.x() - m_zoomWidgetSize - 10);
    }
    if (widgetPos.y() + m_zoomWidgetSize > screenRect.bottom()) {
        // 如果会超出下边界，将窗口放在鼠标上方
        widgetPos.setY(globalPos.y() - m_zoomWidgetSize - 10);
    }

    // 移动放大窗口到计算好的位置
    m_zoomWidget->move(widgetPos);
}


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


//环缝跟踪:位姿写入由激光读取返回控制，在clientInfoSlot执行
void MainWindow::on_pb_saveRoute_clicked()
{
    if(ChaseFlag == false){

        ui->pb_saveRoute->setText("停止跟踪");
        // QByteArray cb = "(3,1)";
        // Lasersocket->write(cb);
        // LOGDEBUG << "数据发送成功，内容:" << cb;
        // emit sendTimeron();
        ChaseFlag = true;

        robot->ifReady=true;
        ifRecord = true;
        angleAutoUpdate = false;

        if(!ui->cb_DN200->isChecked() && !ui->cb_DN300->isChecked() && !ui->cb_DN400->isChecked()){
            QMessageBox::warning(this, "警告", "请选择管道半径！");
            return;
        }

        // 初始化JSON对象
        m_outputJson = nlohmann::json::object();
        m_outputJson["pose"] = nlohmann::json::array();
        m_isRecording = true;
        //m_outputJson.clear();

        // 清空保存目录下的所有图片
        QDir dir("D:\\Qtfiles\\ModbusWieldTest_exe_4\\img");
        if (dir.exists()) {
            QStringList files = dir.entryList(QDir::Files);
            foreach(QString file, files) {
                dir.remove(file);
            }
            LOGDEBUG << "Cleared all images in img directory";
        } else {
            // 如果目录不存在则创建
            dir.mkpath(".");
        }

        // 清空保存目录下的所有图片
        QDir dir2("D:\\Qtfiles\\ModbusWieldTest_exe_4\\img2");
        if (dir2.exists()) {
            QStringList files = dir2.entryList(QDir::Files);
            foreach(QString file, files) {
                dir2.remove(file);
            }
            LOGDEBUG << "Cleared all images in img2 directory";
        }

        QDir preprocessDir("D:/QTfiles/ModbusWieldTest_exe_4/preprocess_img");
        if (preprocessDir.exists()) {
            // 获取所有子目录（排除.和..）
            QStringList subDirs = preprocessDir.entryList(QDir::Dirs | QDir::NoDotAndDotDot);
            foreach (QString subDirName, subDirs) {
                QDir subDir(preprocessDir.filePath(subDirName));
                // 递归删除子目录及其所有内容
                if (subDir.removeRecursively()) {
                    LOGDEBUG << "Deleted subdirectory: " << subDirName;
                } else {
                    LOGDEBUG << "Failed to delete subdirectory: " << subDirName;
                }
            }
            LOGDEBUG << "Cleared all subdirectories in preprocess_img directory";
        }

        double t = timeCount();

        if(t!=0){
            if(!ui->cb_round->isChecked()){
                QMessageBox::warning(this, "警告", "当前不是环缝跟踪，请清空卡盘数据！");
                return;
            }
            stopServo();  // 先停止卡盘

            // 获取用户输入的总转动角度和转速
            double bkRate = ui->le_servov->text().toDouble() < 0.001  ? ui->le_bkRate->text().toDouble() : ui->le_servov->text().toDouble();
            currentBkRate = std::round(bkRate * 10.0f) / 10.0f;
            float totalAngle = fabs(ui->le_servoang->text().toFloat()) <0.1 ? ui->le_bkAngle->text().toFloat() : ui->le_servoang->text().toFloat();
            // 确保totalAngle是整数
            totalAngle = std::round(totalAngle);
            if(fabs(totalAngle) < 0.1){
                totalAngle = 0.0f;
                QMessageBox::information(this, tr("提示"), tr("转动角度为0，无法环缝识别"));
                return;
            }else if(static_cast<int>(totalAngle) % 10 != 0){
                QMessageBox::warning(this, tr("警告"), tr("转动角度必须是10的整数倍"));
                return;
            }
            const int maxRetries = 10;      // 每次识别最多重试次数
            const float angleStep = 10.0f;  // 步进角度

            // 初始化当前角度
            float currentStep = 0;

            // 创建工作线程执行步进式识别
            QThread* workingThread = new QThread(this);
            QObject* worker = new QObject;
            worker->moveToThread(workingThread);

            connect(workingThread, &QThread::started, worker, [=, &currentStep]() {
                // 保存初始角度
                float initialAngle = accumulatedAngle;
                try {
                    // 循环执行步进式识别
                    while (qAbs(currentStep) < qAbs(totalAngle)) {
                        if (!ChaseFlag) break; // 用户点击停止
                        // 1. 确保卡盘停止
                        QMetaObject::invokeMethod(this, "stopServo", Qt::BlockingQueuedConnection);
                        QThread::msleep(500); // 等待卡盘完全停止

                        // 等待工作坐标系更新完成
                        bool workFrameUpdated = false;
                        int maxWaitTime = 10000; // 最大等待时间5秒
                        int waitTime = 0;
                        const int checkInterval = 100; // 每100ms检查一次
                        float curAccumulatedAngle = accumulatedAngle;

                        // 临时连接信号以确认工作坐标系更新
                        QMetaObject::Connection conn0 = connect(robot, &Robot::armInstallFrameSet, [&](float angle) {
                            LOGDEBUG << QString("工作坐标系更新完成，角度: %1°").arg(angle);                    
                            workFrameUpdated = (fabs(angle - curAccumulatedAngle) <= 0.3f);
                        });

                        // 主动触发一次accumulated_Angle信号
                        float currentAccumulatedAngle = 0;
                        QMetaObject::invokeMethod(this, [&]() {
                            currentAccumulatedAngle = accumulatedAngle;
                            float roundedAngle = std::round(currentAccumulatedAngle);
                            emit accumulated_Angle(roundedAngle);
                        }, Qt::BlockingQueuedConnection);

                        // 等待工作坐标系更新完成或超时
                        while (!workFrameUpdated && waitTime < maxWaitTime) {
                            QThread::msleep(checkInterval);
                            waitTime += checkInterval;
                            // 每1000ms主动触发一次查询
                            if (waitTime % 1000 == 0) {
                                QMetaObject::invokeMethod(this, [&]() {
                                    float currentAngle = std::round(accumulatedAngle);
                                    emit accumulated_Angle(currentAngle);
                                    
                                    // 再次检查状态
                                    if (fabs(currentAngle - curAccumulatedAngle) <= 0.3f) {
                                        workFrameUpdated = true;
                                        LOGDEBUG << "工作坐标系更新完成（主动查询确认）";
                                    }
                                }, Qt::BlockingQueuedConnection);
                            }
                        }

                        disconnect(conn0); // 断开临时连接

                        // 检查是否成功更新
                        if (!workFrameUpdated) {
                            LOGDEBUG << "警告：工作坐标系更新超时！尝试最后的恢复措施";    // 尝试最后的恢复措施
                            QMetaObject::invokeMethod(this, [&]() {
                                // 强制重新初始化工作坐标系
                                float curAngle = std::round(accumulatedAngle);
                                emit accumulated_Angle(curAngle);
                            }, Qt::BlockingQueuedConnection);
                            
                            if (!workFrameUpdated) {
                                // 最终失败处理
                                QMetaObject::invokeMethod(this, "stopServo", Qt::BlockingQueuedConnection);
                                QMetaObject::invokeMethod(this, [this]() {
                                    ChaseFlag = false;
                                    ui->pb_saveRoute->setText("开始跟踪");
                                    QMessageBox::warning(nullptr, "警告", 
                                        "工作坐标系更新失败，请检查机械臂连接状态");
                                }, Qt::BlockingQueuedConnection);
                                LOGDEBUG << "警告：工作坐标系更新超时！识别失败";
                                break;
                            }
                        }
                        // 临时检查是否已转到目标角度
                        float curr = 0;
                        QMetaObject::invokeMethod(this, [&]() {
                            curr = accumulatedAngle;
                        }, Qt::BlockingQueuedConnection);

                        if (fabs(curr - initialAngle) >= fabs(totalAngle)) {
                            LOGDEBUG << QString("已达到目标角度，停止跟踪。累计角度: %1°, 目标角度: %2°")
                                .arg(curr - initialAngle).arg(totalAngle);

                            break; // 退出循环，停止跟踪
                        }

                        // 2. 执行roundImage直到识别成功
                        bool recognized = false;
                        int retryCount = 0;
                        // 连接识别成功信号到临时槽函数
                        bool recognitionSuccess = false;
                        QMetaObject::Connection conn = connect(this, &MainWindow::imageRecognitionSucceeded, [&]() {
                            recognitionSuccess = true;
                        });
                        while (!recognized && retryCount < maxRetries) {
                            if (!ChaseFlag) break;

                            // 创建一个临时标志来跟踪识别状态
                            bool tempRecognized = false;
                            recognitionSuccess = false;
                            QMetaObject::invokeMethod(this, [&]() {
                                // 这里我们通过检查roundImage是否有有效的处理结果来判断识别是否成功
                                // 由于roundImage没有返回值，我们需要通过其执行效果来判断
                                // 假设函数能正常执行到结束且生成了有效数据就是成功
                                rm_current_arm_state_t current_state;
                                int ret = rm_get_current_arm_state(robot->handle, &current_state);
                                if (ret == 0) {
                                    // 直接调用roundImage函数
                                    this->roundImage();
                                    // 简单判断：如果有pose数据被添加，则认为识别成功
                                    tempRecognized = recognitionSuccess;
                                }
                            }, Qt::BlockingQueuedConnection);

                            recognized = tempRecognized;

                            if (!recognized) {
                                retryCount++;
                                LOGDEBUG << QString("识别失败，重试第%1次").arg(retryCount);
                                QThread::msleep(1000);
                            }
                        }
                        disconnect(conn);

                        // 处理10次尝试都失败的情况
                        if (!recognized && retryCount >= maxRetries) {
                            LOGDEBUG << "警告：10次识别尝试均失败！";
                            // 获取当前显示的图像
                            QPixmap currentPixmap = ui->Imglabel->pixmap();
                            if (!currentPixmap.isNull()) {
                                // 获取当前机械臂位姿作为图片名（参考roundImage函数的命名方式）
                                rm_current_arm_state_t current_state;
                                int ret = rm_get_current_arm_state(robot->handle, &current_state);
                                if (ret == 0) {
                                    float x_base = current_state.pose.position.x;
                                    float y_base = current_state.pose.position.y;
                                    float z_base = current_state.pose.position.z;
                                    float Rx = current_state.pose.euler.rx;
                                    float Ry = current_state.pose.euler.ry;
                                    float Rz = current_state.pose.euler.rz;

                                    // 格式化位姿数据为字符串（与roundImage保持一致）
                                    QString pose = QString("%1,%2,%3,%4,%5,%6,").arg(x_base,0,'f',7).arg(y_base,0,'f',7).arg(z_base,0,'f',7).arg(Rx,0,'f',7).arg(Ry,0,'f',7).arg(Rz,0,'f',7);

                                    // 构造保存路径
                                    QString filePath = sourceFileDir + QString("\\img2\\%1.png").arg(pose);

                                    // 保存焊缝原图到img文件夹
                                    if (currentPixmap.save(filePath)) {
                                        LOGDEBUG << QString("焊缝原图已保存至：%1").arg(filePath);

                                        nlohmann::json currentPoseGroup = nlohmann::json::array();

                                        // 为LT、RT、RB、LB分别创建全0数据点，保持与roundImage相同的格式
                                        // 创建一个函数来生成占位数据点
                                        auto createPlaceholderPoint = [&](const std::string& label) {
                                            nlohmann::json point = nlohmann::json::array();
                                            point.push_back(0.0); // X
                                            point.push_back(0.0); // Y
                                            point.push_back(0.0); // Z
                                            point.push_back(Rx);  // Rx
                                            point.push_back(Ry);  // Ry
                                            point.push_back(Rz);  // Rz
                                            point.push_back(label); // 标签
                                            return point;
                                        };

                                        // 使用函数创建四个点位数据
                                        currentPoseGroup.push_back(createPlaceholderPoint("LT"));
                                        currentPoseGroup.push_back(createPlaceholderPoint("RT"));
                                        currentPoseGroup.push_back(createPlaceholderPoint("RB"));
                                        currentPoseGroup.push_back(createPlaceholderPoint("LB"));

                                        // 获取前一帧的相位差（如果有），否则设为π/2
                                        double phaseDiff = M_PI / 2.0; // 默认值设为π/2
                                        if (m_outputJson["pose"].size() > 0) {
                                            // 遍历前一帧查找相位差数据
                                            nlohmann::json &lastPoseGroup = m_outputJson["pose"].back();
                                            for (auto &item : lastPoseGroup) {
                                                if (item.is_array() && item.size() == 2 && item[1] == "phase_diff") {
                                                    phaseDiff = item[0];
                                                    break;
                                                }
                                            }
                                        }
                                        // 添加相位差
                                        nlohmann::json phaseDiffData = nlohmann::json::array();
                                        phaseDiffData.push_back(phaseDiff); // 使用前一帧的相位差或默认值π/2
                                        phaseDiffData.push_back("phase_diff"); // 添加标识字符串
                                        currentPoseGroup.push_back(phaseDiffData);

                                        // 添加到outputJson
                                        m_outputJson["pose"].push_back(currentPoseGroup);

                                        LOGDEBUG << "已创建全0数据帧，相位差：" << phaseDiff << "弧度";

                                        recognized = true;
                                    } else {
                                        LOGDEBUG << "保存焊缝原图失败";
                                    }
                                } else {
                                    LOGDEBUG << "获取机械臂位姿失败，无法生成正确的文件名";
                                    // 即使无法获取位姿，也显示提示信息
                                    QMetaObject::invokeMethod(this, [this, ret]() {
                                        QMessageBox::information(
                                            this,
                                            "通信问题",
                                            "请检查机械臂连接，错误码：" + QString::number(ret)
                                        );
                                        ChaseFlag = false;
                                        ui->pb_saveRoute->setText("开始跟踪");
                                    }, Qt::BlockingQueuedConnection);
                                    // 计算需要转回的总角度
                                    float totalReverseAngle = 0;
                                    QMetaObject::invokeMethod(this, [&]() {
                                        totalReverseAngle = accumulatedAngle - initialAngle;
                                    }, Qt::BlockingQueuedConnection);
                                    LOGDEBUG << QString("准备将卡盘转回原点，需要反转角度: %1°").arg(totalReverseAngle);

                                    bool servoStarted0 = false;
                                    QMetaObject::invokeMethod(this, [&]() {
                                        servoStarted0 = startServo(currentBkRate, -totalReverseAngle);
                                    }, Qt::BlockingQueuedConnection);
                                    if (servoStarted0) {
                                        // 等待卡盘转回到位
                                        int reverseTime = static_cast<int>(fabs(totalReverseAngle) / (currentBkRate * 360.0f) * 60.0f * 1000.0f) + 1000; // 添加1秒安全时间
                                        QEventLoop loop;
                                        QTimer::singleShot(reverseTime, &loop, &QEventLoop::quit);
                                        loop.exec();
                                        // 确保卡盘停止
                                        QMetaObject::invokeMethod(this, "stopServo", Qt::BlockingQueuedConnection);
                                    } else {
                                        QMessageBox::warning(this, "警告", "识别未完成，且启动卡盘反转失败，与卡盘通信出错");
                                    }
                                    break;
                                }
                            } else {
                                LOGDEBUG << "无法获取当前显示的图像";
                                // 即使无法获取图像，也显示提示信息
                                QMetaObject::invokeMethod(this, [this]() {
                                    QMessageBox::information(
                                        this,
                                        "图像保存失败",
                                        "终止识别，卡盘退回原点"
                                    );
                                    ChaseFlag = false;
                                    ui->pb_saveRoute->setText("开始跟踪");
                                }, Qt::BlockingQueuedConnection);
                                // 计算需要转回的总角度
                                float totalRevAngle = 0;
                                QMetaObject::invokeMethod(this, [&]() {
                                    totalRevAngle = accumulatedAngle - initialAngle;
                                }, Qt::BlockingQueuedConnection);
                                LOGDEBUG << QString("准备将卡盘转回原点，需要反转角度: %1°").arg(totalRevAngle);
                                bool servoStarted1 = false;
                                QMetaObject::invokeMethod(this, [&]() {
                                    servoStarted1 = startServo(currentBkRate, -totalRevAngle);
                                }, Qt::BlockingQueuedConnection);
                                if (servoStarted1) {
                                    // 等待卡盘转回到位
                                    int reverseTime = static_cast<int>(fabs(totalRevAngle) / (currentBkRate * 360.0f) * 60.0f * 1000.0f) + 1000; // 添加1秒安全时间
                                    QEventLoop loop;
                                    QTimer::singleShot(reverseTime, &loop, &QEventLoop::quit);
                                    loop.exec();
                                    // 确保卡盘停止
                                    QMetaObject::invokeMethod(this, "stopServo", Qt::BlockingQueuedConnection);
                                } else {
                                    QMessageBox::warning(this, "警告", "识别未完成，且启动卡盘反转失败，与卡盘通信出错，请手动设置卡盘复位");
                                }
                                break;
                            }
                        }

                        if (!ChaseFlag) break;

                        // 3. 转动卡盘10°
                        float stepToMove = angleStep * (totalAngle >= 0 ? 1 : -1);
                        currentStep += stepToMove;

                        // 确保不会超过总角度
                        if (qAbs(currentStep) > qAbs(totalAngle)) {
                            stepToMove = totalAngle - (currentStep - stepToMove);
                            currentStep = totalAngle;
                        }

                        float targetAfterMove = 0;
                        bool servoStarted2 = false;
                        // 检查是否已达到目标角度
                        float currAccumulatedAngle = 0;
                        QMetaObject::invokeMethod(this, [&]() {
                            currAccumulatedAngle = accumulatedAngle;
                        }, Qt::BlockingQueuedConnection);

                        if (fabs(currAccumulatedAngle - initialAngle) >= fabs(totalAngle)) {
                            LOGDEBUG << QString("已达到目标角度，停止跟踪。累计角度: %1°, 目标角度: %2°")
                                .arg(currAccumulatedAngle - initialAngle).arg(totalAngle);

                            break; // 退出循环，停止跟踪
                        }else{// 转动卡盘指定角度
                            QMetaObject::invokeMethod(this, [=, &targetAfterMove, &servoStarted2]() {
                                servoStarted2 = startServo(currentBkRate, stepToMove);
                                if (servoStarted2) {
                                    // 记录转动后的目标角度，用于后续验证
                                    targetAfterMove = X_angle_initial + stepToMove;
                                }
                            }, Qt::BlockingQueuedConnection);
                            // 检查startServo是否成功启动
                            if (!servoStarted2) {
                                QMetaObject::invokeMethod(this, [this]() {
                                    LOGDEBUG << "启动卡盘失败，终止跟踪流程";
                                    ChaseFlag = false;
                                    ui->pb_saveRoute->setText("开始跟踪");
                                }, Qt::BlockingQueuedConnection);
                                break; // 退出当前循环
                            }
                        }
                        
                        // 等待卡盘转动到位的改进版 - 结合理论时间和实际角度检测
                        int theoreticalMoveTime = static_cast<int>(abs(stepToMove) / (currentBkRate * 360.0f) * 60.0f * 1000.0f);
                        int maxWtTime = theoreticalMoveTime + 1000; // 添加最大等待时间作为安全保障
                        int elapsedTime = 0;
                        const int checkInterv = 100; // 每100ms检查一次

                        // 等待直到理论时间过去，并且角度也接近目标值
                        bool reachedAccuratePosition = false;
                        while (elapsedTime < maxWtTime) {
                            QThread::msleep(checkInterv);
                            elapsedTime += checkInterv;

                            // 检查是否已到达理论时间点
                            if (elapsedTime >= theoreticalMoveTime) {
                                // 检查实际角度是否已接近目标值
                                bool reachedTarget = false;
                                QMetaObject::invokeMethod(this, [&, targetAfterMove]() {
                                    // 判断角度是否已接近目标值（考虑容差）
                                    reachedTarget = fabs(accumulatedAngle - targetAfterMove) < 0.2f;
                                }, Qt::BlockingQueuedConnection);

                                if (reachedTarget) {
                                    reachedAccuratePosition = true;
                                    break;
                                }
                            }
                        }

                        // 添加警告日志
                        if (!reachedAccuratePosition) {
                            float finalAngle = 0;
                            QMetaObject::invokeMethod(this, [&]() {
                                finalAngle = accumulatedAngle;
                            }, Qt::BlockingQueuedConnection);
                            LOGDEBUG << QString("警告：卡盘转动未达到精确位置！目标角度: %1, 实际角度: %2, 误差: %3°")
                                .arg(targetAfterMove).arg(finalAngle).arg(fabs(finalAngle - targetAfterMove));
                        }
                    }
                } catch (const std::exception& e) {
                    LOGDEBUG << QString("发生异常: %1").arg(e.what());
                }

                // 完成后清理
                QMetaObject::invokeMethod(this, [=, &initialAngle]() {
                    // 转回原点逻辑
                    if (ChaseFlag) {  // 只有在正常完成跟踪的情况下才转回原点
                        // 计算需要转回的总角度
                        float totalReverseAngle = accumulatedAngle - initialAngle;
                        LOGDEBUG << QString("准备将卡盘转回原点，需要反转角度: %1°").arg(totalReverseAngle);
                        angleAutoUpdate = true;
                        bool servoStarted3 = startServo(currentBkRate, -totalReverseAngle);
                        if (servoStarted3) {
                            // 等待卡盘转回到位
                            int reverseTime = static_cast<int>(fabs(totalReverseAngle) / (currentBkRate * 360.0f) * 60.0f * 1000.0f) + 1000; // 添加1秒安全时间
                            QEventLoop loop;
                            QTimer::singleShot(reverseTime, &loop, &QEventLoop::quit);
                            loop.exec();
                            // 确保卡盘停止
                            // QMetaObject::invokeMethod(this, "stopServo", Qt::BlockingQueuedConnection);
                        } else {
                            LOGDEBUG << "启动卡盘反转失败，与卡盘通信出错";
                            QMessageBox::warning(this, "警告", "识别完毕，但是启动卡盘反转失败，与卡盘通信出错");
                        }
                    }

                    // 原有清理代码
                    workingThread->quit();
                    workingThread->wait();
                    worker->deleteLater();
                    workingThread->deleteLater();

                    // 确保卡盘停止
                    stopServo();
                }, Qt::QueuedConnection);
            });

            connect(workingThread, &QThread::finished, worker, &QObject::deleteLater);
            connect(workingThread, &QThread::finished, workingThread, &QThread::deleteLater);

            // 启动工作线程
            workingThread->start();
        }else{
            // 启动定时器，每 600 毫秒触发一次
            //straightImage();
            Imgtimer->start(3000);
        }
    }else{
        ui->pb_saveRoute->setText("开始跟踪");
        // emit sendTimeroff();
        // QByteArray cc = "(3,0)";
        // Lasersocket->write(cc);
        // LOGDEBUG << "数据发送成功，内容:" << cc;
        ChaseFlag = false;
        firstFrameRecorded = false;
        Imgtimer->stop();
        angleAutoUpdate = true;
        //ImgTimer2->stop();
        // rm_change_work_frame(robot->handle, "World");

        // 保存JSON到文件
        if(m_isRecording) {
            QFile jsonFile(m_jsonFilePath);
            if (jsonFile.open(QIODevice::WriteOnly | QIODevice::Truncate)) {
                jsonFile.resize(0); // 显式清空文件内容
                QTextStream out(&jsonFile);
                out << QString::fromStdString(m_outputJson.dump(4)) << Qt::endl;
                jsonFile.close();
                LOGDEBUG << "轨迹文件已保存：" << m_jsonFilePath;
                m_outputJson.clear();

                // QString sourceFilePath = __FILE__;
                // QFileInfo fileInfo(sourceFilePath);
                // QString sourceFileDir = fileInfo.absolutePath();

                QString img2FolderPath = sourceFileDir + "\\img2";
                QDir img2Dir(img2FolderPath);

                // 2. 检查文件夹是否存在
                if (!img2Dir.exists()) {
                    LOGDEBUG << "错误：img2文件夹不存在，路径:" << img2FolderPath;
                    QMessageBox::critical(nullptr, "初始化失败", "img2文件夹不存在:\n" + img2FolderPath);
                    return;
                }

                // 3. 设置文件过滤规则（仅文件、非符号链接、可读）
                img2Dir.setFilter(QDir::Files | QDir::NoSymLinks | QDir::Readable);

                // 4. 图像格式过滤
                QStringList filters;
                filters << "*.png" << "*.jpg" << "*.jpeg" << "*.bmp" << "*.gif" << "*.tiff" << "*.svg";
                img2Dir.setNameFilters(filters);

                // 5. 获取文件列表（按名称）
                foreach (const QString& fileName, img2Dir.entryList(filters, img2Dir.filter(), QDir::Time | QDir::Reversed)) {
                    m_img2InitialOrder.append(img2Dir.filePath(fileName)); // 转换为绝对路径
                }
                img2ImageList = m_img2InitialOrder;


            } else {
                LOGDEBUG << "无法打开轨迹文件：" << m_jsonFilePath;
            }
        }
    }
}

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

//读取运行
void MainWindow::on_pb_run_clicked()
{
    if(!ui->cb_round->isChecked()){
        on_pb_clearBk_clicked();
    }

    if(mymodbus->My_client->state() == QModbusDevice::UnconnectedState && connectFlag == true)
    {
        QString ip = ui->le_IP->text();
        int port = ui->le_PORT->text().toInt();
        mymodbus->connectToModbus(ip, port);
        LOGDEBUG<<"ip: "<<ip<<"port: "<<port<<"断开重连";
    }

    ifRun = true;
    robot->ifReady = false;
    QString route = ui->le_savename->text();
    QString filePath = rootPath2 + "\\" + route + ".json";
    QFile file(filePath);

    if (!file.open(QIODevice::ReadOnly | QIODevice::Text)) {
        LOGDEBUG << "无法打开文件：" << filePath;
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

    // 读取第一个点
    if (poseArray.isEmpty()) {
        LOGDEBUG << "JSON 文件中没有位姿数据";
        return;
    }

    QJsonArray firstPoint = poseArray[0].toArray();
    if (firstPoint.size() != 6) {
        LOGDEBUG << "位姿数据格式错误";
        return;
    }

    // 发送第一个点
    int point_num = poseArray.size();
    float t = timeCount();
    LOGDEBUG <<"time:"<<t;
    //robot->gap = distance / (0.25 * (ui->sld_speed->value()/100));

    // if (robot->gap == 0){
    //     robot->gap = 200;
    // }
    //LOGDEBUG <<"gap:"<<robot->gap;

    rm_pose_t firstPose;
    firstPose.position.x = firstPoint[0].toDouble();
    firstPose.position.y = firstPoint[1].toDouble();
    firstPose.position.z = firstPoint[2].toDouble();
    firstPose.euler.rx = firstPoint[3].toDouble();
    firstPose.euler.ry = firstPoint[4].toDouble();
    firstPose.euler.rz = firstPoint[5].toDouble();

    emit sendBotDataToClient(firstPose);
    this->startPose = firstPose;
    if(ui->cb_step->isChecked()){
        step_rx =(temp_rx-firstPose.euler.rx)/point_num;
        step_ry =(temp_ry-firstPose.euler.ry)/point_num;
        step_rz =(temp_rz-firstPose.euler.rz)/point_num;
        ui->robotsend->appendPlainText(QString("第一个点Rx=%1,Ry=%2,Rz=%3").arg(firstPose.euler.rx).arg(firstPose.euler.ry).arg(firstPose.euler.rz));
        ui->robotsend->appendPlainText(QString("点集个数：%1").arg(point_num));
        ui->robotsend->appendPlainText(QString("已保存步长Rx=%1,Ry=%2,Rz=%3").arg(step_rx).arg(step_ry).arg(step_rz));
    }else{
        step_rx =0;
        step_ry =0;
        step_rz =0;
    }


    // 等待 10s
    QTimer::singleShot(20000, this, [this, poseArray, t]() {
        // 如需恢复卡盘带动固定机械臂，恢复下面代码
        // if((fabs(ui->le_servoang->text().toFloat())
        //      +fabs(ui->le_bkAngle->text().toFloat())) != 0){
        //     servoEngine();


        // }
        if (ifGo ){    // 将后续点存储到成员变量中
            this->poseArray = poseArray; // 从第二个点开始
            this->currentPoseIndex = 1;

            //connect(robot, &Robot::poseChecked, this, &MainWindow::onPoseChecked);
            sendNextPose();

            //若设置有非零值，旋转卡盘
            QTimer::singleShot(static_cast<int>(t+20), this, [this](){
                ifRun = false;
            });
        }
    });

}


void MainWindow::sendNextPose()
{
    if (currentPoseIndex >= poseArray.size()) {
        LOGDEBUG << "所有位姿数据已发送完毕";
        if (ui->le_inputA->text().toInt() > 2){
            LOGDEBUG << "开始监控运动停止";
            if(ui->cb_autoStopWeld->isChecked()){
                if (!UDPCheck->isActive()) {
                    UDPCheck->start(1000);
                }
            }

        }
        //disconnect(robot, &Robot::poseChecked, this, &MainWindow::onPoseChecked);
        return;
    }

    // 等待 poseCheck 为 true
    if(currentPoseIndex < poseArray.size() && ifGo){
        QJsonArray point = poseArray[currentPoseIndex].toArray();
        if (point.size() != 6) {
            LOGDEBUG << "位姿数据格式错误";
            return;
        }

        rm_pose_t pose;
        pose.position.x = point[0].toDouble();
        pose.position.y = point[1].toDouble();
        pose.position.z = point[2].toDouble();
        pose.euler.rx = point[3].toDouble()+step_rx*currentPoseIndex;
        pose.euler.ry = point[4].toDouble()+step_ry*currentPoseIndex;
        pose.euler.rz = point[5].toDouble()+step_rz*currentPoseIndex;


        currentPoseIndex++;
        // 发送当前点
        emit sendBotDataToClient(pose);
        int inputA = ui->le_inputA->text().toInt();
        int corrV = ui->le_corrV->text().toInt();

        if(inputA >= 30){
           ACUnify_exe(inputA, corrV);
        }

        LOGDEBUG << "ui->sld_robotV->value():"<<ui->sld_robotV->value();
        LOGDEBUG <<"gap:"<<robot->gap;
        if (currentPoseIndex < poseArray.size()) {
            LOGDEBUG << "位姿数据"<<poseArray.size()<<"已发送"<<currentPoseIndex;
            QTimer::singleShot(robot->gap, this, &MainWindow::sendNextPose);
        } else {
            LOGDEBUG << "所有位姿数据已发送完毕";
            if(ui->cb_autoStopWeld->isChecked()){
                if (ui->le_inputA->text().toInt() > 2){
                    LOGDEBUG << "开始监控运动停止";
                    if (!UDPCheck->isActive()) {
                        UDPCheck->start(1000);
                    }
                }
            }
            //onAllPosesSent();
            // robot->trajectory_connect = 0;
        }
    }
}


void MainWindow::onPoseChecked()
{
    if(ifGo){
        sendNextPose();
    }
}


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

// void MainWindow::on_pb_record_clicked()
// {
//     ifRecord = !ifRecord;

//     ifRecord_Reverse();

// }


void MainWindow::on_pb_getwave_clicked()
{
    // if(ui->cb_round->isChecked() && !roundUp && !roundLft && !roundRgt && !roundDown ){
    //     QMessageBox::warning(this, "环缝", "环缝必须选择区域");
    //     return;
    // }
    float t = timeCount();
    routeNum = ui->sb_routeNum->value();
    QString route = QString::number(routeNum);
    QString filePath = rootPath2 + "\\" + route +".json";
    ui->le_savename->setText(route);
    QFile file(filePath);
    if(!ui->cb_round->isChecked()){
        if(file.open(QIODevice::ReadWrite | QIODevice::Text)){
            // 清空文件内容
            file.resize(0);
            file.close();
            LOGDEBUG << "成功创建/清空文件" << filePath;
        }else{
            LOGDEBUG << "无法打开文件" << filePath << ", 错误: " << file.errorString();
        }
    }

    // QProcess *process = new QProcess(this);
    // QString pythonScriptPath = rootPath + "\\" + "GetWavePoint.py"; // 替换为你的 Python 脚本路径
    // process->start("python", QStringList() << pythonScriptPath);
    // process->waitForFinished(-1); // 等待脚本执行完成
    double vertical_fill_ratio = 0;
    // 执行 GetWavePoint_exe/main.py
    QString mainPyPath = rootPath1 + "\\main.py";
    QStringList arguments;
    if(ui->cb_bottom->isChecked()) vertical_fill_ratio = 0.0;
    if(ui->cb_sbottom->isChecked()) vertical_fill_ratio = 0.08;
    if(ui->cb_premid->isChecked()) vertical_fill_ratio = 0.3;
    if(ui->cb_mid->isChecked()) vertical_fill_ratio = 0.6;
    if(ui->cb_cover->isChecked()) vertical_fill_ratio = 0.9;
    arguments << mainPyPath;
    arguments << QString::number(vertical_fill_ratio);

    // 根据复选框状态设置调整方向
    QString adjustDir = "none";
    if(ui->cb_lftline->isChecked()){
        adjustDir = "left";
    } else if(ui->cb_rgtline->isChecked()){
        adjustDir = "right";
    }else if(ui->cb_midline->isChecked()){
        adjustDir = "none";
    }
    arguments << adjustDir;

    QString waveMethod = "sine";
    if(ui->cb_sine->isChecked()){
        waveMethod = "sine";
    } else if(ui->cb_zigzag->isChecked()){
        waveMethod = "zigzag";
    }
    arguments << waveMethod;

    QString side = "midstrait";
    if(ui->cb_lftstrait->isChecked()){
        side = "lftstrait";
    }else if(ui->cb_rgtstrait->isChecked()){
        side = "rgtstrait";
    }else if(ui->cb_midstrait->isChecked()){
        side = "midstrait";
    }else if(ui->cb_round->isChecked()){
        side = "round";
    }
    arguments << side;

    arguments << route;

    QString pipe = "";
    if(ui->cb_DN200->isChecked()){
        pipe = "219";
    }else if(ui->cb_DN300->isChecked()){
        pipe = "316";
    }else if(ui->cb_DN400->isChecked()){
        pipe = "426";
    }
    if(pipe.isEmpty()){
        QMessageBox::warning(this, "错误", "请选择管径");
        return;
    }
    arguments << pipe;

    double servoRate = ui->le_servov->text().toDouble() < 0.001  ? ui->le_bkRate->text().toDouble() : ui->le_servov->text().toDouble();
    servoRate = std::round(servoRate * 10.0f) / 10.0f;
    QString servoV = QString::number(servoRate);
    arguments << servoV;

    //float first_diff_angle = firstFrameRecorded * 180.0 / M_PI;
    float bkangle = fmodf(accumulatedAngle + ServoStartangle , 360.0f);
    if (bkangle < 0) {
        bkangle += 360.0f;
    }
    QString accumulated_Angle = QString::number(bkangle);
    arguments << accumulated_Angle;

    int percentageV = ui->sld_robotV->value();
    robot->setVolumn(percentageV);
    double robotV = maxv * 1000.0 * percentageV * 0.01;
    QString robotvolume = QString::number(robotV);
    arguments << robotvolume;

    float totalAngle = fabs(ui->le_servoang->text().toDouble()) <0.1 ? ui->le_bkAngle->text().toDouble() : ui->le_servoang->text().toDouble();
    if(fabs(totalAngle) > 0.001){
        QString targetAngle = QString::number(totalAngle);
        arguments << targetAngle;
    }


    // QString roundwave = "8";
    // if(roundUp){
    //     roundwave = "s";
    // }else if(roundLft){
    //     side = "lrl";
    // }else if(roundDown){
    //     side = "8";
    // }else if(roundRgt){
    //     side = "rlr";
    // }
    // arguments << roundwave;

    QProcess *mainPyProcess = new QProcess(this);
    mainPyProcess->start("python", arguments);
}


void MainWindow::on_pb_stoprun_clicked()
{
    ifGo = !ifGo;
}


void MainWindow::on_pb_RShow_clicked()
{

    //连接所有设备
    QTimer::singleShot(0, this, [this]() {
        on_pb_co_armlaser_clicked();
        QTimer::singleShot(50, this, [this]() {
            on_pb_bkconnect_clicked();
            on_pb_connect_clicked();
        });
    });
    ui->le_bkRate->setText("0.5");
    ui->le_bkAngle->setText("-90");
    robot->setVolumn(10);//避免初始未设置速度
    //环缝扫描文件地址
    ui->le_savename->setText("ScanPoint0");

    //打开摄像
    on_btn_start_get_img_clicked();

    //打开激光
    QByteArray ba = "(1,1)";
    Lasersocket->write(ba);
    LaserFlag = true;
    ui->lasertrans->appendPlainText("关闭激光");

    double t1 = timeCount();
    QTimer::singleShot(2000, this, [&t1, this](){
        on_pb_run_clicked();

        QTimer::singleShot(static_cast<int>(t1+500), this, [&t1, this](){
            int ret = rm_movel(robot->handle, origin, 20, 0, 0, 0);
            if(ret){
                LOGDEBUG<<QString("错误码%1").arg(ret);
                LOGDEBUG<<"机械臂运动执行出错：origin";
            }
            QTimer::singleShot(40000, this, [&t1, this](){
                servoReverse();
            });

        });
    });
}


void MainWindow::on_pushButton_clicked()
{
    //连接所有设备
    QTimer::singleShot(0, this, [this]() {
        on_pb_co_armlaser_clicked();
        QTimer::singleShot(50, this, [this]() {
            on_pb_bkconnect_clicked();
            on_pb_connect_clicked();
        });
    });
    ui->le_bkRate->setText("0.5");
    ui->le_bkAngle->setText("-60");
    servoEngine();
    int rv = ui->v_Rwave->text().toInt();
    int i = 0;
    rm_movel(robot->handle, R00, rv, 0, 0, 0);
    QTimer::singleShot(28000, this, [this](){
        servoReverse();
    });

}


void MainWindow::Cycle()
{
    int j = 0;
    rm_movel(robot->handle, R00, 20, 0, 0, 0);
    servoEngine();

    QTimer::singleShot(35000, this, [this](){
        servoReverse();
        QTimer::singleShot(35000, this, [this](){
            stopServo();
        });
    });

}


void MainWindow::on_pb_back_clicked()
{
    //连接所有设备
    QTimer::singleShot(0, this, [this]() {
        on_pb_co_armlaser_clicked();
        QTimer::singleShot(50, this, [this]() {
            on_pb_bkconnect_clicked();
            on_pb_connect_clicked();
        });
    });

    // 获取并保存当前机械臂位姿到origin.JSON文件的第一行
    saveCurrentPoseToOrigin();

    int ret = rm_movel(robot->handle, origin, 20, 0, 0, 0);
    if(ret){
        LOGDEBUG<<QString("错误码%1").arg(ret);
        LOGDEBUG<<"机械臂运动执行出错：origin";
    }
}


void MainWindow::on_pb_cycle50_clicked()
{
    //连接所有设备
    QTimer::singleShot(0, this, [this]() {
        on_pb_co_armlaser_clicked();
        QTimer::singleShot(50, this, [this]() {
            on_pb_bkconnect_clicked();
            on_pb_connect_clicked();
        });
    });
    ui->le_bkRate->setText("0.5");
    ui->le_bkAngle->setText("-90");

    Cycle();
    QTimer::singleShot(135000, this, [this](){
        on_pb_cycle50_clicked();
    });
}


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


// 删除当前全部位姿按钮槽函数
void MainWindow::on_pb_saveCurrentPose_clicked()
{
    QString filePath2 = rootPath1 + "\\current.json";
    QFile file2(filePath2);
    if (file2.open(QIODevice::WriteOnly | QIODevice::Truncate)) {
        file2.resize(0);
        file2.close();
    }
}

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


/***
 * 图像处理模块 *
 ***/
std::vector<cv::Point> MainWindow::extractSkeletonPoints(const cv::Mat& skeleton)
// 定义一个函数 extractSkeletonPoints，用于从骨架图像中提取骨架点
{
    std::vector<cv::Point> skeletonPoints;
    // 定义一个向量 skeletonPoints，用于存储骨架点

    int approxPoints = skeleton.rows * skeleton.cols * 0.05;
    // 计算预估的骨架点数，约为图像像素总数的 5%
    skeletonPoints.reserve(approxPoints > 1000 ? approxPoints : 1000);
    // 为向量预留空间，避免频繁的内存分配

    for (int y = 0; y < skeleton.rows; y++) {
        // 遍历图像的每一行
        const uchar* rowPtr = skeleton.ptr<uchar>(y);
        // 获取当前行的指针

        for (int x = 0; x < skeleton.cols; x++) {
            // 遍历图像的每一列
            if (rowPtr[x] == 255) {
                // 如果当前像素值为 255（白色），表示该点是骨架点
                skeletonPoints.emplace_back(x, y);
                // 将该点添加到向量中
            }
        }
    }

    // 按X轴坐标从小到大排序
    std::sort(skeletonPoints.begin(), skeletonPoints.end(), [](const cv::Point& a, const cv::Point& b) {
        return a.x < b.x; // 按x坐标升序排列
    });

    return skeletonPoints;
    // 返回存储骨架点的向量
}

void MainWindow::calculateYCentroids(Mat& img, int threshold) {
    //对一张图像各列检查，确定各列是否有白色像素，若有仅将该列白色像素重心位置设为白色，完成图像骨骼化
    //threshold滤掉了过粗的列，是去除曝光的一种方式
    CV_Assert(img.channels() == 1 && img.type() == CV_8UC1); // 确保是单通道二值图

    Mat output = Mat::zeros(img.size(), CV_8UC1); // 创建全黑输出图像

    for (int x = 0; x < img.cols; ++x) {
        float sum_y = 0.0f;
        int count = 0;
        int y_min = img.rows; // 初始化最小值为最大可能y
        int y_max = 0;        // 初始化最大值为最小可能y

        // 遍历当前列x的所有y值，统计非零点并记录y的范围
        for (int y = 0; y < img.rows; ++y) {
            if (img.at<uchar>(y, x) > 0) {
                sum_y += y;
                count++;
                if (y < y_min) y_min = y; // 更新最小值
                if (y > y_max) y_max = y; // 更新最大值
            }
        }

        // 判断是否计算重心：非零点存在且y范围不超过阈值
        if (count > 0 && (y_max - y_min) <= threshold) {
            int y_center = static_cast<int>(sum_y / count);
            output.at<uchar>(y_center, x) = 255; // 重心设为白点
        }
    }

    img = output; // 将结果覆盖到原图
}

vector<cv::Point> MainWindow::frosac_preprocess(Mat original, QString originalFileName)
{
    // 定义一个函数 frosac_preprocess，用于对输入图像进行预处理
    // 转换为灰度图像
    Mat grayImg;
    // 定义一个矩阵 grayImg，用于存储灰度图像
    cvtColor(original, grayImg, COLOR_BGR2GRAY);
    // 将输入图像转换为灰度图像

    // 步骤2: 图像增强处理 (替代中值滤波)
    Mat adjusted;
    grayImg.convertTo(adjusted, CV_32F, 1.0/255.0);  // 转为浮点型[0,1]

    // 2.1 降低阴影 (伽马校正)
    float gamma = 6;
    cv::pow(adjusted, gamma, adjusted);

    // 2.2 提高对比度 (线性拉伸)
    double minVal, maxVal;
    cv::minMaxLoc(adjusted, &minVal, &maxVal);
    adjusted =18* (adjusted - minVal) / (maxVal - minVal);

    // 2.3 改变亮度
    float brightnessFactor = 3;
    adjusted = adjusted * brightnessFactor;

    // 2.4 突出显示 (非锐化掩蔽)
    Mat blurred;
    cv::GaussianBlur(adjusted, blurred, cv::Size(0, 0), 3);  // sigma=3
    Mat unsharpMask = adjusted - blurred;
    Mat highlighted = adjusted + unsharpMask * 36;

    // 裁剪到[0,1]范围并转回8UC1
    cv::Mat result = cv::Mat::zeros(highlighted.size(), CV_32F);
    result = cv::max(0.0f, cv::min(1.0f, highlighted));
    result.convertTo(result, CV_8U, 255);

    // 添加自适应阈值处理抑制反光
    Mat binaryImg;
    cv::adaptiveThreshold(result, binaryImg, 255, cv::ADAPTIVE_THRESH_GAUSSIAN_C, cv::THRESH_BINARY_INV, 21, 5);
    // 区域掩模 (消除干扰区域)
    binaryImg(cv::Rect(0, 0, 90, 80)).setTo(0);
    //binaryImg(cv::Rect(405, 0, 295, 340)).setTo(0);
    binaryImg(cv::Rect(405, 0, 400, 360)).setTo(0);

    // 形态学闭运算修复断裂
    Mat kernel = cv::getStructuringElement(cv::MORPH_ELLIPSE, cv::Size(5,5));
    cv::morphologyEx(binaryImg, binaryImg, cv::MORPH_CLOSE, kernel);

    // 骨架提取
    Mat skeleton = binaryImg.clone();
    // 复制二值图像到 skeleton 中，用于骨架提取，同时去除曝光
    calculateYCentroids(skeleton, 30);

    // QString sourceFilePath = __FILE__;
    // QFileInfo fileInfo(sourceFilePath);
    // QString sourceFileDir = fileInfo.absolutePath();
    QString outputDir = sourceFileDir + QString("\\preprocess_img\\%1").arg(originalFileName);
    QDir dir;
    if (!dir.mkpath(outputDir)) {
        qDebug() << "Failed to create directory:" << outputDir;
    }

    // 将灰度图像保存到指定目录
    imwrite((outputDir + "/gray_image.png").toStdString(), grayImg);
    // 将滤波后的图像保存到指定目录
    //imwrite((outputDir + "/filtered_image.png").toStdString(), filteredImg);
    // 将二值图像保存到指定目录
    imwrite((outputDir + "/binary_image.png").toStdString(), binaryImg);
    // 将开运算后的图像保存到指定目录
    //imwrite((outputDir + "/opened_image.png").toStdString(), openedImg);
    // 将骨架图像保存到指定目录
    imwrite((outputDir + "/skeleton_image.png").toStdString(), skeleton);
    vector<cv::Point> D = extractSkeletonPoints(skeleton);
    vector<float> angleChanges;
    for (int i = 0; i < 5; ++i) {
        angleChanges.push_back(0.0f);
    }
    for (size_t i = 5; i < D.size()-5; ++i) {  // 5点间隔
        cv::Point2f v1 = D[i] - D[i-5];
        cv::Point2f v2 = D[i+5] - D[i];
        float angle = acos(v1.dot(v2)/(norm(v1)*norm(v2)+1e-6));
        angleChanges.push_back(fabs(angle));
    }
    for (int i = 0; i < 5; ++i) {
        angleChanges.push_back(0.0f);
    }
    generateAngleChart(angleChanges, outputDir, "angle_chart.png");
    // 从骨架图像中提取骨架点(单像素宽度)，并存储在向量 D 中
    return D;
    // 返回存储骨架点的向量
}

bool MainWindow::fitLineWithLeastSquares(const std::vector<cv::Point>& points, double& a, double& b, double& c)
{
    // 定义一个函数 fitLineWithLeastSquares，用于使用最小二乘法拟合直线
    if (points.size() < 2) return false;
    // 如果点数少于 2，无法拟合直线，返回 false

    cv::Vec4f line;
    // 定义一个四维向量 line，用于存储拟合直线的参数，收敛阈值0.01
    cv::fitLine(points, line, cv::DIST_L2, 0, 0.01, 0.01);
    // 使用最小二乘法拟合直线，返回直线的参数

    // line[0],line[1] 是方向向量，line[2],line[3] 是直线上一点
    a = line[1];  // 法向量的 x 分量
    // 将直线的法向量的 x 分量赋值给 a
    b = -line[0]; // 法向量的 y 分量
    // 将直线的法向量的 y 分量赋值给 b
    c = -(a * line[2] + b * line[3]);
    // 计算直线方程中的常数项 c

    return true;
    // 返回 true，表示拟合成功
}

bool MainWindow::fitQuadraticCurve(const std::vector<cv::Point>& points, cv::Vec3f& curve)
{
    if (points.size() < 3) return false;

    int n = points.size();
    cv::Mat A(n, 3, CV_64F);
    cv::Mat B(n, 1, CV_64F);

    for (int i = 0; i < n; ++i)
    {
        double x = points[i].x;
        A.at<double>(i, 0) = x * x;  // x²
        A.at<double>(i, 1) = x;     // x
        A.at<double>(i, 2) = 1;     // 常数项
        B.at<double>(i, 0) = points[i].y;
    }

    cv::Mat X;
    cv::solve(A, B, X, cv::DECOMP_SVD);  // 使用SVD分解求解超定方程组

    curve[0] = static_cast<float>(X.at<double>(0, 0));  // a系数
    curve[1] = static_cast<float>(X.at<double>(1, 0));  // b系数
    curve[2] = static_cast<float>(X.at<double>(2, 0));  // c系数

    return true;
}

std::vector<cv::Point> MainWindow::selectTwoRandomPoints(const std::vector<cv::Point>& D) {
    // 定义一个函数 selectTwoRandomPoints，用于从向量 D 中随机选择两个不同的点
    std::vector<cv::Point> selectedPoints;
    // 定义一个向量 selectedPoints，用于存储随机选择的两个点

    if (D.size() < 2) {
        return selectedPoints; // 返回空 vector（点数不足）
        // 如果点数少于 2，返回空向量
    }

    // 使用 C++11 随机数引擎
    std::random_device rd;  // 随机设备种子
    // 创建一个随机设备，用于生成随机数种子
    std::mt19937 gen(rd()); // Mersenne Twister 随机数生成器
    // 创建一个 Mersenne Twister 随机数生成器，使用随机设备的种子
    std::uniform_int_distribution<> dist(0, D.size() - 1); // 均匀分布
    // 创建一个均匀分布，范围从 0 到 D.size() - 1

    // 随机选取第一个点
    int idx1 = dist(gen);
    // 生成一个随机索引，从向量 D 中选择第一个点
    selectedPoints.push_back(D[idx1]);
    // 将第一个点添加到向量 selectedPoints 中

    // 确保第二个点与第一个点不同
    int idx2;
    do {
        idx2 = dist(gen);
    } while (idx2 == idx1); // 避免重复选取同一个点
    // 生成一个随机索引，直到该索引与第一个点的索引不同
    selectedPoints.push_back(D[idx2]);
    // 将第二个点添加到向量 selectedPoints 中
    return selectedPoints;
    // 返回存储随机选择的两个点的向量
}

vector<cv::Point> MainWindow::selectThreeRandomPoints(const std::vector<cv::Point>& points)
{
    std::vector<cv::Point> selectedPoints;
    if (points.size() < 3) return selectedPoints; // 二次曲线需要至少3个点

    std::random_device rd;
    std::mt19937 gen(rd());
    std::uniform_int_distribution<> dist(0, points.size() - 1);

    // 选择第一个点（无需检查重复）
    int idx1 = dist(gen);
    selectedPoints.push_back(points[idx1]);

    // 选择第二个点（检查索引和坐标重复）
    int idx2;
    cv::Point p2;
    do {
        idx2 = dist(gen);
        p2 = points[idx2];
    } while (idx2 == idx1 || std::find(selectedPoints.begin(), selectedPoints.end(), p2) != selectedPoints.end());
    selectedPoints.push_back(p2);

    // 选择第三个点（检查索引和坐标重复）
    int idx3;
    cv::Point p3;
    do {
        idx3 = dist(gen);
        p3 = points[idx3];
    } while (idx3 == idx1 || idx3 == idx2 || std::find(selectedPoints.begin(), selectedPoints.end(), p3) != selectedPoints.end());
    selectedPoints.push_back(p3);

    return selectedPoints;
}

vector<cv::Point> MainWindow::selectFourRandomPoints(const std::vector<cv::Point>& points)
{
    std::vector<cv::Point> selectedPoints;
    if (points.size() < 4) return selectedPoints;

    std::random_device rd;
    std::mt19937 gen(rd());
    std::uniform_int_distribution<> dist(0, points.size() - 1);

    // 选择第一个点
    int idx1 = dist(gen);
    selectedPoints.push_back(points[idx1]);

    // 选择第二个点
    int idx2;
    cv::Point p2;
    do {
        idx2 = dist(gen);
        p2 = points[idx2];
    } while (idx2 == idx1 || std::find(selectedPoints.begin(), selectedPoints.end(), p2) != selectedPoints.end());
    selectedPoints.push_back(p2);

    // 选择第三个点
    int idx3;
    cv::Point p3;
    do {
        idx3 = dist(gen);
        p3 = points[idx3];
    } while (idx3 == idx1 || idx3 == idx2 || std::find(selectedPoints.begin(), selectedPoints.end(), p3) != selectedPoints.end());
    selectedPoints.push_back(p3);

    // 选择第四个点
    int idx4;
    cv::Point p4;
    do {
        idx4 = dist(gen);
        p4 = points[idx4];
    } while (idx4 == idx1 || idx4 == idx2 || idx4 == idx3 || std::find(selectedPoints.begin(), selectedPoints.end(), p4) != selectedPoints.end());
    selectedPoints.push_back(p4);

    return selectedPoints;
}

bool MainWindow::update_D_(vector<cv::Point>& D, vector<cv::Point>& D_, vector<cv::Point>& D_next, MainWindow::Line line_temp, float& t)
{
    vector<cv::Point> Dtemp;
    vector<cv::Point> D_temp;
    for (Point point : D)
    {
        float distance;
        if (line_temp.is_curve) {
            float y_pred;
            if (line_temp.curve_degree == 3) {
                // 三次曲线距离计算: |y - (ax³ + bx² + cx + d)|
                y_pred = line_temp.a * point.x * point.x * point.x +
                         line_temp.b * point.x * point.x +
                         line_temp.c * point.x +
                         line_temp.d;
            } else {
                // 二次曲线距离计算: |y - (ax² + bx + c)|
                y_pred = line_temp.a * point.x * point.x + line_temp.b * point.x + line_temp.c;
            }
            distance = abs(point.y - y_pred);
        } else {
            // 直线距离计算: |ax + by + c| / √(a² + b²)
            distance = abs(line_temp.a * point.x + line_temp.b * point.y + line_temp.c) /
                       sqrt(line_temp.a * line_temp.a + line_temp.b * line_temp.b);
        }

        if (distance < t) {
            D_temp.emplace_back(point);
        } else {
            Dtemp.emplace_back(point);
        }
    }

    if (D_temp.size() > D_.size()) {
        D_next.swap(Dtemp);
        D_.swap(D_temp);
        return true;
    }
    return false;
}

void MainWindow::calculateAverageX(const std::vector<cv::Point>& D_, vector<int>& x_min) {
    // 定义一个函数 calculateAverageX，用于计算点集 D_ 中最小的 x 坐标
    int min_x = INT_MAX;
    // 定义一个变量 min_x，初始化为整型最大值
    for (const auto& point : D_) {
        // 遍历点集 D_ 中的每个点
        min_x = min(min_x, point.x);
        // 更新最小的 x 坐标
    }
    x_min.emplace_back(min_x);
    // 将最小的 x 坐标添加到向量 x_min 中
    return;
    // 返回
}

int MainWindow::detectCorPoints(const vector<cv::Point>& points)
{
    vector<int> cornerIndices;
    if (points.size() < 10) return cornerIndices.size()/2;

    vector<float> angleChanges;
    for (int i = 0; i < 2; ++i) {
        angleChanges.push_back(0.0f);
    }
    for (size_t i = 2; i < points.size()-2; ++i) {  // 5点间隔
        cv::Point2f v1 = points[i] - points[i-2];
        cv::Point2f v2 = points[i+2] - points[i];
        float angle = acos(v1.dot(v2)/(norm(v1)*norm(v2)+1e-6));
        angleChanges.push_back(fabs(angle));
    }
    for (int i = 0; i < 2; ++i) {
        angleChanges.push_back(0.0f);
    }

    // 自适应阈值计算
    float mean = accumulate(angleChanges.begin(), angleChanges.end(), 0.0f)/angleChanges.size();
    float stddev = sqrt(accumulate(angleChanges.begin(), angleChanges.end(), 0.0f,
        [mean](float acc, float val) { return acc + pow(val - mean, 2); })/angleChanges.size());
    float threshold = mean + 2 * stddev;
    // 获取候选拐点
    vector<pair<int, float>> candidates;
    for (size_t i = 0; i < angleChanges.size(); ++i) {
        if (angleChanges[i] > threshold) {
            candidates.emplace_back(i, angleChanges[i]); // 还原索引
        }
    }

    // 非极大值抑制
    sort(candidates.begin(), candidates.end(), [](const auto& a, const auto& b) { return a.second > b.second; });
    int selected = candidates[0].first;

    return selected;
}

vector<cv::Point> MainWindow::removeDiscontinuousOutliers(const vector<cv::Point>& points, int min_segment_size,  int boundary_threshold, bool isVertical) {
    if (points.size() <= min_segment_size) return points;

    // 保存原始索引，用于恢复顺序
    vector<pair<cv::Point, int>> points_with_index;
    for (int i = 0; i < points.size(); ++i) {
        points_with_index.emplace_back(points[i], i);
    }

    // 根据方向参数排序点集（垂直方向按y坐标）
    sort(points_with_index.begin(), points_with_index.end(), [isVertical](const auto& a, const auto& b) {
        if (isVertical) {
            return a.first.y < b.first.y; // 垂直方向排序关键修改
        } else {
            return a.first.x < b.first.x; // 兼容原x方向排序
        }
    });
    // 计算相邻点欧氏距离
    vector<double> distances;
    for (size_t i = 1; i < points_with_index.size(); ++i) {
        double dx = points_with_index[i].first.x - points_with_index[i-1].first.x;
        double dy = points_with_index[i].first.y - points_with_index[i-1].first.y;
        distances.push_back(sqrt(dx*dx + dy*dy));
    }

    // 计算距离阈值（均值+2倍标准差）
    // double mean_dist = accumulate(distances.begin(), distances.end(), 0.0) / distances.size();
    // double std_dist = 0.0;
    // for (double d : distances) std_dist += pow(d - mean_dist, 2);
    // std_dist = sqrt(std_dist / distances.size());
    // double threshold = mean_dist + 2 * std_dist;

    // 分割为连续段并保留所有达标段
    vector<vector<pair<cv::Point, int>>> segments;
    vector<pair<cv::Point, int>> current_segment = {points_with_index[0]};

    for (size_t i = 1; i < points_with_index.size(); ++i) {
        if (distances[i-1] <= 2) {
            current_segment.push_back(points_with_index[i]);
        } else {
            segments.push_back(current_segment);
            current_segment = {points_with_index[i]};
        }
    }
    segments.push_back(current_segment);

    // 处理边界区段检查
    if (segments.size() > 1) {
        // 检查最左/上侧段与相邻段的距离
        auto& first_seg = segments[0];
        auto& second_seg = segments[1];
        cv::Point first_end = first_seg.back().first;
        cv::Point second_start = second_seg.front().first;
        double dx = first_end.x - second_start.x;
        double dy = first_end.y - second_start.y;
        double distance = sqrt(dx*dx + dy*dy);
        if (distance >= boundary_threshold) {
            segments.erase(segments.begin());
        }

        // 检查最右/下侧段与相邻段的距离
        if (segments.size() > 1) {
            auto& last_seg = segments.back();
            auto& prev_seg = segments[segments.size() - 2];
            cv::Point prev_end = prev_seg.back().first;
            cv::Point last_start = last_seg.front().first;
            dx = prev_end.x - last_start.x;
            dy = prev_end.y - last_start.y;
            distance = sqrt(dx*dx + dy*dy);
            if (distance >= boundary_threshold) {
                segments.pop_back();
            }
        }
    }

    // 合并所有有效段并恢复原始顺序
    vector<pair<cv::Point, int>> merged;
    for (const auto& seg : segments) {
        merged.insert(merged.end(), seg.begin(), seg.end());
    }
    // sort(merged.begin(), merged.end(), [](const auto& a, const auto& b) {
    //     return a.second < b.second; // 按原始索引排序
    // });

    // 提取结果点集
    vector<cv::Point> result;
    for (const auto& p : merged) {
        result.push_back(p.first);
    }

    return result;
}

vector<MainWindow::Line> MainWindow::FROSAC(vector<Point>& D, vector<vector<Point>>& D_vec) {
    // 定义一个函数 FROSAC，用于执行 FROSAC 算法
    // 定义 FROSAC 算法的超参数
    float alpha = 0.5, t = 3.0;
    // 定义参数 alpha 和阈值 t
    int Nf = 200, min_point = 4;
    // 定义迭代次数 Nf 和最小点数 min_point(拟合直线所需的最小点数)
    vector<MainWindow::Line> lines;
    // 定义一个向量 lines，用于存储拟合的直线
    vector<int> x_min;
    // 定义一个向量 x_min，用于存储每个拟合直线的最小 x 坐标
    int index = 4;
    // 定义迭代次数 index 也即为要找到的直线数量
    //压缩处理域，集中于坡口附近
    while (D.size() >= min_point && index != 0) {
        // 当点集 D 的点数大于等于 5 且迭代次数不为 0 时，继续迭代
        LOGDEBUG << D.size();
        // 输出点集 D 的点数
        vector<Point> D_;
        // 定义一个向量 D_，用于存储当前拟合直线的内点
        MainWindow::Line line_best;
        // 定义一个 Line 结构体变量 line_best，用于存储当前最优的直线
        vector<Point> D_next;
        // 定义一个向量 D_next，用于存储下一次迭代的点集
        for (int inter = 0; inter < Nf; ++inter) {
            // 进行 Nf 次迭代，找到一条直线
            MainWindow::Line line_temp;
            line_temp.a = 0.0f;
            line_temp.b = 0.0f;
            line_temp.c = 0.0f;
            line_temp.d = 0.0f;
            line_temp.curve_degree = 1;
            line_temp.is_curve = false;
            // 定义一个 Line 结构体变量 line_temp，用于存储当前迭代的直线
            vector<Point> points;
            // 定义一个向量 points，用于存储随机选择的点
            if(D_.empty()) {
                points = selectTwoRandomPoints(D);
                // 如果 D_ 为空，从点集 D 中随机选择两个点
            }
            else {
                points = selectTwoRandomPoints(D_);
                // 否则，从点集 D_ 中随机选择两个点
            }
            fitLineWithLeastSquares(points, line_temp.a, line_temp.b, line_temp.c);
            // 使用最小二乘法拟合直线
            if(update_D_(D, D_, D_next, line_temp, t)) {
                // 如果更新成功
                line_best.a = line_temp.a;
                // 将当前迭代的直线的系数 a 赋值给 line_best
                line_best.b = line_temp.b;
                // 将当前迭代的直线的系数 b 赋值给 line_best
                line_best.c = line_temp.c;
                // 将当前迭代的直线的系数 c 赋值给 line_best
                line_best.d = 0.0f;
                line_best.curve_degree = 1;
                line_best.is_curve = false;
            }
        }
        calculateAverageX(D_, x_min);
        // 计算当前拟合直线的内点的最小 x 坐标，并添加到向量 x_min 中
        D_vec.emplace_back(D_);
        D.swap(D_next);
        // 将 D_next 赋值给 D，作为下一次迭代的点集
        lines.emplace_back(line_best);
        // 将当前最优的直线添加到向量 lines 中
        --index;
        // 迭代次数减 1
    }

    std::vector<size_t> indices(x_min.size());
    // 定义一个向量 indices，用于存储向量 x_min 的索引
    std::iota(indices.begin(), indices.end(), 0);
    // 初始化向量 indices，从 0 开始递增

    std::sort(indices.begin(), indices.end(), [&x_min](size_t i, size_t j) {
        return x_min[i] < x_min[j]; // 按 x_min 升序排序
        // 对向量 indices 进行排序，按向量 x_min 中的元素升序排序
    });

    std::vector<MainWindow::Line> sorted_lines;
    std::vector<vector<Point>> sorted_D_;
    // 定义一个向量 sorted_lines，用于存储从左到右排序后的直线
    for (auto i : indices) {
        vector<Point> cleaned_points;

        if(abs(lines[i].a/lines[i].b) <= 2){
            // 去除较平直线上的不连续离群点
            cleaned_points = removeDiscontinuousOutliers(D_vec[i], 10, 30, false);
        }else{
            // 去除较垂直直线上的不连续离群点
            cleaned_points = removeDiscontinuousOutliers(D_vec[i], 10, 30, true);
        }

        // 此处针对V口倒角间距设置
        if (abs(lines[i].a/lines[i].b)<0.2 && cleaned_points.size() < 70) continue;

        D_vec[i] = std::move(cleaned_points);

        sorted_lines.push_back(lines[i]);

        sorted_D_.push_back(D_vec[i]);
    }
    D_vec = sorted_D_;
    lines = sorted_lines;
    // 将排序后的直线赋值给向量 lines
    for (MainWindow::Line line : lines) {
        LOGDEBUG << line.a << "x+" << line.b << "y+" << line.c;
        // 输出每条直线的系数
    }
    return lines;
    // 返回存储拟合直线的向量
}

// 绘制二次曲线到图像
void MainWindow::drawLines(const cv::Mat& image, const std::vector<Line>& lines, const std::string& originalImagePath,
                           cv::Point2f lt, cv::Point2f rt, cv::Point2f lb, cv::Point2f rb,
                           const cv::Scalar& color, int thickness)
{
    // 创建原图的副本用于绘制
    cv::Mat copiedImage = image.clone();

    // 提取原图文件名
    fs::path originalPath(originalImagePath);
    std::string fileName = originalPath.filename().string();

    // 目标文件夹路径
    fs::path targetDir("D:\\Qtfiles\\ModbusWieldTest_exe_4\\img2");

    // 创建目标文件夹（如果不存在）
    if (!fs::exists(targetDir)) {
        fs::create_directories(targetDir);
    }
    // 遍历所有直线对象
    for (const auto& line : lines) {
        // 声明两个点变量，用于存储直线与图像边界的交点
        cv::Point pt1, pt2;

        // 处理垂直线情况 (当直线方程中b值接近0时)
        // Line结构体应该包含a, b, c三个成员，表示直线方程ax + by + c = 0
        if (std::abs(line.b) < 1e-5) {
            // 垂直线方程：x = -c/a
            double x = -line.c / line.a;
            // 垂直线与图像上下边界的交点
            pt1 = cv::Point(static_cast<int>(x), 0);           // 上边界交点 (x, 0)
            pt2 = cv::Point(static_cast<int>(x), image.rows);   // 下边界交点 (x, 图像高度)
        }
        // 处理水平线情况 (当直线方程中a值接近0时)
        else if (std::abs(line.a) < 1e-5) {
            // 水平线方程：y = -c/b
            double y = -line.c / line.b;
            // 水平线与图像左右边界的交点
            pt1 = cv::Point(0, static_cast<int>(y));           // 左边界交点 (0, y)
            pt2 = cv::Point(image.cols, static_cast<int>(y));  // 右边界交点 (图像宽度, y)
        }
        // 一般情况 (非水平非垂直线)
        else {
            // 先计算直线与图像左右边界(x=0和x=cols)的交点
            pt1 = cv::Point(0, static_cast<int>((-line.c) / line.b)); // x=0时的y值
            pt2 = cv::Point(image.cols,                               // x=cols时的y值
                static_cast<int>((-line.a * image.cols - line.c) / line.b));

            // 检查计算出的交点是否在图像范围内
            // 如果任意一点的y坐标超出图像高度范围[0, rows)
            if (pt1.y < 0 || pt1.y >= image.rows ||
                pt2.y < 0 || pt2.y >= image.rows) {
                // 重新计算直线与图像上下边界(y=0和y=rows)的交点
                pt1 = cv::Point(static_cast<int>((-line.c) / line.a), 0); // y=0时的x值
                pt2 = cv::Point(static_cast<int>((-line.b * image.rows - line.c) / line.a),
                    image.rows); // y=rows时的x值
            }
        }
        // 使用OpenCV的line函数绘制直线
        cv::line(copiedImage, pt1, pt2, color, thickness);
    }
    // 新增：绘制四个角点
    cv::circle(copiedImage, cv::Point(lt.x, lt.y), 6, cv::Scalar(0, 255, 255), -1);  // 黄色 - lt
    cv::putText(copiedImage, "lt", cv::Point(lt.x + 10, lt.y - 10), cv::FONT_HERSHEY_SIMPLEX, 1.2, cv::Scalar(0, 255, 255), 2);

    cv::circle(copiedImage, cv::Point(rt.x, rt.y), 6, cv::Scalar(0, 255, 0), -1);    // 绿色 - rt
    cv::putText(copiedImage, "rt", cv::Point(rt.x + 10, rt.y - 10), cv::FONT_HERSHEY_SIMPLEX, 1.2, cv::Scalar(0, 255, 0), 2);

    cv::circle(copiedImage, cv::Point(lb.x, lb.y), 6, cv::Scalar(255, 0, 0), -1);    // 蓝色 - lb
    cv::putText(copiedImage, "lb", cv::Point(lb.x + 10, lb.y - 10), cv::FONT_HERSHEY_SIMPLEX, 1.2, cv::Scalar(255, 0, 0), 2);

    cv::circle(copiedImage, cv::Point(rb.x, rb.y), 6, cv::Scalar(255, 0, 255), -1);  // 紫色 - rb
    cv::putText(copiedImage, "rb", cv::Point(rb.x + 10, rb.y - 10), cv::FONT_HERSHEY_SIMPLEX, 1.2, cv::Scalar(255, 0, 255), 2);
        // 保存绘制后的图像到目标路径
    cv::imwrite((targetDir / fileName).string(), copiedImage);
}

std::vector<double> MainWindow::solveCubicEquation(double a, double b, double c, double d) {
    std::vector<double> roots;
    if (std::abs(a) < 1e-12) { // 降为二次方程
        if (std::abs(b) < 1e-12) { // 降为一次方程
            if (std::abs(c) > 1e-12) roots.push_back(-d / c);
            return roots;
        }
        double disc = c*c - 4*b*d;
        if (disc < 0) return roots;
        double sqrt_disc = std::sqrt(disc);
        roots.push_back((-c + sqrt_disc) / (2*b));
        roots.push_back((-c - sqrt_disc) / (2*b));
        return roots;
    }

    // 标准三次方程求解 (Cardano公式)
    double p = (3*a*c - b*b) / (3*a*a);
    double q = (2*b*b*b - 9*a*b*c + 27*a*a*d) / (27*a*a*a);
    double discriminant = q*q/4 + p*p*p/27;

    if (discriminant > 0) { // 一个实根
        double u = std::cbrt(-q/2 + std::sqrt(discriminant));
        double v = std::cbrt(-q/2 - std::sqrt(discriminant));
        roots.push_back(u + v - b/(3*a));
    } else if (std::abs(discriminant) < 1e-8) { // 三个实根，其中两个相等
        double u = std::cbrt(-q/2);
        roots.push_back(2*u - b/(3*a));
        roots.push_back(-u - b/(3*a));
    } else { // 三个不同实根
        double theta = std::acos(-q/(2*std::sqrt(-p*p*p/27)));
        double r = 2*std::sqrt(-p/3);
        roots.push_back(r*std::cos(theta/3) - b/(3*a));
        roots.push_back(r*std::cos((theta + 2*M_PI)/3) - b/(3*a));
        roots.push_back(r*std::cos((theta - 2*M_PI)/3) - b/(3*a));
    }
    return roots;
}

cv::Point2f MainWindow::computeIntersection(const MainWindow::Line& line1, const MainWindow::Line& line2) {
    // 直线与直线相交 (degree=1)
    if (line1.curve_degree == 1 && line2.curve_degree == 1) {
        // 直线方程: a1x + b1y + c1 = 0
        double det = line1.a * line2.b - line2.a * line1.b;
        if (std::abs(det) < 1e-8) return cv::Point2f(-1, -1); // 平行或重合
        double x = (line1.b * line2.c - line2.b * line1.c) / det;
        double y = (line2.a * line1.c - line1.a * line2.c) / det;
        return cv::Point2f(static_cast<float>(x), static_cast<float>(y));
    }
    // 直线与二次曲线相交 (1+2)
    else if (line1.curve_degree == 1 && line2.curve_degree == 2) {
        // line1: y = ( -a1x - c1 ) / b1
        // line2: y = a2x² + b2x + c2
        if (std::abs(line1.b) < 1e-8) return cv::Point2f(-1, -1);
        double a = line2.a;
        double b = line2.b + line1.a / line1.b;
        double c = line2.c + line1.c / line1.b;
        double discriminant = b*b - 4*a*c;
        if (discriminant < 0) return cv::Point2f(-1, -1);
        double sqrtD = std::sqrt(discriminant);
        double x = (-b + sqrtD) / (2*a); // 取右侧交点
        double y = (-line1.a * x - line1.c) / line1.b;
        return cv::Point2f(static_cast<float>(x), static_cast<float>(y));
    }
    // 直线与三次曲线相交 (1+3)
    else if (line1.curve_degree == 1 && line2.curve_degree == 3) {
        // line1: y = ( -a1x - c1 ) / b1
        // line2: y = a2x³ + b2x² + c2x + d2
        if (std::abs(line1.b) < 1e-8) return cv::Point2f(-1, -1);
        double a = line2.a;
        double b = line2.b;
        double c = line2.c + line1.a / line1.b;
        double d = line2.d + line1.c / line1.b;
        std::vector<double> roots = solveCubicEquation(a, b, c, d);
        for (double x : roots) {
            if (std::isfinite(x)) {
                double y = (-line1.a * x - line1.c) / line1.b;
                return cv::Point2f(static_cast<float>(x), static_cast<float>(y));
            }
        }
        return cv::Point2f(-1, -1);
    }
    // 二次曲线与直线相交 (2+1)
    else if (line1.curve_degree == 2 && line2.curve_degree == 1) {
        return computeIntersection(line2, line1); // 交换参数复用代码
    }
    // 二次曲线与二次曲线相交 (2+2)
    else if (line1.curve_degree == 2 && line2.curve_degree == 2) {
        // 曲线方程: y = a1x² + b1x + c1 与 y = a2x² + b2x + c2
        double a = line1.a - line2.a;
        double b = line1.b - line2.b;
        double c = line1.c - line2.c;
        double discriminant = b*b - 4*a*c;
        if (discriminant < 0) return cv::Point2f(-1, -1);
        double sqrtD = std::sqrt(discriminant);
        double x = (-b + sqrtD) / (2*a); // 取右侧交点
        double y = line1.a * x*x + line1.b * x + line1.c;
        return cv::Point2f(static_cast<float>(x), static_cast<float>(y));
    }
    // 二次曲线与三次曲线相交 (2+3)
    else if (line1.curve_degree == 2 && line2.curve_degree == 3) {
        // 曲线方程: a1x² + b1x + c1 = a2x³ + b2x² + c2x + d2
        double a = line2.a;
        double b = line2.b - line1.a;
        double c = line2.c - line1.b;
        double d = line2.d - line1.c;
        std::vector<double> roots = solveCubicEquation(a, b, c, d);
        for (double x : roots) {
            if (std::isfinite(x)) {
                double y = line1.a * x*x + line1.b * x + line1.c;
                return cv::Point2f(static_cast<float>(x), static_cast<float>(y));
            }
        }
        return cv::Point2f(-1, -1);
    }
    // 三次曲线与直线相交 (3+1)
    else if (line1.curve_degree == 3 && line2.curve_degree == 1) {
        return computeIntersection(line2, line1); // 交换参数复用代码
    }
    // 三次曲线与二次曲线相交 (3+2)
    else if (line1.curve_degree == 3 && line2.curve_degree == 2) {
        return computeIntersection(line2, line1); // 交换参数复用代码
    }
    // 三次曲线与三次曲线相交 (3+3)
    else if (line1.curve_degree == 3 && line2.curve_degree == 3) {
        // 曲线方程: a1x³ + b1x² + c1x + d1 = a2x³ + b2x² + c2x + d2
        double a = line1.a - line2.a;
        double b = line1.b - line2.b;
        double c = line1.c - line2.c;
        double d = line1.d - line2.d;
        std::vector<double> roots = solveCubicEquation(a, b, c, d);
        for (double x : roots) {
            if (std::isfinite(x)) {
                double y = line1.a * x*x*x + line1.b * x*x + line1.c * x + line1.d;
                return cv::Point2f(static_cast<float>(x), static_cast<float>(y));
            }
        }
        return cv::Point2f(-1, -1);
    }
    return cv::Point2f(-1, -1); // 无效类型组合
}

std::vector<cv::Point> MainWindow::compressPoints(vector<cv::Point>& allPoints){
    if (allPoints.empty()) {
        return std::vector<cv::Point>();
    }
    // 2. 按x坐标排序
    std::sort(allPoints.begin(), allPoints.end(),
        [](const cv::Point& a, const cv::Point& b) {
            return a.x < b.x;
        });

    int center = allPoints.size() / 2;  // 默认中心

    // 3. 滑动窗口检测凹陷
    const int step = 50;
    const int margin = 3;  // 直线下方容差
    int left = 0;
    int right = allPoints.size() - 1;


    while (left < right) {
        cv::Point A = allPoints[left];
        cv::Point B = allPoints[right];

        // 跳过垂直情况
        if (B.x == A.x) {
            left += step;
            right -= step;
            continue;
        }

        // 计算直线参数：y = kx + b
        double k = static_cast<double>(B.y - A.y) / (B.x - A.x);
        double b = A.y - k * A.x;

        // 检测凹陷点
        std::vector<cv::Point> belowPoints;
        for (int i = left + 1; i < right; i++) {
            const cv::Point& pt = allPoints[i];
            double y_line = k * pt.x + b;
            if (pt.y > (y_line + margin)) {
                belowPoints.push_back(pt);
            }
        }

        // 如果找到凹陷点，计算中心位置
        if (!belowPoints.empty()) {
            double sum_x = 0.0;
            for (const auto& pt : belowPoints) {
                sum_x += pt.x;
            }
            center = static_cast<int>(sum_x / belowPoints.size());
            break;
        }

        left += step;
        right -= step;
    }

    // 4. 以center为中心设置400像素宽的ROI
    const int roi_w = 450;
    int x_start = std::max(center - roi_w / 2, 0);
    int x_end = std::min<int>(center + roi_w /2, allPoints.size());

    // 确保ROI宽度
    if (x_end - x_start < roi_w) {
        x_start = std::max(x_end - roi_w, 0);
    }

    vector<Point> compressedD;
    for (const auto& point : allPoints) {
        if (point.x >= x_start && point.x <= x_end) {
            compressedD.push_back(point);
        }
    }

    return compressedD;
}

//图像识别算法测试效果，正常工作无需使用
void MainWindow::on_pb_FROSAC_clicked()
{
    m_img2InitialOrder.clear();
    // 定义图片目录路径
    fs::path imageDir = "D:\\Qtfiles\\ModbusWieldTest_exe_4\\img";
    if (!fs::exists(imageDir) || !fs::is_directory(imageDir)) {
        cerr << "指定的图片目录不存在!" << endl;
        return;
    }

    // 清空保存目录下的所有图片
    QDir dir("D:\\Qtfiles\\ModbusWieldTest_exe_4\\img2");
    if (dir.exists()) {
        QStringList files = dir.entryList(QDir::Files);
        foreach(QString file, files) {
            dir.remove(file);
        }
        LOGDEBUG << "Cleared all images in img2 directory";
    }

    QDir preprocessDir("D:/QTfiles/ModbusWieldTest_exe_4/preprocess_img");
    if (preprocessDir.exists()) {
        // 获取所有子目录（排除.和..）
        QStringList subDirs = preprocessDir.entryList(QDir::Dirs | QDir::NoDotAndDotDot);
        foreach (QString subDirName, subDirs) {
            QDir subDir(preprocessDir.filePath(subDirName));
            // 递归删除子目录及其所有内容
            if (subDir.removeRecursively()) {
                LOGDEBUG << "Deleted subdirectory: " << subDirName;
            } else {
                LOGDEBUG << "Failed to delete subdirectory: " << subDirName;
            }
        }
        LOGDEBUG << "Cleared all subdirectories in preprocess_img directory";
    }

    nlohmann::json_abi_v3_12_0::json outputJson;
    outputJson["pose"] = nlohmann::json_abi_v3_12_0::json::array();
    //vector<vector<double>> poses; // 定义用于存储位姿信息的变量

    // 遍历目录中的所有图片
    for (const auto& entry : fs::directory_iterator(imageDir)) {
        if (entry.is_regular_file() && (entry.path().extension() == ".png" || entry.path().extension() == ".jpg" || entry.path().extension() == ".jpeg")) {
            // 读取图像
            Mat original = imread(entry.path().string(), IMREAD_COLOR);
            if (original.empty()) {
                cerr << "无法加载图像: " << entry.path().string() << endl;
                continue;
            }
            std::string imagePath = entry.path().string();
            // 提取文件名中的位姿信息
            QString fileName = QString::fromStdWString(entry.path().stem().wstring());
            LOGDEBUG <<"文件名：" <<fileName;
            QStringList poseList = fileName.split(',');

            bool validpose = false;
            bool validjson = false;
            vector<double> currentpose;
            vector<vector<Point>> D_vec;
            vector<cv::Point> D = frosac_preprocess(original, fileName);

            if(ui->cb_V->isChecked()) {D = compressPoints(D);}
            vector<Line> lines = FROSAC(D, D_vec);
            int lineCount = lines.size();
            if(lineCount >= 4){
                continue;
            }

            // 选择每个区域的一个交点
            cv::Point2f lt, rt, lb, rb;
            auto compareX = [](const cv::Point& a, const cv::Point& b) { return a.x < b.x; };

            //以下V口焊缝与搭接分类，对于V口，包含四条、三条直线两种情况
            //对于搭接，可能需对3个点进行另外处理，包含两条直线、三条直线两种情况
            if(lines.size()==4){
                double a2=0.0 , a3=0.0;
                for(const auto &point:D_vec[2]){
                    a2 += point.x;
                }
                for(const auto &point:D_vec[3]){
                    a3 += point.x;
                }
                a2 /= D_vec[2].size();
                a3 /= D_vec[2].size();
                if(a2>a3){
                    std::swap(lines[2],lines[3]);
                    std::swap(D_vec[2],D_vec[3]);
                }
                lt = computeIntersection(lines[0], lines[1]);
                rt = computeIntersection(lines[0], lines[lineCount-1]);
                auto minIt = std::min_element(D_vec[3].begin(), D_vec[3].end(), compareX);
                rb = static_cast<cv::Point2f>(*minIt); // 解引用迭代器并转换类型
                auto maxIt = std::max_element(D_vec[1].begin(), D_vec[1].end(), compareX);
                lb = static_cast<cv::Point2f>(*maxIt); // 解引用迭代器并转换类型
            } else if(lines.size()==3){
                std::sort(D_vec[0].begin(),D_vec[0].end(),compareX);
                std::sort(D_vec[1].begin(),D_vec[1].end(),compareX);
                std::sort(D_vec[2].begin(),D_vec[2].end(),compareX);
                if(D_vec[0].size()>200 && D_vec[2].size()>300){
                    cv::Point2f L = D_vec[0].back();
                    cv::Point2f R = D_vec[2].front();
                    if(L.y > R.y){
                        lt = D_vec[0][D_vec[0].size()-1-D_vec[1].size()];
                        lb = L;
                        rt = R;
                        rb = lb;
                    }else{
                        lt = L;
                        lb = R;
                        rt = D_vec[2][0+D_vec[1].size()];
                        rb = lb;
                    }
                }else{
                    cv::Point2f inter = computeIntersection(lines[2], lines[1]);
                    lt = computeIntersection(lines[0], lines[1]);
                    //lb = D_vec[1].back().y< inter.y ?D_vec[1].back():D_vec[1][D_vec[1].size()-20];
                    lb = computeIntersection(lines[1], lines[lineCount-1]);
                    rt = computeIntersection(lines[lineCount-1], lines[0]);
                    //rb = D_vec[2].front().y<inter.y?D_vec[2].front() :D_vec[2][20];
                    rb = lb;
                }
            }else if(lines.size()==2){
                std::sort(D_vec[0].begin(),D_vec[0].end(),compareX);
                std::sort(D_vec[1].begin(),D_vec[1].end(),compareX);
                cv::Point2f L = D_vec[0].back();
                cv::Point2f R = D_vec[1].front();
                if(abs(L.x-R.x) >= 100){
                    continue;
                }else{
                    if(L.y>R.y){
                        lt = D_vec[0][D_vec[0].size()-1-int(cv::norm(L-R))];
                        lb = L;
                        rt = R;
                        rb = lb;
                    }else{
                        lt = L;
                        lb = R;
                        rt = D_vec[1][0+int(cv::norm(L-R))];
                        rb = lb;
                    }
                }
            }
            if (!(1280>lb.x && 1024 > lb.y && 1280 >rb.x  && 1024 >rb.y &&lb.x > 0 && lb.y > 0 && rb.x > 0 && rb.y > 0)){
                continue;
            }


            LOGDEBUG<<"图片位姿"<<poseList;
            double x = poseList[0].toDouble();
            double y = poseList[1].toDouble();
            double z = poseList[2].toDouble();
            double Rx = poseList[3].toDouble();
            double Ry = poseList[4].toDouble();
            double Rz = poseList[5].toDouble();
            QVector3D base_coord(x * 1000, y * 1000, z * 1000);
            //currentpose = {x, y, z, Rx, Ry, Rz};

            nlohmann::json currentPoseGroup = nlohmann::json::array();

            auto isValidPoint = [&](const cv::Point2f& pt){
                return (pt.x > 0 && pt.y > 0 && pt.x < 1280 && pt.y < 1024);
            };

            // 转换并存储四个点 =======================
            auto convertAndAddPoint = [&](const cv::Point2f& pt, const std::string& label) {
                if (isValidPoint(pt)) {
                    // 转换像素坐标为空间坐标
                    QString result = ptworld->pt2World(pt.x, pt.y, base_coord, Rx, Ry, Rz);

                    // 解析结果并转换为米单位
                    QStringList coords = result.remove("(").remove(")").split(",");
                    if (coords.size() == 3) {
                        double x = coords[0].toDouble() / 1000.0;
                        double y = coords[1].toDouble() / 1000.0;
                        double z = coords[2].toDouble() / 1000.0;

                        // 创建点数据: [x, y, z, Rx, Ry, Rz, label]
                        nlohmann::json pointData = nlohmann::json::array();
                        pointData.push_back(x);
                        pointData.push_back(y);
                        pointData.push_back(z);
                        pointData.push_back(Rx);
                        pointData.push_back(Ry);
                        pointData.push_back(Rz);
                        pointData.push_back(label);

                        currentPoseGroup.push_back(pointData);
                    }
                }
            };

            // 转换四个点
            convertAndAddPoint(lt, "LT");
            convertAndAddPoint(rt, "RT");
            convertAndAddPoint(lb, "LB");
            convertAndAddPoint(rb, "RB");

            // 如果成功转换了所有四个点，添加到JSON
            if (currentPoseGroup.size() == 4) {
                auto pixelTo3D = [&](const cv::Point2f& pt) -> std::optional<cv::Point3d>
                {
                    if (pt.x <= 0 || pt.y <= 0 || pt.x >= 1280 || pt.y >= 1024)
                        return std::nullopt;

                    QString q = ptworld->pt2World(pt.x, pt.y, base_coord, Rx, Ry, Rz);
                    QStringList c = q.remove('(').remove(')').split(',');
                    if (c.size() != 3) return std::nullopt;

                    return cv::Point3d(c[0].toDouble() / 1000.0,
                                       c[1].toDouble() / 1000.0,
                                       c[2].toDouble() / 1000.0);
                };
                //第二部分写入的方法
                auto appendPose = [&](const cv::Point3d& p3, const std::string& label) {
                    nlohmann::json j = { p3.x, p3.y, p3.z, Rx, Ry, Rz, label };
                    // 检查是否存在相同label的元素
                    for (auto& item : currentPoseGroup) {
                        // 假设label存储在json对象的最后一个元素
                        if (item.size() > 0 && item.back() == label) {
                            item = j;  // 覆盖原数据
                            break;
                        }
                    }
                };
                //转换
                std::optional<cv::Point3d> lt3 = pixelTo3D(lt);
                std::optional<cv::Point3d> rt3 = pixelTo3D(rt);
                std::optional<cv::Point3d> lb3 = pixelTo3D(lb);
                std::optional<cv::Point3d> rb3 = pixelTo3D(rb);
                //保证和原来的代码一致，改个名
                cv::Point3d LT = *lt3;
                cv::Point3d RT = *rt3;
                cv::Point3d LB = *lb3;
                cv::Point3d RB = *rb3;
                //返回都有效的情况下进行放缩
                if (!(!lt3 || !rt3 || !lb3 || !rb3)){
                    //计算两段各自长度，根据搭接类型进行调节
                    double LB2LT = std::sqrt((LB.x-LT.x)*(LB.x-LT.x)+(LB.y-LT.y)*(LB.y-LT.y)+(LB.z-LT.z)*(LB.z-LT.z));
                    double RB2RT = std::sqrt((RB.x-RT.x)*(RB.x-RT.x)+(RB.y-RT.y)*(RB.y-RT.y)+(RB.z-RT.z)*(RB.z-RT.z));
                    if (ui->cb_Ll->isChecked())
                    {
                        // 让 RT-RB 的距离 = LB-LT 的距离
                        double targetLen = LB2LT;
                        double curLen    = RB2RT;
                        if (curLen > 1e-6)          // 避免除零
                        {
                            double scale = targetLen / curLen;
                            RT = RB + (RT - RB) * scale;
                        }
                    }else if (ui->cb_Lr->isChecked())
                    {
                        double targetLen = RB2RT;
                        double curLen    = LB2LT;
                        if (curLen > 1e-6)
                        {
                            double scale = targetLen / curLen;
                            LT = LB + (LT - LB) * scale;
                        }
                    }
                }
                //插入到局部文本
                appendPose(LT, "LT");
                appendPose(RT, "RT");
                appendPose(LB, "LB");
                appendPose(RB, "RB");
                outputJson["pose"].push_back(currentPoseGroup);
                //drawGlobalWeldCurve(original, imagePath, lt, rt, lb, rb, D_vec, lines);
                drawLines(original, lines, imagePath, lt, rt, lb, rb, cv::Scalar(0, 0, 255), 2);


            }
        }
    }

    QFile jsonFile(m_jsonFilePath);
    if (jsonFile.open(QIODevice::WriteOnly | QIODevice::Text | QIODevice::Truncate)) {
        jsonFile.resize(0); // 显式清空文件内容
        QTextStream out(&jsonFile);
        out << QString::fromStdString(outputJson.dump(4)) << Qt::endl;
        jsonFile.close();
        LOGDEBUG << "轨迹文件已保存：" << m_jsonFilePath;
        LOGDEBUG << "写入 JSON 数据结构: " << outputJson["pose"].size() << " 组位姿数据";
    } else {
        LOGDEBUG << "无法打开轨迹文件：" << m_jsonFilePath;
    }

    // QString sourceFilePath = __FILE__;
    // QFileInfo fileInfo(sourceFilePath);
    // QString sourceFileDir = fileInfo.absolutePath();
    QString img2FolderPath = sourceFileDir + "\\img2";
    QDir img2Dir(img2FolderPath);

    // 2. 检查文件夹是否存在
    if (!img2Dir.exists()) {
        LOGDEBUG << "错误：img2文件夹不存在，路径:" << img2FolderPath;
        QMessageBox::critical(nullptr, "初始化失败", "img2文件夹不存在:\n" + img2FolderPath);
        return;
    }

    // 3. 设置文件过滤规则（仅文件、非符号链接、可读）
    img2Dir.setFilter(QDir::Files | QDir::NoSymLinks | QDir::Readable);

    // 4. 图像格式过滤
    QStringList filters;
    filters << "*.png" << "*.jpg" << "*.jpeg" << "*.bmp" << "*.gif" << "*.tiff" << "*.svg";
    img2Dir.setNameFilters(filters);

    // 5. 获取文件列表（按名称）
    foreach (const QString& fileName, img2Dir.entryList(filters, img2Dir.filter(), QDir::Time | QDir::Reversed)) {
        m_img2InitialOrder.append(img2Dir.filePath(fileName)); // 转换为绝对路径
    }
    img2ImageList = m_img2InitialOrder;
}


void MainWindow::processOutputJson(vector<vector<double>> poses)
{
    std::string inputPath = "d:\\Qtfiles\\ModbusWieldTest_exe_4\\output.json";
    std::string outputPath = "d:\\Qtfiles\\ModbusWieldTest_exe_4\\GetWavePoint_exe\\converted_weld_data.json";
    try {
        // 读取 input.json 文件
        std::ifstream inputFile(inputPath);
        if (!inputFile.is_open()) {
            qDebug() << "无法打开输入文件";
            return;
        }
        nlohmann::json inputJson;
        inputFile >> inputJson;

        // 准备输出 JSON
        nlohmann::json outputJson;
        outputJson["pose"] = nlohmann::json::array();


        int poseIndex = 0; // 用于索引 poses 中的位姿信息

        // 遍历每个点序列
        for (const auto& poseGroup : inputJson["pose"]) {
            poseIndex = poseIndex+1; // 用于索引 poses 中的位姿信息
            if (poseIndex >= poses.size()){
                break;
            }
            nlohmann::json newPoseGroup = nlohmann::json::array();
            for (const auto& point : poseGroup) {
                double u = point[0].get<double>();
                double v = point[1].get<double>();
                std::string label = point[2].get<std::string>();

                // 假设 base_coord、rx_rel_rad、ry_rel_rad、rz_rel_rad 已知
                // 从 poses 中获取位姿信息
                LOGDEBUG<<poses[poseIndex];
                double rx_rel_rad = poses[poseIndex][3];
                double ry_rel_rad = poses[poseIndex][4];
                double rz_rel_rad = poses[poseIndex][5];
                float x = poses[poseIndex][0];
                float y = poses[poseIndex][1];
                float z = poses[poseIndex][2];
                QVector3D base_coord(x, y, z);


                // 调用 pt2World 方法进行转换
                QString result = ptworld->pt2World(u, v, base_coord, rx_rel_rad, ry_rel_rad, rz_rel_rad);

                // 解析结果
                QStringList coords = result.remove("(").remove(")").split(",");
                if (coords.size() == 3) {
                    double x = coords[0].toDouble()/1000.0;
                    double y = coords[1].toDouble()/1000.0;
                    double z = coords[2].toDouble()/1000.0;

                    // 构建新的点
                    nlohmann::json newPoint = {x, y, z, rx_rel_rad, ry_rel_rad, rz_rel_rad, label};
                    newPoseGroup.push_back(newPoint);
                }
            }
            outputJson["pose"].push_back(newPoseGroup);
        }

        // 保存输出文件
        std::ofstream outputFile(outputPath);
        if (outputFile.is_open()) {
            outputFile << std::setw(4) << outputJson << std::endl;
            outputFile.close();
        }
    } catch (const std::exception& e) {
        qDebug() << "处理 JSON 文件时出错: " << e.what();
    }
}

void MainWindow::updateCurrentImage()
{
    if (imageIndex < 0 || imageIndex >= img2ImageList.size()) {
        QMessageBox::warning(this, "错误", "无效的图像索引");
        return;
    }

    // 更新当前图像路径
    currentImagePath = img2ImageList[imageIndex];
    ui->le_pixname->setText(currentImagePath);

    // 显示图像
    QPixmap pixmap(currentImagePath);
    if (pixmap.isNull()) {
        QMessageBox::warning(this, "错误", "无法加载图像: " + currentImagePath);
        return;
    }

    // 按比例缩放图像以适应标签
    ui->Imglabel->setPixmap(pixmap.scaled(
        QSize(640, 512),
        Qt::IgnoreAspectRatio,
        Qt::SmoothTransformation
        ));
    ui->Imglabel->setAlignment(Qt::AlignCenter);
}


void MainWindow::updateCovertedPointInJSON()
{
    // 确定当前选中的角点类型
    QString targetLabel;
    if (ui->rb_lt->isChecked()) {
        targetLabel = "LT";
    } else if (ui->rb_rt->isChecked()) {
        targetLabel = "RT";
    } else if (ui->rb_lb->isChecked()) {
        targetLabel = "LB";
    } else if (ui->rb_rb->isChecked()) {
        targetLabel = "RB";
    } else {
        LOGDEBUG << "未选择任何角点类型";
        return;
    }
    QString curFilePath = ui->le_pixname->text();
    if (curFilePath.isEmpty()) {
        QMessageBox::warning(this, "警告", "未加载任何图片");
        return;
    }

    // 提取文件名
    QFileInfo fileInf(curFilePath);
    QString fileName = fileInf.fileName();
    LOGDEBUG <<"文件名：" <<fileName;
    QStringList poseList = fileName.split(',');
    double u = ui->X_edt->text().toDouble();
    double v = ui->Y_edt->text().toDouble();
    double x = poseList[0].toDouble();
    double y = poseList[1].toDouble();
    double z = poseList[2].toDouble();
    double Rx = poseList[3].toDouble();
    double Ry = poseList[4].toDouble();
    double Rz = poseList[5].toDouble();
    QVector3D base_coord(x * 1000, y * 1000, z * 1000);

    QString currentpose = ptworld->pt2World(u, v, base_coord, Rx, Ry, Rz);

    // 构造JSON文件路径
    // QString sourceFilePath = __FILE__;
    // QFileInfo fileInfo(sourceFilePath);
    // QString sourceFileDir = fileInfo.absolutePath();
    QString jsonFilePath = sourceFileDir + "\\GetWavePoint_exe\\converted_weld_data.json";
    QFile jsonFile(jsonFilePath);

    // 打开并解析JSON文件
    if (!jsonFile.open(QIODevice::ReadWrite | QIODevice::Text)) {
        LOGDEBUG << "无法打开JSON文件: " << jsonFile.errorString();
        return;
    }

    QStringList coords = currentpose.remove("(").remove(")").split(",");
    if (coords.size() != 3) {
        LOGDEBUG << "坐标转换失败: " << currentpose;
        return;
    }

    QJsonParseError parseError;
    QJsonDocument jsonDoc = QJsonDocument::fromJson(jsonFile.readAll(), &parseError);
    if (parseError.error != QJsonParseError::NoError) {
        LOGDEBUG << "JSON解析错误: " << parseError.errorString();
        jsonFile.close();
        return;
    }

    // 更新选中的角点信息
    QJsonObject rootObj = jsonDoc.object();
    if (rootObj.contains("pose") && rootObj["pose"].isArray()) {
        QJsonArray poseArray = rootObj["pose"].toArray();
        if (imageIndex >= 0 && imageIndex < poseArray.size()) {
            QJsonValue poseValue = poseArray[imageIndex];
            if (poseValue.isArray()) {
                QJsonArray pointArray = poseValue.toArray();
                for (int i = 0; i < pointArray.size(); ++i) {
                    QJsonArray pointData = pointArray[i].toArray();
                    if (pointData.size() == 7 && pointData[6].toString() == targetLabel) {
                        // 只更新前三位坐标，保留后三位姿态数据
                        pointData[0] = coords[0].toDouble() / 1000.0;
                        pointData[1] = coords[1].toDouble() / 1000.0;
                        pointData[2] = coords[2].toDouble() / 1000.0;
                        // 保留原有姿态数据 pointData[3], pointData[4], pointData[5]
                        pointArray[i] = pointData;
                        break;
                    }
                }
                poseArray[imageIndex] = pointArray;
                rootObj["pose"] = poseArray;
                jsonDoc.setObject(rootObj);

                // 写回JSON文件
                jsonFile.resize(0);
                jsonFile.write(jsonDoc.toJson());
                LOGDEBUG << QString("成功更新%1点信息到JSON文件").arg(targetLabel);
            }
        }
    }

    jsonFile.close();
    LOGDEBUG << "开始绘制标记，targetLabel=" << targetLabel;

    const QPixmap currentPixmap = ui->Imglabel->pixmap();
    if (currentPixmap.isNull()) {
        // 处理没有图片的情况
        LOGDEBUG << "no picture!";
        return;
    }
    QPixmap pixmapCopy = currentPixmap.copy(); // 解引用并创建副本
    QPainter painter(&pixmapCopy);

    // 设置画笔和画刷（黄色标记）
    painter.setPen(QPen(Qt::yellow, 2));
    painter.setBrush(QBrush(Qt::yellow));

    // 绘制标记点（直径6像素的圆）
    int markerSize = 4;
    painter.drawEllipse(QPointF(u/2, v/2), markerSize/2, markerSize/2);

    // 绘制标签文本（黄色文字）
    painter.setPen(QPen(Qt::yellow)); // 将文字颜色改为黄色
    painter.setFont(QFont("Arial", 9, QFont::Normal));
    QRect textRect = painter.boundingRect(QRect(), Qt::AlignLeft, targetLabel);
    textRect.moveTo(u/2 + markerSize/2 + 10, v/2 - textRect.height()/2);
    // 移除黄色背景填充或根据需要调整背景色
    // painter.fillRect(textRect.adjusted(-2, -2, 2, 2), Qt::yellow);
    painter.drawText(textRect, Qt::AlignLeft, targetLabel);

    // 更新显示
    ui->Imglabel->setPixmap(pixmapCopy);
    ui->Imglabel->update(); // 强制刷新

    LOGDEBUG << "标记绘制完成";

}

void MainWindow::on_pb_loadpix_clicked()
{
    ui->btn_start_get_img->setText("打开摄像");
    if(laser_cameraThread!=nullptr){
        laser_cameraThread->stop_grab_img();
        laser_cameraThread->wait();
        delete laser_cameraThread;
        laser_cameraThread = nullptr;
    }
    getImage = false;

    // QString sourceFilePath = __FILE__;
    // QFileInfo fileInfo(sourceFilePath);
    // QString sourceFileDir = fileInfo.absolutePath();
    QString selectpath = sourceFileDir + "\\img2";

    // 打开文件选择对话框，只显示图片文件
    QString filePath = QFileDialog::getOpenFileName(
        this,                  // 父窗口
        "选择图片文件",          // 对话框标题
        selectpath,   // 默认打开路径
        "图片文件 (*.png *.jpg *.jpeg *.bmp *.gif);;所有文件 (*)"
        );

    if (!filePath.isEmpty()) {
        // 用户选择了文件，处理文件路径
        LOGDEBUG << "选中的图片路径: " << filePath;
        ui->le_pixname->setText(filePath);
        updateImgList();
        // 加载图片并显示在Imglabel上
        QImage image(filePath);
        if (image.isNull()) {
            // 图片加载失败
            LOGDEBUG << "无法加载图片: " << filePath;
            QMessageBox::warning(this, "加载失败", "无法加载选中的图片文件，请检查文件格式是否正确。");
            return;
        }

        // 调整图片大小以适应Imglabel，保持纵横比
        QPixmap pixmap = QPixmap::fromImage(image.scaled(
            QSize(640, 512),
            Qt::IgnoreAspectRatio,    // 忽略纵横比
            Qt::SmoothTransformation // 平滑缩放
            ));

        // 在Imglabel上显示图片
        ui->Imglabel->setPixmap(pixmap);
        ui->Imglabel->setAlignment(Qt::AlignCenter); // 居中显示
    }
}


void MainWindow::on_pb_deletpix_clicked()
{
    updateImgList();

    // 8. 定义JSON文件路径
    // QString sourceFilePath = __FILE__;
    // QFileInfo fileInfo(sourceFilePath);
    // QString sourceFileDir = fileInfo.absolutePath();
    QString jsonFilePath = sourceFileDir + "\\GetWavePoint_exe\\converted_weld_data.json";
    QFile jsonFile(jsonFilePath);

    // 9. 打开JSON文件
    if (!jsonFile.open(QIODevice::ReadOnly | QIODevice::Text)) {
        QMessageBox::critical(this, "文件错误", "无法打开JSON文件:\n" + jsonFile.errorString());
        return;
    }

    // 10. 解析JSON内容
    QJsonParseError parseError;
    QJsonDocument jsonDoc = QJsonDocument::fromJson(jsonFile.readAll(), &parseError);
    jsonFile.close();

    if (parseError.error != QJsonParseError::NoError) {
        QMessageBox::critical(this, "JSON解析错误", "解析失败:\n" + parseError.errorString());
        return;
    }

    // 11. 验证JSON结构（确保包含"pose"数组）
    if (!jsonDoc.isObject()) {
        QMessageBox::critical(this, "数据错误", "JSON根节点不是对象");
        return;
    }

    QJsonObject rootObj = jsonDoc.object();
    if (!rootObj.contains("pose") || !rootObj["pose"].isArray()) {
        QMessageBox::critical(this, "数据错误", "JSON中不存在有效的'pose'数组");
        return;
    }

    QJsonArray poseArray = rootObj["pose"].toArray();

    // 12. 检查索引有效性（imageIndex对应pose数组的二级对象）
    if (imageIndex >= poseArray.size()) {
        QMessageBox::critical(this, "索引错误", QString("imageIndex超出范围\n有效范围: 0~%1, 当前值: %2").arg(poseArray.size()-1).arg(imageIndex));
        return;
    }

    // 13. 删除对应二级对象（pose数组中的第imageIndex个元素）
    poseArray.removeAt(imageIndex);
    rootObj["pose"] = poseArray;
    jsonDoc.setObject(rootObj);

    // 14. 写回修改后的JSON文件
    if (!jsonFile.open(QIODevice::WriteOnly | QIODevice::Text | QIODevice::Truncate)) {
        QMessageBox::critical(this, "文件错误", "无法写入JSON文件:\n" + jsonFile.errorString());
        return;
    }
    jsonFile.resize(0);
    jsonFile.write(jsonDoc.toJson(QJsonDocument::Indented)); // 保留缩进格式
    jsonFile.close();

    // 删除对应的图片文件
    bool imageDeleted = false;
    if (QFile::exists(currentImagePath)) {
        imageDeleted = QFile::remove(currentImagePath);
        if (imageDeleted) {
            LOGDEBUG << "成功删除图片文件:" << currentImagePath;
        } else {
            LOGDEBUG << "删除图片文件失败:" << currentImagePath;
        }
    }

    // 15. 操作成功反馈
    QString message = QString("已删除JSON中第 %1 帧\n").arg(imageIndex);
    if (imageDeleted) {
        message += QString("并成功删除对应图像: %1").arg(QFileInfo(currentImagePath).fileName());
        img2ImageList.removeOne(currentImagePath);
    } else {
        message += QString("但删除图像失败: %1\n请检查文件权限或文件是否被占用").arg(QFileInfo(currentImagePath).fileName());
    }
    QMessageBox::information(this, "操作结果", message);
    ui->Imglabel->clear(); // 清除显示的图像

}


void MainWindow::updateImgList()
{
    currentImagePath = ui->le_pixname->text();
    // 1. 定义img2文件夹路径（使用项目相对路径）
    // QString sourceFilePath = __FILE__;
    // QFileInfo fileInfo(sourceFilePath);
    // QString sourceFileDir = fileInfo.absolutePath();
    QString img2FolderPath = sourceFileDir + "\\img2";
    QDir img2Dir(img2FolderPath);

    // 2. 检查文件夹是否存在
    if (!img2Dir.exists()) {
        LOGDEBUG << "错误：img2文件夹不存在，路径:" << img2FolderPath;
        QMessageBox::critical(nullptr, "初始化失败", "img2文件夹不存在:\n" + img2FolderPath);
        return;
    }

    // 3. 基于初始顺序过滤当前存在的文件
    img2ImageList.clear();
    foreach (const QString& fileName, m_img2InitialOrder) {
        QString filePath = img2Dir.filePath(fileName);
        if (QFile::exists(filePath)) {
            img2ImageList.append(filePath);
        }
    }

    // 检查图像列表是否为空
    if (img2ImageList.isEmpty()) {
        QMessageBox::warning(this, "警告", "img2文件夹中未找到任何图像文件");
        return;
    }

    // 4. 计算当前图像在原始列表中的索引
    // 尝试精确匹配
    imageIndex = img2ImageList.indexOf(currentImagePath);
    
    // 如果精确匹配失败，尝试路径规范化后的匹配
    if (imageIndex == -1) {
        // 规范化当前图像路径
        QString normalizedPath = QDir::toNativeSeparators(currentImagePath);
        
        // 遍历img2ImageList进行模糊匹配
        for (int i = 0; i < img2ImageList.size(); i++) {
            QString listPath = QDir::toNativeSeparators(img2ImageList[i]);
            
            // 检查文件名是否相同（忽略路径部分）
            if (QFileInfo(normalizedPath).fileName() == QFileInfo(listPath).fileName()) {
                imageIndex = i;
                break;
            }
        }
        
        // 如果模糊匹配也失败，添加到列表
        if (imageIndex == -1) {
            // 添加当前图片路径到列表
            img2ImageList.append(currentImagePath);
            imageIndex = img2ImageList.size() - 1;
            
            ui->te_show->appendPlainText(QTime::currentTime().toString("hh:mm:ss") + " 警告：未在帧序列中找到当前图像，已自动添加到列表末尾，索引：" + QString::number(imageIndex));
        } else {
            ui->te_show->appendPlainText(QTime::currentTime().toString("hh:mm:ss") + " 提示：通过文件名匹配找到了当前图像，索引：" + QString::number(imageIndex));
        }
    }
    
    LOGDEBUG << "当前帧位次" << imageIndex;
    ui->le_ImgIndex->setText(QString::number(imageIndex));
}

void MainWindow::on_pb_prevpix_clicked()
{
    if (img2ImageList.isEmpty()) {
        updateImgList(); // 调用现有初始化函数
        if (img2ImageList.isEmpty()) {
            QMessageBox::warning(this, "提示", "没有找到图像文件");
            return;
        }
    }

    // 计算前一张索引（循环显示）
    imageIndex = (imageIndex - 1 + img2ImageList.size()) % img2ImageList.size();
    ui->le_ImgIndex->setText(QString::number(imageIndex));
    updateCurrentImage();
}


void MainWindow::on_pb_nextpix_clicked()
{
    if (img2ImageList.isEmpty()) {
        updateImgList(); // 调用现有初始化函数
        if (img2ImageList.isEmpty()) {
            QMessageBox::warning(this, "提示", "没有找到图像文件");
            return;
        }
    }

    // 计算后一张索引（循环显示）
    imageIndex = (imageIndex + 1 + img2ImageList.size()) % img2ImageList.size();
    ui->le_ImgIndex->setText(QString::number(imageIndex));
    updateCurrentImage();
}

void MainWindow::onCheckBoxStateChanged(int state)
{
    // 仅处理选中状态的变化
    if (state == Qt::Checked)
    {
        // 获取发送信号的Checkbox对象
        QCheckBox *senderCheckBox = qobject_cast<QCheckBox*>(sender());
        if (!senderCheckBox) return;

        // 取消其他两个Checkbox的选中状态
        if (senderCheckBox == ui->cb_bottom)
        {
            ui->cb_premid->setChecked(false);
            ui->cb_mid->setChecked(false);
            ui->cb_cover->setChecked(false);
            ui->cb_sbottom->setChecked(false);
        }
        else if (senderCheckBox == ui->cb_sbottom)
        {
            ui->cb_premid->setChecked(false);
            ui->cb_mid->setChecked(false);
            ui->cb_cover->setChecked(false);
            ui->cb_bottom->setChecked(false);
        }
        else if (senderCheckBox == ui->cb_premid)
        {
            ui->cb_mid->setChecked(false);
            ui->cb_cover->setChecked(false);
            ui->cb_bottom->setChecked(false);
            ui->cb_sbottom->setChecked(false);
        }
        else if (senderCheckBox == ui->cb_mid)
        {
            ui->cb_premid->setChecked(false);
            ui->cb_cover->setChecked(false);
            ui->cb_bottom->setChecked(false);
            ui->cb_sbottom->setChecked(false);
        }
        else if (senderCheckBox == ui->cb_cover)
        {
            ui->cb_premid->setChecked(false);
            ui->cb_bottom->setChecked(false);
            ui->cb_mid->setChecked(false);
            ui->cb_sbottom->setChecked(false);
        }
    }
}

void MainWindow::onCheckBoxStateChanged2(int state)
{
    // 仅处理选中状态的变化
    if (state == Qt::Checked)
    {
        // 获取发送信号的Checkbox对象
        QCheckBox *senderCheckBox = qobject_cast<QCheckBox*>(sender());
        if (!senderCheckBox) return;

        // 取消其他两个Checkbox的选中状态
        if (senderCheckBox == ui->cb_bottom_2)
        {
            ui->cb_premid_2->setChecked(false);
            ui->cb_mid_2->setChecked(false);
            ui->cb_cover_2->setChecked(false);
            ui->cb_sbottom_2->setChecked(false);
        }
        else if (senderCheckBox == ui->cb_sbottom_2)
        {
            ui->cb_premid_2->setChecked(false);
            ui->cb_mid_2->setChecked(false);
            ui->cb_cover_2->setChecked(false);
            ui->cb_bottom_2->setChecked(false);
        }
        else if (senderCheckBox == ui->cb_premid_2)
        {
            ui->cb_mid_2->setChecked(false);
            ui->cb_cover_2->setChecked(false);
            ui->cb_bottom_2->setChecked(false);
            ui->cb_sbottom_2->setChecked(false);
        }
        else if (senderCheckBox == ui->cb_mid_2)
        {
            ui->cb_premid_2->setChecked(false);
            ui->cb_cover_2->setChecked(false);
            ui->cb_bottom_2->setChecked(false);
            ui->cb_sbottom_2->setChecked(false);
        }
        else if (senderCheckBox == ui->cb_cover_2)
        {
            ui->cb_premid_2->setChecked(false);
            ui->cb_bottom_2->setChecked(false);
            ui->cb_mid_2->setChecked(false);
            ui->cb_sbottom_2->setChecked(false);
        }
    }
}

void MainWindow::onCheckBoxStateChanged3(int state)
{
    // 仅处理选中状态的变化
    if (state == Qt::Checked)
    {
        // 获取发送信号的Checkbox对象
        QCheckBox *senderCheckBox = qobject_cast<QCheckBox*>(sender());
        if (!senderCheckBox) return;

        // 取消其他两个Checkbox的选中状态
        if (senderCheckBox == ui->cb_typeV)
        {
            ui->cb_typeLl->setChecked(false);
            ui->cb_typeLr->setChecked(false);
        }
        else if (senderCheckBox == ui->cb_typeLl)
        {
            ui->cb_typeV->setChecked(false);
            ui->cb_typeLr->setChecked(false);
        }
        else if (senderCheckBox == ui->cb_typeLr)
        {
            ui->cb_typeV->setChecked(false);
            ui->cb_typeLl->setChecked(false);
        }
    }
}

void MainWindow::onCheckBoxStateChanged4(int state)
{
    // 仅处理选中状态的变化
    if (state == Qt::Checked)
    {
        // 获取发送信号的Checkbox对象
        QCheckBox *senderCheckBox = qobject_cast<QCheckBox*>(sender());
        if (!senderCheckBox) return;

        // 取消其他两个Checkbox的选中状态
        if (senderCheckBox == ui->cb_V)
        {
            ui->cb_Ll->setChecked(false);
            ui->cb_Lr->setChecked(false);
        }
        else if (senderCheckBox == ui->cb_Ll)
        {
            ui->cb_V->setChecked(false);
            ui->cb_Lr->setChecked(false);
        }
        else if (senderCheckBox == ui->cb_Lr)
        {
            ui->cb_V->setChecked(false);
            ui->cb_Ll->setChecked(false);
        }
    }
}

void MainWindow::onCheckBoxStateChanged5(int state)
{
    // 仅处理选中状态的变化
    if (state == Qt::Checked)
    {
        // 获取发送信号的Checkbox对象
        QCheckBox *senderCheckBox = qobject_cast<QCheckBox*>(sender());
        if (!senderCheckBox) return;

        // 取消其他两个Checkbox的选中状态
        if (senderCheckBox == ui->cb_sine)
        {
            ui->cb_zigzag->setChecked(false);
        }
        else if (senderCheckBox == ui->cb_zigzag)
        {
            ui->cb_sine->setChecked(false);
        }
    }
}

void MainWindow::onCheckBoxStateChanged6(int state)
{
    // 仅处理选中状态的变化
    if (state == Qt::Checked)
    {
        // 获取发送信号的Checkbox对象
        QCheckBox *senderCheckBox = qobject_cast<QCheckBox*>(sender());
        if (!senderCheckBox) return;

        // 取消其他两个Checkbox的选中状态
        if (senderCheckBox == ui->cb_midstrait)
        {
            ui->cb_lftstrait->setChecked(false);
            ui->cb_rgtstrait->setChecked(false);
            ui->cb_midline->setChecked(true);
            ui->cb_round->setChecked(false);

        }
        else if (senderCheckBox == ui->cb_lftstrait)
        {
            ui->cb_rgtstrait->setChecked(false);
            ui->cb_midstrait->setChecked(false);
            ui->cb_rgtline->setChecked(true);
            ui->cb_round->setChecked(false);
            ui->cb_V->setChecked(true);
        }
        else if (senderCheckBox == ui->cb_rgtstrait)
        {
            ui->cb_lftstrait->setChecked(false);
            ui->cb_midstrait->setChecked(false);
            ui->cb_lftline->setChecked(true);
            ui->cb_V->setChecked(true);
            ui->cb_round->setChecked(false);
        }
        else if (senderCheckBox == ui->cb_round)
        {
            ui->cb_rgtstrait->setChecked(false);
            ui->cb_lftstrait->setChecked(false);
            ui->cb_midstrait->setChecked(false);
            ui->cb_midline->setChecked(true);
            QMessageBox::information(this,"环缝","务必选择搭接形式！");
        }
    }
}

void MainWindow::onCheckBoxStateChanged7(int state)
{
    // 仅处理选中状态的变化
    if (state == Qt::Checked)
    {
        // 获取发送信号的Checkbox对象
        QCheckBox *senderCheckBox = qobject_cast<QCheckBox*>(sender());
        if (!senderCheckBox) return;

        // 取消其他两个Checkbox的选中状态
        if (senderCheckBox == ui->cb_midline)
        {
            ui->cb_lftline->setChecked(false);
            ui->cb_rgtline->setChecked(false);
        }
        else if (senderCheckBox == ui->cb_lftline)
        {
            ui->cb_midline->setChecked(false);
            ui->cb_rgtline->setChecked(false);
        }
        else if (senderCheckBox == ui->cb_rgtline)
        {
            ui->cb_midline->setChecked(false);
            ui->cb_lftline->setChecked(false);
        }
    }
}

void MainWindow::onCheckBoxStateChanged8(int state)
{    // 仅处理选中状态的变化
    if (state == Qt::Checked)
    {
        // 获取发送信号的Checkbox对象
        QCheckBox *senderCheckBox = qobject_cast<QCheckBox*>(sender());
        if (!senderCheckBox) return;

        // 取消其他两个Checkbox的选中状态
        if (senderCheckBox == ui->cb_midline_2)
        {
            ui->cb_lftline_2->setChecked(false);
            ui->cb_rgtline_2->setChecked(false);
        }
        else if (senderCheckBox == ui->cb_lftline_2)
        {
            ui->cb_midline_2->setChecked(false);
            ui->cb_rgtline_2->setChecked(false);
        }
        else if (senderCheckBox == ui->cb_rgtline_2)
        {
            ui->cb_midline_2->setChecked(false);
            ui->cb_lftline_2->setChecked(false);
        }
    }}

void MainWindow::onCheckBoxStateChanged9(int state)
{
    if (state == Qt::Checked)
    {
        // 获取发送信号的Checkbox对象
        QCheckBox *senderCheckBox = qobject_cast<QCheckBox*>(sender());
        if (!senderCheckBox) return;

        if(senderCheckBox == ui->cb_plus90)
        {
            ui->cb_mi90->setChecked(false);
        }
        else if(senderCheckBox == ui->cb_mi90)
        {
            ui->cb_plus90->setChecked(false);
        }

        if(senderCheckBox == ui->cb_forward)
        {
            ui->cb_stward->setChecked(false);
            ui->cb_bkward->setChecked(false);
        }
        else if(senderCheckBox == ui->cb_stward)
        {
            ui->cb_forward->setChecked(false);
            ui->cb_bkward->setChecked(false);
        }
        else if(senderCheckBox == ui->cb_bkward)
        {
            ui->cb_forward->setChecked(false);
            ui->cb_stward->setChecked(false);
        }

        if(senderCheckBox == ui->cb_frombgin)
        {
            ui->cb_fromlast->setChecked(false);
        }
        else if(senderCheckBox == ui->cb_fromlast)
        {
            ui->cb_frombgin->setChecked(false);
        }
    }
}

void MainWindow::onCheckBoxStateChanged10(int state)
{
    if (state == Qt::Checked)
    {
        // 获取发送信号的Checkbox对象
        QCheckBox *senderCheckBox = qobject_cast<QCheckBox*>(sender());
        if (!senderCheckBox) return;

        if(senderCheckBox == ui->cb_DN200){
            ui->cb_DN300->setChecked(false);
            ui->cb_DN400->setChecked(false);
        }else if(senderCheckBox == ui->cb_DN300){
            ui->cb_DN200->setChecked(false);
            ui->cb_DN400->setChecked(false);
        }else if(senderCheckBox == ui->cb_DN400){
            ui->cb_DN200->setChecked(false);
            ui->cb_DN300->setChecked(false);
        }
    }
}

void MainWindow::on_pb_erase_clicked()
{
    // 获取当前显示的图片路径
    QString currentFilePath = ui->le_pixname->text();
    if (currentFilePath.isEmpty()) {
        QMessageBox::warning(this, "警告", "未加载任何图片");
        return;
    }

    // 提取文件名
    QFileInfo fileInfo(currentFilePath);
    QString fileName = fileInfo.fileName();

    // 构建原图路径(img文件夹)和目标路径(img2文件夹)
    // QString sourceFilePath = __FILE__;
    // QFileInfo srcFileInfo(sourceFilePath);
    // QString sourceFileDir = srcFileInfo.absolutePath();
    QString originalImagePath = sourceFileDir + "\\img\\" + fileName;
    QString targetImagePath = sourceFileDir + "\\img2\\" + fileName;

    // 检查原图是否存在
    if (!QFile::exists(originalImagePath)) {
        QMessageBox::critical(this, "错误", "原图不存在: " + originalImagePath);
        return;
    }

    // 删除目标文件(如果存在)并复制原图
    if (QFile::exists(targetImagePath)) {
        if (!QFile::remove(targetImagePath)) {
            QMessageBox::critical(this, "错误", "无法删除现有标记图片");
            return;
        }
    }

    if (QFile::copy(originalImagePath, targetImagePath)) {
        //QMessageBox::information(this, "成功", "标记已清除");
        updateImgList();
        // 重新加载并显示图片
        QImage image(targetImagePath);
        if (!image.isNull()) {
            QPixmap pixmap = QPixmap::fromImage(image.scaled(
                QSize(640, 512),
                Qt::IgnoreAspectRatio,
                Qt::SmoothTransformation
                ));
            ui->Imglabel->setPixmap(pixmap);
            ui->Imglabel->setAlignment(Qt::AlignCenter);
        }
    } else {
        QMessageBox::critical(this, "错误", "无法复制原图到目标位置");
    }
}






/***全局曲线拟合--方法2***/
vector<int> MainWindow::detectCornerPoints(const vector<cv::Point>& points)
{
    vector<int> cornerIndices;
    if (points.size() < 10) return cornerIndices;

    vector<float> angleChanges;
    for (int i = 0; i < 5; ++i) {
        angleChanges.push_back(0.0f);
    }
    for (size_t i = 5; i < points.size()-5; ++i) {  // 5点间隔
        cv::Point2f v1 = points[i] - points[i-5];
        cv::Point2f v2 = points[i+5] - points[i];
        float angle = acos(v1.dot(v2)/(norm(v1)*norm(v2)+1e-6));
        angleChanges.push_back(fabs(angle));
        LOGDEBUG << i << " " << angle;
    }
    for (int i = 0; i < 5; ++i) {
        angleChanges.push_back(0.0f);
    }

    // 自适应阈值计算
    float mean = accumulate(angleChanges.begin(), angleChanges.end(), 0.0f)/angleChanges.size();
    float stddev = sqrt(accumulate(angleChanges.begin(), angleChanges.end(), 0.0f,
        [mean](float acc, float val) { return acc + pow(val - mean, 2); })/angleChanges.size());
    float threshold = mean + 1.2* stddev;
    // 获取候选拐点
    vector<pair<int, float>> candidates;
    for (size_t i = 0; i < angleChanges.size(); ++i) {
        if (angleChanges[i] > threshold) {
            candidates.emplace_back(i, angleChanges[i]); // 还原索引
        }
    }

    // 非极大值抑制
    sort(candidates.begin(), candidates.end(), [](const auto& a, const auto& b) { return a.second > b.second; });
    vector<int> selected;
    for (const auto& cand : candidates) {
        selected.push_back(cand.first);
        if (selected.size() >= 6) break; // 最多选择6个点
    }

    // 按x坐标排序
    sort(selected.begin(), selected.end(), [&points](int a, int b) { return points[a].x < points[b].x; });
    return selected;
}

void MainWindow::polyfit(const cv::Mat& x, const cv::Mat& y, int degree, cv::Mat& coeffs) {
    CV_Assert(x.rows == y.rows && x.cols == 1 && y.cols == 1);
    CV_Assert(degree >= 1 && degree <= x.rows - 1);

    int n = x.rows;
    int m = degree + 1;
    cv::Mat A(n, m, CV_64F);

    // 构造范德蒙矩阵
    for (int i = 0; i < n; ++i) {
        double xi = x.at<float>(i);
        double* row = A.ptr<double>(i);
        for (int j = 0; j < m; ++j) {
            row[j] = pow(xi, j);
        }
    }

    // 使用SVD分解求解最小二乘问题
    cv::solve(A, y, coeffs, cv::DECOMP_SVD);

    // 翻转系数顺序以匹配[x³, x², x, 常数项]格式
    cv::flip(coeffs, coeffs, 0);
}

void MainWindow::fitSingleSegmentCurve(const vector<cv::Point>& pts, cv::Vec4f& temp_coeffs, int& best_degree) {
    if (pts.size() < 2) return; // 至少需要2个点进行拟合
    best_degree = 1; // 默认最低阶数
    float min_aic = INFINITY;  // 初始化为正无穷大
    cv::Vec4f best_coeffs = {0, 0, 0, 0};

    // 尝试1-3阶曲线拟合
    for (int degree = 1; degree <= 3; ++degree) {
        // 确保有足够的点进行拟合（阶数+1个点）
        if (pts.size() < degree + 1) continue;

        cv::Mat coeffs;
        cv::Mat x(pts.size(), 1, CV_32F);
        cv::Mat y(pts.size(), 1, CV_32F);
        for (size_t i = 0; i < pts.size(); ++i) {
            x.at<float>(i) = pts[i].x;
            y.at<float>(i) = pts[i].y;
        }

        // 执行多项式拟合
        polyfit(x, y, degree, coeffs);

        // 计算当前阶数的拟合误差
        float current_error = 0;
        cv::Vec4f current_coeffs = {0, 0, 0, 0};
        // 系数填充 - 从后往前对齐，确保常数项在最后一位
        int start_index = 4 - coeffs.rows; // 计算起始索引
        for (int i = 0; i < coeffs.rows; ++i) {
            current_coeffs[start_index + i] = coeffs.at<double>(i); // 系数对齐
        }

        // 计算误差和
        for (size_t i = 0; i < pts.size(); ++i) {
            float x_val = pts[i].x;
            float y_val;
            // 根据当前拟合阶数计算多项式值
            switch(degree) {
                case 1: {// 一阶直线: ay = bx + c → y = (b/a)x + (c/a)
                    // 使用后三个系数[a, b, c]，其中a=current_coeffs[1], b=current_coeffs[2], c=current_coeffs[3]
                    float a = current_coeffs[1];
                    float b = current_coeffs[2];
                    float c = current_coeffs[3];
                    y_val = (b * x_val + c) / a; // 求解y
                    break;}
                case 2: // 二次曲线: y = ax² + bx + c (a=current_coeffs[1], b=current_coeffs[2], c=current_coeffs[3])
                    y_val = current_coeffs[1] * x_val*x_val + current_coeffs[2] * x_val + current_coeffs[3];
                    break;
                case 3: // 三次曲线: y = ax³ + bx² + cx + d
                    y_val = current_coeffs[0] * x_val*x_val*x_val + current_coeffs[1] * x_val*x_val + current_coeffs[2] * x_val + current_coeffs[3];
                    break;
                default: // 默认为线性
                    y_val = current_coeffs[0] * x_val*x_val*x_val + current_coeffs[1] * x_val*x_val + current_coeffs[2] * x_val + current_coeffs[3];
            }
            current_error += abs(y_val - pts[i].y);
        }

        // 使用AIC准则选择最优模型（平衡拟合优度和复杂度）
        float aic = 2*degree + 2*log(current_error);
        if (aic < min_aic || (abs(aic - min_aic) < 1e-6 && degree < best_degree)) {
            min_aic = aic;  // 存储最小AIC值而非误差
            best_degree = degree;
            best_coeffs = current_coeffs;
        }
    }

    temp_coeffs = best_coeffs;

}

//拟合函数
vector<MainWindow::Line> MainWindow::fitGlobalWeldCurve(vector<cv::Point>& D, vector<vector<cv::Point>>& D_vec) {
    float t = 3.0;
    // 定义内点阈值 t
    int Nf = 200, min_point = 5;
    // 定义迭代次数 Nf 和最小点数 min_point(拟合直线所需的最小点数)
    if (D.size() < 4) return {};
    vector<MainWindow::Line> lines;
    vector<int> x_min;
    vector<int> corners = detectCornerPoints(D);
    LOGDEBUG << "角点索引顺序:" << corners;
    for (auto idx : corners) {
        LOGDEBUG << "x坐标:" << D[idx].x;
    }
    int prev = 0;
    vector<vector<cv::Point>> CurvePoints;
    // 处理每个角点之间的线段
    for (size_t i = 0; i < corners.size()+1; ++i) {
        int curr = corners[i];
        if (curr > prev) {
            vector<cv::Point> segment(D.begin() + prev, D.begin() + curr + 1);
            CurvePoints.push_back(segment);
        }
        prev = curr;
    }
    int index = 0;
    while (D.size() >= min_point && index < corners.size()+1) {
        LOGDEBUG << D.size();
        vector<Point> D_; // 定义一个向量 D_，用于存储当前拟合直线的内点
        vector<Point> D_next; // 定义一个向量 D_next，用于存储下一次迭代的点集
        MainWindow::Line line_best;
        int degree = 1;
        cv::Vec4f coeffs = {0, 0, 0, 0};

        for (int inter = 0; inter < Nf; ++inter) {
            MainWindow::Line line_temp; // 定义一个 Line 结构体变量 line_temp，用于存储当前迭代线
            // 对这一分段进行拟合
            fitSingleSegmentCurve(CurvePoints[index], coeffs, degree);
            line_temp.curve_degree = degree;
            switch(degree){
                case 1:
                    line_temp.a = coeffs[1];
                    line_temp.b = coeffs[2];
                    line_temp.c = coeffs[3];
                    line_temp.d = 0;
                    line_temp.is_curve = false;
                    break;
                case 2:
                    line_temp.a = coeffs[1];
                    line_temp.b = coeffs[2];
                    line_temp.c = coeffs[3];
                    line_temp.d = 0;
                    line_temp.is_curve = true;
                    break;
                case 3:
                    line_temp.a = coeffs[0];
                    line_temp.b = coeffs[1];
                    line_temp.c = coeffs[2];
                    line_temp.d = coeffs[3];
                    line_temp.is_curve = true;
                    break;
            }
            if(update_D_(CurvePoints[index], D_, D_next, line_temp, t)){
                line_best.a = line_temp.a;
                line_best.b = line_temp.b;
                line_best.c = line_temp.c;
                line_best.d = line_temp.d;
                line_best.is_curve = line_temp.is_curve;
                line_best.curve_degree = line_temp.curve_degree;
            }
        }
        // 按x轴坐标从小到大排序点序列
        std::sort(D_.begin(), D_.end(), [](const cv::Point& a, const cv::Point& b) {
            return a.x < b.x;
        });
        D_vec.emplace_back(D_);
        lines.emplace_back(line_best);
        ++index;
    }
    return lines;
}

void MainWindow::on_pb_FROSAC_2_clicked()
{
    m_img2InitialOrder.clear();
    // 定义图片目录路径
    fs::path imageDir = "D:\\Qtfiles\\ModbusWieldTest_exe_4\\img";
    if (!fs::exists(imageDir) || !fs::is_directory(imageDir)) {
        cerr << "指定的图片目录不存在!" << endl;
        return;
    }

    // 清空保存目录下的所有图片
    QDir dir("D:\\Qtfiles\\ModbusWieldTest_exe_4\\img2");
    if (dir.exists()) {
        QStringList files = dir.entryList(QDir::Files);
        foreach(QString file, files) {
            dir.remove(file);
        }
        LOGDEBUG << "Cleared all images in img2 directory";
    }

    QDir preprocessDir("D:/QTfiles/ModbusWieldTest_exe_4/preprocess_img");
    if (preprocessDir.exists()) {
        // 获取所有子目录（排除.和..）
        QStringList subDirs = preprocessDir.entryList(QDir::Dirs | QDir::NoDotAndDotDot);
        foreach (QString subDirName, subDirs) {
            QDir subDir(preprocessDir.filePath(subDirName));
            // 递归删除子目录及其所有内容
            if (subDir.removeRecursively()) {
                LOGDEBUG << "Deleted subdirectory: " << subDirName;
            } else {
                LOGDEBUG << "Failed to delete subdirectory: " << subDirName;
            }
        }
        LOGDEBUG << "Cleared all subdirectories in preprocess_img directory";
    }

    nlohmann::json_abi_v3_12_0::json outputJson;
    outputJson["pose"] = nlohmann::json_abi_v3_12_0::json::array();
    //vector<vector<double>> poses; // 定义用于存储位姿信息的变量

    // 遍历目录中的所有图片
    for (const auto& entry : fs::directory_iterator(imageDir)) {
        if (entry.is_regular_file() && (entry.path().extension() == ".png" || entry.path().extension() == ".jpg" || entry.path().extension() == ".jpeg")) {
            // 读取图像
            Mat original = imread(entry.path().string(), IMREAD_COLOR);
            if (original.empty()) {
                cerr << "无法加载图像: " << entry.path().string() << endl;
                continue;
            }
            std::string imagePath = entry.path().string();
            // 提取文件名中的位姿信息
            QString fileName = QString::fromStdWString(entry.path().stem().wstring());
            LOGDEBUG <<"文件名：" <<fileName;
            QStringList poseList = fileName.split(',');
            cv::Point2f lt, rt, lb, rb;
            bool validpose = false;
            bool validjson = false;
            vector<double> currentpose;
            vector<vector<Point>> D_vec;
            vector<cv::Point> D = frosac_preprocess(original, fileName);
            // 使用全局拟合函数(已集成策略切换)
            vector<Line> lines = fitGlobalWeldCurve(D, D_vec);
            int lineCount = lines.size();
            if(lineCount > 11){
                continue;
            }

            auto compareX = [](const cv::Point& a, const cv::Point& b) { return a.x < b.x; };
            //以下V口焊缝与搭接分类，对于V口，包含四条、三条直线两种情况
            //对于搭接，可能需对3个点进行另外处理，包含两条直线、三条直线两种情况
            if(lines.size()>=4){
                // lt = 第一条和第二条曲线交点
                lt = computeIntersection(lines[0], lines[1]);
                // rt = 倒数第二条和最后一条曲线交点

                rt = computeIntersection(lines[lineCount-2], lines[lineCount-1]);
                // rb = 倒数第二条曲线起点（已按x排序，取第一个点）
                rb = static_cast<cv::Point2f>(D_vec[lineCount-2].front());
                // lb = 第二条曲线终点（已按x排序，取最后一个点）
                lb = static_cast<cv::Point2f>(D_vec[1].back());
            } else if(lines.size()==3){
                if(ui->cb_Ll->isChecked() || ui->cb_Lr->isChecked()){
                    cv::Point2f L = D_vec[0].back();
                    cv::Point2f R = D_vec[2].front();
                    if(L.y > R.y){
                        lt = D_vec[0][D_vec[0].size()-1-D_vec[1].size()];
                        lb = L;
                        rt = R;
                        rb = lb;
                    }else{
                        lt = L;
                        lb = R;
                        rt = D_vec[2][0+D_vec[1].size()];
                        rb = lb;
                    }
                }else{
                    cv::Point2f inter = computeIntersection(lines[2], lines[1]);
                    lt = computeIntersection(lines[0], lines[1]);
                    //lb = D_vec[1].back().y< inter.y ?D_vec[1].back():D_vec[1][D_vec[1].size()-20];
                    lb = static_cast<cv::Point2f>(D_vec[1].back());
                    rt = static_cast<cv::Point2f>(D_vec[2].front());
                    //rb = D_vec[2].front().y<inter.y?D_vec[2].front() :D_vec[2][20];
                    rb = lb;
                }
            }else if(lines.size()==2){
                std::sort(D_vec[0].begin(),D_vec[0].end(),compareX);
                std::sort(D_vec[1].begin(),D_vec[1].end(),compareX);
                cv::Point2f L = D_vec[0].back();
                cv::Point2f R = D_vec[1].front();
                if(L.y>R.y){
                    lt = D_vec[0][D_vec[0].size()-1-int(cv::norm(L-R))];
                    lb = L;
                    rt = R;
                    rb = lb;
                }else{
                    lt = L;
                    lb = R;
                    rt = D_vec[1][0+int(cv::norm(L-R))];
                    rb = lb;
                }
            }
            if (!(1280>lb.x && 1024 > lb.y && 1280 >rb.x  && 1024 >rb.y &&lb.x > 0 && lb.y > 0 && rb.x > 0 && rb.y > 0)){
                continue;
            }




            LOGDEBUG<<"图片位姿"<<poseList;
            double x = poseList[0].toDouble();
            double y = poseList[1].toDouble();
            double z = poseList[2].toDouble();
            double Rx = poseList[3].toDouble();
            double Ry = poseList[4].toDouble();
            double Rz = poseList[5].toDouble();
            QVector3D base_coord(x * 1000, y * 1000, z * 1000);
            //currentpose = {x, y, z, Rx, Ry, Rz};

            nlohmann::json currentPoseGroup = nlohmann::json::array();

            auto isValidPoint = [&](const cv::Point2f& pt){
                return (pt.x > 0 && pt.y > 0 && pt.x < 1280 && pt.y < 1024);
            };

            // 转换并存储四个点 =======================
            auto convertAndAddPoint = [&](const cv::Point2f& pt, const std::string& label) {
                if (isValidPoint(pt)) {
                    // 转换像素坐标为空间坐标
                    QString result = ptworld->pt2World(pt.x, pt.y, base_coord, Rx, Ry, Rz);

                    // 解析结果并转换为米单位
                    QStringList coords = result.remove("(").remove(")").split(",");
                    if (coords.size() == 3) {
                        double x = coords[0].toDouble() / 1000.0;
                        double y = coords[1].toDouble() / 1000.0;
                        double z = coords[2].toDouble() / 1000.0;

                        // 创建点数据: [x, y, z, Rx, Ry, Rz, label]
                        nlohmann::json pointData = nlohmann::json::array();
                        pointData.push_back(x);
                        pointData.push_back(y);
                        pointData.push_back(z);
                        pointData.push_back(Rx);
                        pointData.push_back(Ry);
                        pointData.push_back(Rz);
                        pointData.push_back(label);

                        currentPoseGroup.push_back(pointData);
                    }
                }
            };

            // 转换四个点
            convertAndAddPoint(lt, "LT");
            convertAndAddPoint(rt, "RT");
            convertAndAddPoint(lb, "LB");
            convertAndAddPoint(rb, "RB");

            // 如果成功转换了所有四个点，添加到JSON
            if (currentPoseGroup.size() == 4) {
                auto pixelTo3D = [&](const cv::Point2f& pt) -> std::optional<cv::Point3d>
                {
                    if (pt.x <= 0 || pt.y <= 0 || pt.x >= 1280 || pt.y >= 1024)
                        return std::nullopt;

                    QString q = ptworld->pt2World(pt.x, pt.y, base_coord, Rx, Ry, Rz);
                    QStringList c = q.remove('(').remove(')').split(',');
                    if (c.size() != 3) return std::nullopt;

                    return cv::Point3d(c[0].toDouble() / 1000.0,
                                       c[1].toDouble() / 1000.0,
                                       c[2].toDouble() / 1000.0);
                };
                //第二部分写入的方法
                auto appendPose = [&](const cv::Point3d& p3, const std::string& label)
                {
                    nlohmann::json j = { p3.x, p3.y, p3.z, Rx, Ry, Rz, label };
                    currentPoseGroup.push_back(std::move(j));
                };
                //转换
                std::optional<cv::Point3d> lt3 = pixelTo3D(lt);
                std::optional<cv::Point3d> rt3 = pixelTo3D(rt);
                std::optional<cv::Point3d> lb3 = pixelTo3D(lb);
                std::optional<cv::Point3d> rb3 = pixelTo3D(rb);
                //保证和原来的代码一致，改个名
                cv::Point3d LT = *lt3;
                cv::Point3d RT = *rt3;
                cv::Point3d LB = *lb3;
                cv::Point3d RB = *rb3;
                //返回都有效的情况下进行放缩
                if (!(!lt3 || !rt3 || !lb3 || !rb3)){
                    //计算两段各自长度，根据搭接类型进行调节
                    double LB2LT = std::sqrt((LB.x-LT.x)*(LB.x-LT.x)+(LB.y-LT.y)*(LB.y-LT.y)+(LB.z-LT.z)*(LB.z-LT.z));
                    double RB2RT = std::sqrt((RB.x-RT.x)*(RB.x-RT.x)+(RB.y-RT.y)*(RB.y-RT.y)+(RB.z-RT.z)*(RB.z-RT.z));
                    if (ui->cb_Ll->isChecked())
                    {
                        // 让 RT-RB 的距离 = LB-LT 的距离
                        double targetLen = LB2LT;
                        double curLen    = RB2RT;
                        if (curLen > 1e-6)          // 避免除零
                        {
                            double scale = targetLen / curLen;
                            RT = RB + (RT - RB) * scale;
                        }
                    }else if (ui->cb_Lr->isChecked())
                    {
                        double targetLen = RB2RT;
                        double curLen    = LB2LT;
                        if (curLen > 1e-6)
                        {
                            double scale = targetLen / curLen;
                            LT = LB + (LT - LB) * scale;
                        }
                    }
                }
                //插入到局部文本
                appendPose(LT, "LT");
                appendPose(RT, "RT");
                appendPose(LB, "LB");
                appendPose(RB, "RB");
                outputJson["pose"].push_back(currentPoseGroup);
                drawGlobalWeldCurve(original, imagePath, lt, rt, lb, rb, D_vec, lines);

            }

        }
    }

    QFile jsonFile(m_jsonFilePath);
    if (jsonFile.open(QIODevice::WriteOnly | QIODevice::Text | QIODevice::Truncate)) {
        jsonFile.resize(0); // 显式清空文件内容
        QTextStream out(&jsonFile);
        out << QString::fromStdString(outputJson.dump(4)) << Qt::endl;
        jsonFile.close();
        LOGDEBUG << "轨迹文件已保存：" <<  m_jsonFilePath;
        LOGDEBUG << "写入 JSON 数据结构: " << outputJson["pose"].size() << " 组位姿数据";
    } else {
        LOGDEBUG << "无法打开轨迹文件：" << m_jsonFilePath;
    }

    // QString sourceFilePath = __FILE__;
    // QFileInfo fileInfo(sourceFilePath);
    // QString sourceFileDir = fileInfo.absolutePath();
    QString img2FolderPath = sourceFileDir + "\\img2";
    QDir img2Dir(img2FolderPath);

    // 2. 检查文件夹是否存在
    if (!img2Dir.exists()) {
        LOGDEBUG << "错误：img2文件夹不存在，路径:" << img2FolderPath;
        QMessageBox::critical(nullptr, "初始化失败", "img2文件夹不存在:\n" + img2FolderPath);
        return;
    }

    // 3. 设置文件过滤规则（仅文件、非符号链接、可读）
    img2Dir.setFilter(QDir::Files | QDir::NoSymLinks | QDir::Readable);

    // 4. 图像格式过滤
    QStringList filters;
    filters << "*.png" << "*.jpg" << "*.jpeg" << "*.bmp" << "*.gif" << "*.tiff" << "*.svg";
    img2Dir.setNameFilters(filters);

    // 5. 获取文件列表（按名称）
    foreach (const QString& fileName, img2Dir.entryList(filters, img2Dir.filter(), QDir::Name)) {
        m_img2InitialOrder.append(img2Dir.filePath(fileName)); // 转换为绝对路径
    }
    img2ImageList = m_img2InitialOrder;


}

/***绘制全局拟合曲线与关键点***/
void MainWindow::drawGlobalWeldCurve(const cv::Mat& image, const std::string& originalImagePath,
                                     cv::Point2f lt, cv::Point2f rt, cv::Point2f lb, cv::Point2f rb,
                                     const vector<vector<cv::Point>>& D_vec, const vector<Line>& lines) {
    // 创建原图的副本用于绘制
    cv::Mat copiedImage = image.clone();

    // 提取原图文件名
    fs::path originalPath(originalImagePath);
    std::string fileName = originalPath.filename().string();

    // 目标文件夹路径（与drawLines保持一致）
    fs::path targetDir("D:\\Qtfiles\\ModbusWieldTest_exe_4\\img2");
    if (!fs::exists(targetDir)) {
        fs::create_directories(targetDir);
    }

    // 绘制全局拟合曲线（红线，线宽2），基于曲线方程和D_vec范围
    if (!D_vec.empty() && !lines.empty()) {
        for (size_t curveIdx = 0; curveIdx < D_vec.size(); ++curveIdx) {
            if (D_vec[curveIdx].empty() || curveIdx >= lines.size()) continue;

            // 获取当前曲线的参数和范围
            const Line& line = lines[curveIdx];
            float minX = D_vec[curveIdx].front().x;
            float maxX = D_vec[curveIdx].back().x;
            if (minX > maxX) std::swap(minX, maxX);

            // 根据曲线类型计算y值（使用lines中的曲线方程）
            auto calculateY = [&](float x) -> float {
                // 添加数值稳定性检查（参照drawLines函数的参数退化处理）
                switch(line.curve_degree) {
                    case 1: // 直线 ay = bx + c
                        // 检查参数退化情况
                        if (std::abs(line.a) < 1e-5) { // a接近0，水平线退化
                            return (-line.c) / line.b; // y = -c/b
                        } else if (std::abs(line.b) < 1e-5) { // b接近0，垂直线退化
                            return 0; // 垂直直线不适合此曲线类型，返回0
                        }
                        return (line.b * x + line.c)/line.a;
                    case 2: // 二次曲线 y = ax² + bx + c
                        // 检查二次项系数是否接近0（退化为一次曲线）
                        if (std::abs(line.a) < 1e-5) {
                            // 退化为一次曲线 y = bx + c
                            return line.b * x + line.c;
                        }
                        return line.a * x * x + line.b * x + line.c;
                    case 3: // 三次曲线 y = ax³ + bx² + cx + d
                        // 检查高次项系数是否接近0（退化情况）
                        if (std::abs(line.a) < 1e-5) {
                            // 退化为二次曲线 y = bx² + cx + d
                            if (std::abs(line.b) < 1e-5) {
                                // 进一步退化为一次曲线 y = cx + d
                                return line.c * x + line.d;
                            }
                            return line.b * x * x + line.c * x + line.d;
                        }
                        return line.a * x * x * x + line.b * x * x + line.c * x + line.d;
                    default: return 0.0f;
                }
            };

            // 根据曲线方程生成点（20个采样点确保平滑）
            vector<Point> curvePoints;
            int sampleCount = 20;
            float step = (maxX - minX) / sampleCount;

            for (int i = 0; i <= sampleCount; ++i) {
                float x = minX + i * step;
                float y = calculateY(x);

                // 添加边界检查（确保点在图像范围内）
                if (x >= 0 && x < image.cols && y >= 0 && y < image.rows) {
                    curvePoints.emplace_back(cvRound(x), cvRound(y));
                }
            }

            // 绘制该曲线段
            if (curvePoints.size() > 1) {
                cv::polylines(copiedImage, curvePoints, false, cv::Scalar(0, 0, 255), 2);
            }
        }
    }
    auto isValidPoint = [&](const cv::Point2f& pt) {
        return pt.x >= 0 && pt.y >= 0 && pt.x < 1280 && pt.y < 1024;
    };

   // 绘制四个关键点（仅在有效时绘制）
    if (isValidPoint(lt)) {
        cv::circle(copiedImage, cv::Point(lt.x, lt.y), 6, cv::Scalar(0, 255, 255), -1);  // 黄色 - lt
        cv::putText(copiedImage, "lt", cv::Point(lt.x + 10, lt.y - 10), cv::FONT_HERSHEY_SIMPLEX, 1.2, cv::Scalar(0, 255, 255), 2);
    }

    if (isValidPoint(rt)) {
        cv::circle(copiedImage, cv::Point(rt.x, rt.y), 6, cv::Scalar(0, 255, 0), -1);    // 绿色 - rt
        cv::putText(copiedImage, "rt", cv::Point(rt.x + 10, rt.y - 10), cv::FONT_HERSHEY_SIMPLEX, 1.2, cv::Scalar(0, 255, 0), 2);
    }

    if (isValidPoint(lb)) {
        cv::circle(copiedImage, cv::Point(lb.x, lb.y), 6, cv::Scalar(255, 0, 0), -1);    // 蓝色 - lb
        cv::putText(copiedImage, "lb", cv::Point(lb.x + 10, lb.y - 10), cv::FONT_HERSHEY_SIMPLEX, 1.2, cv::Scalar(255, 0, 0), 2);
    }

    if (isValidPoint(rb)) {
        cv::circle(copiedImage, cv::Point(rb.x, rb.y), 6, cv::Scalar(255, 0, 255), -1);  // 紫色 - rb
        cv::putText(copiedImage, "rb", cv::Point(rb.x + 10, rb.y - 10), cv::FONT_HERSHEY_SIMPLEX, 1.2, cv::Scalar(255, 0, 255), 2);
    }

    // 保存绘制后的图像
    cv::imwrite((targetDir / fileName).string(), copiedImage);
}

void MainWindow::generateAngleChart(const std::vector<float>& angleChanges, const QString& saveDir, const QString& fileName)
{
    if (angleChanges.empty()) {
        LOGDEBUG << "角度数据为空，无法生成统计图";
        return;
    }

    // 创建保存目录
    QDir dir;
    if (!dir.exists(saveDir) && !dir.mkpath(saveDir)) {
        LOGDEBUG << "无法创建目录: " << saveDir;
        return;
    }

    // 图像绘制参数
    int width = 1200;  // 图像宽度
    int height = 600;  // 图像高度
    int margin = 50;   // 边距
    cv::Mat chart(height, width, CV_8UC3, cv::Scalar(255, 255, 255));

    // 绘制坐标轴
    cv::line(chart, cv::Point(margin, margin), cv::Point(margin, height - margin), cv::Scalar(0, 0, 0), 2);
    cv::line(chart, cv::Point(margin, height - margin), cv::Point(width - margin, height - margin), cv::Scalar(0, 0, 0), 2);

    // 计算数据范围
    float maxAngle = *max_element(angleChanges.begin(), angleChanges.end());
    float minAngle = *min_element(angleChanges.begin(), angleChanges.end());
    float range = maxAngle - minAngle;
    if (range < 1e-6) range = 1e-6;  // 避免除零

    // 绘制数据点和连接线
    cv::Scalar lineColor(0, 0, 255);  // 红色线条
    cv::Scalar pointColor(255, 0, 0); // 蓝色点
    int pointRadius = 3;
    int prevX = -1, prevY = -1;

    for (size_t idx = 0; idx < angleChanges.size(); ++idx) {
        // 数据坐标映射到图像坐标
        int x = margin + (width - 2*margin) * idx / (angleChanges.size() - 1);
        int y = height - margin - (height - 2*margin) * (angleChanges[idx] - minAngle) / range;

        // 绘制连接线
        if (prevX != -1 && prevY != -1) {
            cv::line(chart, cv::Point(prevX, prevY), cv::Point(x, y), lineColor, 1);
        }

        // 绘制数据点
        cv::circle(chart, cv::Point(x, y), pointRadius, pointColor, -1);

        prevX = x;
        prevY = y;
    }

    // 添加标题和标签
    cv::putText(chart, "角度变化统计", cv::Point(width/2 - 80, margin/2 + 10),
                cv::FONT_HERSHEY_SIMPLEX, 0.8, cv::Scalar(0, 0, 0), 2);
    cv::putText(chart, "索引(i)", cv::Point(width/2 - 30, height - margin/2 + 15),
                cv::FONT_HERSHEY_SIMPLEX, 0.6, cv::Scalar(0, 0, 0), 1);
    cv::putText(chart, "角度(弧度)", cv::Point(margin/2 - 40, height/2 + 10),
                cv::FONT_HERSHEY_SIMPLEX, 0.6, cv::Scalar(0, 0, 0), 1, 0, true);

    // 保存图像
    QString savePath = QString("%1/%2").arg(saveDir).arg(fileName);
    cv::imwrite(savePath.toStdString(), chart);
    LOGDEBUG << "角度变化统计图已保存至: " << savePath;
}


void MainWindow::on_pb_clearRoute_clicked()
{
    QDir dir(rootPath2);
    if (!dir.exists()) {
        LOGDEBUG << "文件夹不存在: " << rootPath2;
        return;
    }

    // 获取目录下的所有文件
    QStringList files = dir.entryList(QDir::Files);
    int removedCount = 0;

    // 删除所有文件
    for (const QString &file : files) {
        QString filePath = dir.filePath(file);
        if (QFile::remove(filePath)) {
            removedCount++;
            LOGDEBUG << "已删除文件: " << filePath;
        } else {
            LOGDEBUG << "删除文件失败: " << filePath;
        }
    }

    LOGDEBUG << "成功删除"<< removedCount << "个文件，文件夹已清空: " << rootPath2;

    routeNum = 0;
    ui->sb_routeNum->setValue(routeNum);
}


void MainWindow::on_pb_clearBk_clicked()
{
    stopServo();
    ui->le_servoang->setText(QString::number(0));
    ui->le_servov->setText(QString::number(0));
    ui->le_bkAngle->setText(QString::number(0));
    ui->le_bkRate->setText(QString::number(0));

}


void MainWindow::on_pb_reverseJson_clicked()
{
    // 打开文件对话框选择JSON文件
    QString route = ui->le_savename->text();
    QString filePath = rootPath2 + "\\" + route + ".json";
    // 读取JSON文件
    QFile file(filePath);
    if (!file.open(QIODevice::ReadOnly | QIODevice::Text)) {
        QMessageBox::critical(this, tr("错误"), tr("无法打开文件: ") + file.errorString());
        return;
    }

    QByteArray jsonData = file.readAll();
    file.close();

    // 解析JSON
    nlohmann::json jsonDataObj;
    try {
        jsonDataObj = nlohmann::json::parse(jsonData.toStdString());
    } catch (const nlohmann::json::exception& e) {
        QMessageBox::critical(this, tr("错误"), tr("JSON解析失败: ") + QString::fromStdString(e.what()));
        return;
    }

    // 检查是否包含pose数组
    if (!jsonDataObj.contains("pose") || !jsonDataObj["pose"].is_array()) {
        QMessageBox::critical(this, tr("错误"), tr("JSON文件中不包含有效的pose数组"));
        return;
    }

    // 获取pose数组并颠倒顺序
    nlohmann::json poseArray = jsonDataObj["pose"];
    std::reverse(poseArray.begin(), poseArray.end());
    jsonDataObj["pose"] = poseArray;

    // 生成新文件路径
    QFileInfo fileInfo(filePath);
    QString newFilePath = fileInfo.path() + "/" + fileInfo.baseName() + "_reversed.json";

    // 保存新JSON文件
    QFile newFile(newFilePath);
    if (!newFile.open(QIODevice::WriteOnly | QIODevice::Text | QIODevice::Truncate)) {
        QMessageBox::critical(this, tr("错误"), tr("无法创建新文件: ") + newFile.errorString());
        return;
    }

    newFile.write(QString::fromStdString(jsonDataObj.dump(4)).toUtf8());
    newFile.close();

    QMessageBox::information(this, tr("成功"), tr("点位顺序已颠倒并保存至: ") + newFilePath);
}



void MainWindow::on_sb_routeNum_valueChanged(int arg1)
{
    ui->le_savename->setText(QString::number(arg1));
}


void MainWindow::on_pb_selectfile_clicked()
{
    // QString sourceFilePath = __FILE__;
    // QFileInfo fileInfo(sourceFilePath);
    // QString sourceFileDir = fileInfo.absolutePath();
    QString selectpath = sourceFileDir + "\\generated_weld_path";

    // 打开文件选择对话框，只允许选择JSON文件
    QString filePath = QFileDialog::getOpenFileName(
        this,
        tr("选择JSON文件"),
        selectpath,
        tr("JSON Files (*.json)")
    );

    // 检查是否选择了文件
    if (!filePath.isEmpty()) {
        // 提取文件名（去掉后缀）
        QFileInfo selectedFileInfo(filePath);
        QString fileNameWithoutExt = selectedFileInfo.baseName();

        // 将文件名显示在le_savename控件中
        ui->le_savename->setText(fileNameWithoutExt);
    }
}


void MainWindow::on_pb_servoReverse_clicked()
{
    servoReverse();
}


void MainWindow::on_pb_changeWeld_clicked()
{
    trans.clear();
    robot->setVolumn(3);
    int mode = 0;

    int corrV = 2;
    if((corrV<-30) || (corrV >30)){
        QMessageBox::critical(this, "参数错误", "电压修正在-30～30之间！");
        return;
    }
    trans.append(corrV);

    int inputA = 165;
    trans.append(inputA);

    int func = 0;
    if(ui->cb_Seekpos->isChecked())
        func |= 1<<3;
    if(ui->cb_Revdraw->isChecked())
        func |= 1<<2;
    if(ui->cb_Jogfeed->isChecked())
        func |= 1<<1;
    if(ui->cb_Gascheck->isChecked())
        func |= 1;
    trans.append(func);
    trans.append(mode);
    trans.append(1);
    emit signal_trans(trans);

    trans.clear();

    // 添加20秒定时任务
    QTimer::singleShot(20000, this, [this]() {
        robot->setVolumn(2);
        int mode = 0;

        int corrV = 10;  // 修改为10
        if((corrV<-30) || (corrV >30)){
            QMessageBox::critical(this, "参数错误", "电压修正在-30～30之间！");
            return;
        }
        trans.append(corrV);

        int inputA = 120;  // 修改为120
        trans.append(inputA);

        int func = 0;
        if(ui->cb_Seekpos->isChecked())
            func |= 1<<3;
        if(ui->cb_Revdraw->isChecked())
            func |= 1<<2;
        if(ui->cb_Jogfeed->isChecked())
            func |= 1<<1;
        if(ui->cb_Gascheck->isChecked())
            func |= 1;
        trans.append(func);
        trans.append(mode);
        trans.append(1);
        emit signal_trans(trans);
        trans.clear();
    });
}

void MainWindow::ACUnify_exe(int inputA, int corrV)
{
    trans.clear();

    int mode = 0;

    if((corrV<-30) || (corrV >30)){
        QMessageBox::critical(this, "参数错误", "电压修正在-30～30之间！");
        return;
    }
    trans.append(corrV);

    trans.append(inputA);

    int func = 0;
    if(ui->cb_Seekpos->isChecked())
        func |= 1<<3;
    if(ui->cb_Revdraw->isChecked())
        func |= 1<<2;
    if(ui->cb_Jogfeed->isChecked())
        func |= 1<<1;
    if(ui->cb_Gascheck->isChecked())
        func |= 1;
    trans.append(func);
    trans.append(mode);
    trans.append(1);
    emit signal_trans(trans);

    trans.clear();
}








void MainWindow::on_pb_roundV_clicked()
{
    if(!batchFlag){
        if(mymodbus->My_client->state() == QModbusDevice::UnconnectedState && connectFlag == true)
        {
            QString ip = ui->le_IP->text();
            int port = ui->le_PORT->text().toInt();
            mymodbus->connectToModbus(ip, port);
            LOGDEBUG<<"ip: "<<ip<<"port: "<<port<<"断开重连";
        }
        batchFlag = true;
        ifGo = true;
        angleAutoUpdate = false;
        ui->pb_run->setEnabled(false);
        ui->pb_roundV->setText("停止对接环缝执行");
        QTimer::singleShot(10, this, &MainWindow::batchRunJsonFiles2);
    }else{
        batchFlag = false;
        ui->pb_roundV->setText("对接环缝执行");
        ui->pb_run->setEnabled(true);
        //停止执行
        ifGo = false;
        angleAutoUpdate = true;
        QTimer::singleShot(50, this, [this]() {
            stopServo();
            if(ui->cb_setWeld->isChecked()){
                // 停止焊机
                trans.clear();
                trans = {0,0,0,0,3};
                emit signal_trans(trans);
                if(Timer2 ){Timer2->stop();}
            }
        });
    }
}

void MainWindow::batchRunJsonFiles2()
{
    //卡盘数据验证
    float totalAngle = fabs(ui->le_servoang->text().toDouble()) <0.1 ? ui->le_bkAngle->text().toDouble() : ui->le_servoang->text().toDouble();
    totalAngle = std::round(totalAngle);
    totalSyncSteps = static_cast<int>(fabs(totalAngle) / 10.0f);
    m_currentSyncStep = 0;
    if(fabs(totalAngle) < 0.1){
        totalAngle = 0.0f;
        QMessageBox::information(this, tr("提示"), tr("转动角度为0，无法环缝识别"));
        return;
    }else if(static_cast<int>(totalAngle) % 10 != 0){
        QMessageBox::warning(this, tr("警告"), tr("转动角度必须是10的整数倍"));
        return;
    }
    int angledirection = totalAngle < 0 ? -1 : 1;
    double bkRate = ui->le_servov->text().toDouble() < 0.001  ? ui->le_bkRate->text().toDouble() : ui->le_servov->text().toDouble();
    bkRate = std::round(bkRate * 10.0f) / 10.0f;
    float totalDurationMs = timeCount();
    double inspectDurationMs = (1000 * 60 * 10.0f) / (360 * bkRate);
    this->m_angleStep = 10.0f * angledirection;

    // 获取JSON文件目录
    QString jsonDir = "d:/Qtfiles/ModbusWieldTest_exe_4/generated_round_weld_path";
    QDir directory(jsonDir);
    // 过滤获取数字命名的JSON文件并按文件名排序
    QStringList nameFilters;
    nameFilters << "*.json";
    QStringList fileList = directory.entryList(nameFilters, QDir::Files);
    // 自定义排序，按文件名中的数字排序
    std::sort(fileList.begin(), fileList.end(), [](const QString &a, const QString &b) {
        // 提取文件名中的数字部分
        int numA = a.split('.').first().toInt();
        int numB = b.split('.').first().toInt();
        return numA < numB;
    });

    // 初始化变量
    currentFileIndex = 0;
    totalFiles = fileList.size();
    isFirstFile = true;
    this->fileList = fileList;
    this->jsonDir = jsonDir;

    // 如果有文件，先执行预处理步骤
    if (totalFiles > 0) {
        // 获取第一个文件
        QString firstFileName = fileList[0];
        QString firstFilePath = jsonDir + "/" + firstFileName;

        // 打开并读取第一个文件
        QFile firstFile(firstFilePath);
        if (firstFile.open(QIODevice::ReadOnly | QIODevice::Text)) {
            QTextStream in(&firstFile);
            QString fileContent = in.readAll();
            firstFile.close();

            // 解析JSON文件
            QJsonDocument doc = QJsonDocument::fromJson(fileContent.toUtf8());
            if (!doc.isNull()) {
                QJsonObject jsonObject = doc.object();
                QJsonArray poseArray = jsonObject.value("pose").toArray();

                // 读取第一个点
                if (!poseArray.isEmpty()) {
                    QJsonArray firstPoint = poseArray[0].toArray();
                    if (firstPoint.size() == 6) {
                        // 发送第一个点，让机械臂移动过去
                        rm_pose_t firstPose;
                        firstPose.position.x = firstPoint[0].toDouble();
                        firstPose.position.y = firstPoint[1].toDouble();
                        firstPose.position.z = firstPoint[2].toDouble();
                        firstPose.euler.rx = firstPoint[3].toDouble();
                        firstPose.euler.ry = firstPoint[4].toDouble();
                        firstPose.euler.rz = firstPoint[5].toDouble();

                        LOGDEBUG << "预处理：发送第一个文件的第一个点到机械臂，停留20秒";
                        emit sendBotDataToClient(firstPose);

                        // 停留10秒后开始正式执行
                        QTimer::singleShot(10000, this, [this, totalAngle, angledirection, bkRate, inspectDurationMs]() {
                            LOGDEBUG << "10秒停留结束，开始正式执行批处理流程";

                            try {
                                // 保存初始角度
                                float initialAngle = accumulatedAngle;

                                // 初始化当前角度
                                float currentStep = 0.0f;
                                const float angleStep = 10.0f; // 步进角度
                                float stepToMove = angleStep * angledirection;
                                stepToMove = std::round(stepToMove);

                                // 循环执行步进式批处理
                                while (qAbs(currentStep) < qAbs(totalAngle) && batchFlag) {
                                    // 1. 确保卡盘停止在整10度位置
                                    stopServo();
                                    QThread::msleep(500); // 等待卡盘完全停止
                                    
                                    LOGDEBUG << "卡盘已停在整10度位置: " << (initialAngle + currentStep) << "度";

                                    isJsonFileProcessing = true;
                                    JsonFileProcessing = true;
                                    ifGo = true;
                                    m_workFrameUpdated = false;
                                    
                                    float currangle = initialAngle + currentStep;
                                    
                                    // 更新工作坐标系
                                    emit accumulated_Angle(currangle);
                                    if(fabs(accumulatedAngle - currangle) < 0.2f){
                                        m_workFrameUpdated = true;
                                    }
                                    
                                    if(!m_workFrameUpdated){
                                        LOGDEBUG << "警告：工作坐标系设置角度和当前卡盘角度不符，工作坐标系角度："
                                                 << currangle << ", 卡盘角度：" << accumulatedAngle;
                                        LOGDEBUG << "尝试补救";
                                        accumulatedAngle = currangle;
                                        emit accumulated_Angle(currangle);
                                        m_workFrameUpdated = true;
                                    }
                                    
                                    // 检查是否已达到目标角度
                                    if (fabs(accumulatedAngle - initialAngle) >= fabs(totalAngle)) {
                                        LOGDEBUG << "已达到目标角度，停止跟踪。累计角度:" << accumulatedAngle - initialAngle
                                                 << ", 目标角度:" << totalAngle;
                                        break; // 退出循环，停止跟踪
                                    }
                                    
                                    // 2. 执行当前索引对应的文件
                                    if (currentFileIndex < totalFiles) {
                                        // 获取当前索引对应的文件路径
                                        QString fileName = this->fileList[currentFileIndex];
                                        QString filePath = this->jsonDir + "/" + fileName;
                                        
                                        LOGDEBUG << "执行文件: " << filePath;
                                        QFileInfo fileInfo(filePath);
                                        this->currentJsonFileName = fileInfo.fileName();
                                        
                                        // 起弧操作 - 启动焊机
                                        if(ui->cb_setWeld->isChecked()){
                                            LOGDEBUG << "起弧开始焊接";
                                            
                                            // 根据参考代码计算焊枪角度和获取电流值
                                            // 1. 获取当前卡盘角度和相关参数
                                            float currentAngle = accumulatedAngle;
                                            double phaseDiffRad = firstFramePhaseDiff;

                                            // 2. 根据相位差计算焊枪角度
                                            double angleBase = currentAngle + ServoStartangle;
                                            angleBase = fmodf(angleBase, 360.0f);
                                            if (angleBase < 0) {
                                                angleBase += 360.0f;
                                            }

                                            // 将相位差从弧度转换为角度
                                            double phaseDiffDeg = phaseDiffRad * 180.0 / M_PI;

                                            // 根据公式计算焊枪角度：discwidget = accumulatedangle + 90 - 相位差
                                            float torchAngle = angleBase - phaseDiffDeg;

                                            // 归一化角度到0-360度范围
                                            torchAngle = fmodf(torchAngle, 360.0f);
                                            if (torchAngle < 0) {
                                                torchAngle += 360.0f;
                                            }

                                            // 3. 根据焊枪角度获取区域ID
                                            int currentZoneId = m_discWidget->getRegionByAngle(torchAngle);

                                            // 4. 根据区域ID获取电流值
                                            int current = getCurrentByZoneId(currentZoneId);
                                            int volume = getVolumeByZoneId(currentZoneId);
                                            robot->setVolumn(volume);

                                            // 5. 调用ACUnify_exe函数进行起弧
                                            if(current >= 30){
                                                // 获取电压校正值
                                                int voltageCorr = ui->le_corrV->text().toInt();
                                                ACUnify_exe(current, voltageCorr);
                                            }
                                        }
                                        
                                        // 执行当前区间json文件轨迹5个轮回
                                        // 直接读取JSON文件并执行点位，不通过executeJsonFile函数以避免触发额外的起弧操作
                                        const int loopCount = 5;

                                        // 先读取JSON文件内容
                                        QFile jsonFile(filePath);
                                        QJsonDocument doc;
                                        if (jsonFile.open(QIODevice::ReadOnly | QIODevice::Text)) {
                                            QTextStream in(&jsonFile);
                                            QString fileContent = in.readAll();
                                            jsonFile.close();
                                            doc = QJsonDocument::fromJson(fileContent.toUtf8());
                                        }
                                        
                                        if (!doc.isNull() && doc.isObject()) {
                                            QJsonObject jsonObject = doc.object();
                                            QJsonArray poseArray = jsonObject.value("pose").toArray();
                                            
                                            if (!poseArray.isEmpty()) {
                                                // 循环执行10轮
                                                for(int loop = 0; loop < loopCount && batchFlag; loop++) {
                                                    LOGDEBUG << "执行第" << (loop + 1) << "/" << loopCount << "个焊接轮回";
                                                    
                                                    // 遍历并执行所有点位
                                                    for (int i = 0; i < poseArray.size() && batchFlag; i++) {
                                                        QJsonArray point = poseArray[i].toArray();
                                                        if (point.size() == 6) {
                                                            // 构建机械臂位姿数据
                                                            rm_pose_t pose;
                                                            pose.position.x = point[0].toDouble();
                                                            pose.position.y = point[1].toDouble();
                                                            pose.position.z = point[2].toDouble();
                                                            pose.euler.rx = point[3].toDouble();
                                                            pose.euler.ry = point[4].toDouble();
                                                            pose.euler.rz = point[5].toDouble();
                                                            
                                                            // 发送位姿到机械臂
                                                            LOGDEBUG << "发送点位 " << i << " 到机械臂";
                                                            emit sendBotDataToClient(pose);
                                                            
                                                            // 等待机械臂执行完成（根据实际情况调整等待时间）
                                                            QThread::msleep(200); // 短暂等待，确保机械臂有足够时间移动到位
                                                            QCoreApplication::processEvents(QEventLoop::AllEvents, 100);
                                                        }
                                                    }
                                                    
                                                    // 检查是否因为batchFlag变为false而退出循环
                                                    if (!batchFlag) {
                                                        break; // 退出主循环
                                                    }
                                                }
                                            } else {
                                                LOGDEBUG << "JSON文件中没有有效的点位数据";
                                            }
                                        } else {
                                            LOGDEBUG << "无法解析JSON文件: " << filePath;
                                        }
                                        
                                        // 停弧操作 - 停止焊机
                                        if(ui->cb_setWeld->isChecked()){
                                            LOGDEBUG << "停弧结束焊接";
                                            trans.clear();
                                            trans = {0, 0, 0, 0, 3};
                                            emit signal_trans(trans);
                                            if(Timer2){Timer2->stop();}

                                        }
                                        
                                    } else {
                                        LOGDEBUG << "所有JSON文件执行完毕";
                                        break;
                                    }
                                    
                                    // 确保不会超过总角度
                                    if (qAbs(currentStep) > qAbs(totalAngle)) {
                                        stepToMove = totalAngle - (currentStep - stepToMove);
                                        currentStep = totalAngle;
                                    }
                                    
                                    // 检查是否已达到目标角度
                                    if (fabs(accumulatedAngle - initialAngle) >= fabs(totalAngle)) {
                                        LOGDEBUG << "已达到目标角度，停止跟踪。累计角度:" << accumulatedAngle - initialAngle
                                                 << ", 目标角度:" << totalAngle;
                                        break; // 退出循环，停止跟踪
                                    }
                                    
                                    // 卡盘转到下一个10度位置
                                    LOGDEBUG << "卡盘开始转动到下一个10度位置";
                                    startServo(bkRate, stepToMove); // 开始伺服转动到下一个位置
                                    
                                    // 递增索引，为下一个文件做准备
                                    currentFileIndex++;
                                    currentStep += stepToMove;
                                }
                                
                                // 完成后处理
                                LOGDEBUG << "所有JSON文件执行完毕";
                                stopServo();
                                if(ui->cb_setWeld->isChecked()){
                                    //停止焊机
                                    trans.clear();
                                    trans = {0, 0, 0, 0, 3};
                                    emit signal_trans(trans);
                                    if(Timer2){Timer2->stop();}
                                }
                                
                                // 如果是正常完成，将按钮状态恢复
                                if (batchFlag) {
                                    batchFlag = false;
                                    ui->pb_roundV->setText("对接环缝执行");
                                    ui->pb_run->setEnabled(true);
                                    angleAutoUpdate = true;
                                }
                            } catch (const std::exception& e) {
                                LOGDEBUG << "发生异常:" << e.what();
                                stopServo();
                                if(ui->cb_setWeld->isChecked()){
                                    //发生异常时停止焊机
                                    trans.clear();
                                    trans = {0, 0, 0, 0, 3};
                                    emit signal_trans(trans);
                                    if(Timer2){Timer2->stop();}
                                }
                                batchFlag = false;
                                ui->pb_roundV->setText("对接环缝执行");
                                ui->pb_run->setEnabled(true);
                            }
                        });
                    }
                }
            }
        }
    } else {
        LOGDEBUG << "没有找到JSON文件";
    }
}


void MainWindow::on_pb_runRound_clicked()
{
    if(!batchFlag){
        if(mymodbus->My_client->state() == QModbusDevice::UnconnectedState && connectFlag == true)
        {
            QString ip = ui->le_IP->text();
            int port = ui->le_PORT->text().toInt();
            mymodbus->connectToModbus(ip, port);
            LOGDEBUG<<"ip: "<<ip<<"port: "<<port<<"断开重连";
        }
        batchFlag = true;
        ifGo = true;
        angleAutoUpdate = false;
        ui->pb_run->setEnabled(false);
        ui->pb_runRound->setText("停止环缝执行");
        QTimer::singleShot(10, this, &MainWindow::batchRunJsonFiles);
    }else{
        batchFlag = false;
        ui->pb_runRound->setText("环缝执行");
        ui->pb_run->setEnabled(true);
        //停止执行
        ifGo = false;
        angleAutoUpdate = true;
        QTimer::singleShot(50, this, [this]() {
            stopServo();
            if(ui->cb_setWeld->isChecked()){
                // 停止焊机
                trans.clear();
                trans = {0,0,0,0,3};
                emit signal_trans(trans);
                if(Timer2 ){Timer2->stop();}
            }
        });
    }
}

// 修改batchRunJsonFiles函数
void MainWindow::batchRunJsonFiles()
{
    //卡盘数据验证
    float totalAngle = fabs(ui->le_servoang->text().toDouble()) <0.1 ? ui->le_bkAngle->text().toDouble() : ui->le_servoang->text().toDouble();
    totalAngle = std::round(totalAngle);
    totalSyncSteps = static_cast<int>(fabs(totalAngle) / 10.0f);
    m_currentSyncStep = 0;
    if(fabs(totalAngle) < 0.1){
        totalAngle = 0.0f;
        QMessageBox::information(this, tr("提示"), tr("转动角度为0，无法环缝识别"));
        return;
    }else if(static_cast<int>(totalAngle) % 10 != 0){
        QMessageBox::warning(this, tr("警告"), tr("转动角度必须是10的整数倍"));
        return;
    }
    int angledirection = totalAngle < 0 ? -1 : 1;
    double bkRate = ui->le_servov->text().toDouble() < 0.001  ? ui->le_bkRate->text().toDouble() : ui->le_servov->text().toDouble();
    bkRate = std::round(bkRate * 10.0f) / 10.0f;
    float totalDurationMs = timeCount();
    double inspectDurationMs = (1000 * 60 * 10.0f) / (360 * bkRate);
    this->m_angleStep = 10.0f * angledirection;

    // 获取JSON文件目录
    QString jsonDir = "d:/Qtfiles/ModbusWieldTest_exe_4/generated_round_weld_path";
    QDir directory(jsonDir);
    // 过滤获取数字命名的JSON文件并按文件名排序
    QStringList nameFilters;
    nameFilters << "*.json";
    QStringList fileList = directory.entryList(nameFilters, QDir::Files);
    // 自定义排序，按文件名中的数字排序
    std::sort(fileList.begin(), fileList.end(), [](const QString &a, const QString &b) {
        // 提取文件名中的数字部分
        int numA = a.split('.').first().toInt();
        int numB = b.split('.').first().toInt();
        return numA < numB;
    });

    // 初始化变量
    currentFileIndex = 0;
    totalFiles = fileList.size();
    isFirstFile = true;
    this->fileList = fileList;

    this->jsonDir = jsonDir;

    // 如果有文件，先执行预处理步骤
    if (totalFiles > 0) {
        // 获取第一个文件
        QString firstFileName = fileList[0];
        QString firstFilePath = jsonDir + "/" + firstFileName;

        // 打开并读取第一个文件
        QFile firstFile(firstFilePath);
        if (firstFile.open(QIODevice::ReadOnly | QIODevice::Text)) {
            QTextStream in(&firstFile);
            QString fileContent = in.readAll();
            firstFile.close();

            // 解析JSON文件
            QJsonDocument doc = QJsonDocument::fromJson(fileContent.toUtf8());
            if (!doc.isNull()) {
                QJsonObject jsonObject = doc.object();
                QJsonArray poseArray = jsonObject.value("pose").toArray();

                // 读取第一个点
                if (!poseArray.isEmpty()) {
                    QJsonArray firstPoint = poseArray[0].toArray();
                    if (firstPoint.size() == 6) {
                        // 发送第一个点，让机械臂移动过去
                        rm_pose_t firstPose;
                        firstPose.position.x = firstPoint[0].toDouble();
                        firstPose.position.y = firstPoint[1].toDouble();
                        firstPose.position.z = firstPoint[2].toDouble();
                        firstPose.euler.rx = firstPoint[3].toDouble();
                        firstPose.euler.ry = firstPoint[4].toDouble();
                        firstPose.euler.rz = firstPoint[5].toDouble();

                        LOGDEBUG << "预处理：发送第一个文件的第一个点到机械臂，停留20秒";
                        emit sendBotDataToClient(firstPose);

                        // 停留20秒后开始正式执行
                        QTimer::singleShot(10000, this, [this, totalAngle, angledirection, bkRate, inspectDurationMs]() {
                            LOGDEBUG << "20秒停留结束，开始正式执行批处理流程";

                            try {
                                // 保存初始角度
                                float initialAngle = accumulatedAngle;
                                
                                // 初始化当前角度
                                float currentStep = 0.0f;
                                const float angleStep = 10.0f; // 步进角度
                                float stepToMove = angleStep * angledirection;
                                stepToMove = std::round(stepToMove);
                                
                                // 循环执行步进式批处理
                                while (qAbs(currentStep) < qAbs(totalAngle) && batchFlag) {
                                    // 1. 确保卡盘停止
                                    //stopServo();
                                    //QThread::msleep(10);
                                    isJsonFileProcessing = true;
                                    JsonFileProcessing = true;
                                    ifGo = true;
                                    m_workFrameUpdated = false;
                                    // 等待工作坐标系更新完成
                                    int maxWaitTime = 5000; // 最大等待时间5秒 
                                    int waitTime = 0;
                                    const int checkInterval = 100; // 每100ms检查一次
                                    float currangle = initialAngle + currentStep;
                      
                                    emit accumulated_Angle(currangle);
                                    if(fabs(accumulatedAngle - currangle) < 0.2f){
                                        m_workFrameUpdated = true;
                                    }

                                    if(!m_workFrameUpdated){
                                        LOGDEBUG << "警告：工作坐标系设置角度和当前卡盘角度不符，工作坐标系角度："
                                                 <<currangle<<",卡盘角度："<<accumulatedAngle;
                                        LOGDEBUG << "尝试补救";
                                        accumulatedAngle = currangle;
                                        emit accumulated_Angle(currangle);
                                        m_workFrameUpdated = true;
                                    }

                                    // 检查是否已达到目标角度
                                    if (fabs(accumulatedAngle - initialAngle) >= fabs(totalAngle)) {
                                        LOGDEBUG << "已达到目标角度，停止跟踪。累计角度:" << accumulatedAngle - initialAngle
                                                 <<", 目标角度:" << totalAngle;
                                        break; // 退出循环，停止跟踪
                                    }
                                    
                                    // 2. 执行当前索引对应的文件
                                    if (currentFileIndex <= totalFiles) {
                                        // 获取当前索引对应的文件路径
                                        QString fileName = this->fileList[currentFileIndex];
                                        QString filePath = this->jsonDir + "/" + fileName;
                                        
                                        LOGDEBUG << "执行文件: " << filePath;
                                        QFileInfo fileInfo(filePath);
                                        this->currentJsonFileName = fileInfo.fileName();

                                        // 执行文件，并设置转动方向
                                        executeJsonFile(filePath, bkRate, stepToMove, currangle);

                                        QTime startTime = QTime::currentTime();
                                        int maxWaitTime = inspectDurationMs + 10000; // 防止无限等待
                                        while (JsonFileProcessing && batchFlag) {
                                            QCoreApplication::processEvents(QEventLoop::AllEvents, 100);
                                            QThread::msleep(10); // 短暂休眠，减少CPU占用
                                            
                                            // // 检查是否超时
                                            // if (startTime.msecsTo(QTime::currentTime()) > maxWaitTime) {
                                            //     LOGDEBUG << "警告：等待JSON文件处理超时，强制继续执行";
                                            //     isJsonFileProcessing = false; // 强制重置标志
                                            //     JsonFileProcessing = false;
                                            //     ifGo = false;
                                            //     if (rm_set_arm_stop(robot->handle) == 0) {
                                            //         LOGDEBUG << "Arm set to stop successfully.";
                                            //     } else {
                                            //         LOGDEBUG << "Failed to set arm to stop.";
                                            //     }
                                            //     break;
                                            // }
                                        }


                                        // 检查是否因为batchFlag变为false而退出等待循环
                                        if (!batchFlag) {
                                            break; // 退出主循环
                                        }
                                        
                                    } else {
                                        LOGDEBUG << "所有JSON文件执行完毕";
                                        break;
                                    }
                                    
                                    // 确保不会超过总角度
                                    if (qAbs(currentStep) > qAbs(totalAngle)) {
                                        stepToMove = totalAngle - (currentStep - stepToMove);
                                        currentStep = totalAngle;
                                    }
                                    
                                    // 检查是否已达到目标角度
                                    if (fabs(accumulatedAngle - initialAngle) >= fabs(totalAngle)) {
                                        LOGDEBUG << "已达到目标角度，停止跟踪。累计角度:" << accumulatedAngle - initialAngle
                                                 <<", 目标角度:" << totalAngle;

                                        break; // 退出循环，停止跟踪
                                    }
                                    
                                    // 递增索引，为下一个文件做准备
                                    currentFileIndex++;
                                    currentStep += stepToMove;
                                }
                                
                                // 完成后处理
                                LOGDEBUG << "所有JSON文件执行完毕";
                                stopServo();
                                if(ui->cb_setWeld->isChecked()){
                                    //停止焊机
                                    trans.clear();
                                    trans = {0,0,0,0,3};
                                    emit signal_trans(trans);
                                    if(Timer2){Timer2->stop();}
                                }

                                // 如果是正常完成，将按钮状态恢复
                                if (batchFlag) {
                                    batchFlag = false;
                                    ui->pb_runRound->setText("环缝执行");
                                    ui->pb_run->setEnabled(true);
                                    angleAutoUpdate = true;
                                }
                            } catch (const std::exception& e) {
                                LOGDEBUG << "发生异常:" <<e.what();
                                batchFlag = false;
                                ui->pb_runRound->setText("环缝执行");
                                ui->pb_run->setEnabled(true);
                            }
                        });
                    }
                }
            }
        }
    } else {
        LOGDEBUG << "没有找到JSON文件";
    }
}

// 执行单个JSON文件的函数-发送本文件第一个点，开启后续点位递归发送，更正轨迹文件是否为第一个轨迹文件
void MainWindow::executeJsonFile(const QString &filePath, float bkRate ,float stepToMove, float currangle) {

    ifGo = true;

    float totalAngle = fabs(ui->le_servoang->text().toDouble()) <0.1 ? ui->le_bkAngle->text().toDouble() : ui->le_servoang->text().toDouble();
    totalAngle = std::round(totalAngle);

    QFile file(filePath);
    if (!file.open(QIODevice::ReadOnly | QIODevice::Text)) {
        LOGDEBUG << "无法打开文件：" << filePath;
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

    // 读取第一个点
    if (poseArray.isEmpty()) {
        LOGDEBUG << "JSON 文件中没有位姿数据";
        return;
    }

    // 如果转速为0，使用默认值防止除零错误
    if (bkRate <= 0.01f) {
        LOGDEBUG << "卡盘未启动";
        return;
    }

    // 计算5°卡盘转动的理论时间(毫秒)
    float angleStep = stepToMove; // 使用已设置的角度步长(含方向)
    angleStep = std::round(angleStep);
    int theoreticalMoveTime = static_cast<int>(abs(angleStep) / (bkRate * 360.0f) * 60.0f * 1000.0f);

    // 设置轨迹点之间的发送间隔，与卡盘转动时间同步
    m_trajectoryInterval = theoreticalMoveTime;

    // 发送第一个点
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
    LOGDEBUG << "文件: " << currentJsonFileName << " 发送位姿点: " << currentPoseIndex;
    this->startPose = firstPose;

    // 存储当前文件的poseArray，供sendNextPoseBatch使用
    this->batchPoseArray = poseArray;

    // 记录第一个点，发送下一个点
    this->currentPoseIndex = 1;

    // 标记不再是第一个文件
    if (isFirstFile) {
        isFirstFile = false;
    }

    // 启动同步执行焊接
    startSynchronizedWeldingAndMovement(angleStep, bkRate, currangle);


}

// 启动10°同步焊接
void MainWindow::startSynchronizedWeldingAndMovement(float angleStep, float bkRate, float currangle)
{
    // 1. 读取当前帧的相位差数据
    double phaseDiffRad = firstFramePhaseDiff; // 默认使用第一帧的相位差

    // // 尝试从JSON文件中读取当前帧的相位差
    // QString jsonFilePath = "d:/Qtfiles/ModbusWieldTest_exe_4/GetWavePoint_exe/converted_weld_data.json";
    // QFile jsonFile(jsonFilePath);
    // if (jsonFile.open(QIODevice::ReadOnly | QIODevice::Text)) {
    //     QTextStream in(&jsonFile);
    //     QString jsonContent = in.readAll();
    //     jsonFile.close();

    //     QJsonDocument doc = QJsonDocument::fromJson(jsonContent.toUtf8());
    //     if (!doc.isNull() && doc.isObject()) {
    //         QJsonObject jsonObject = doc.object();
    //         QJsonArray poseArray = jsonObject.value("pose").toArray();

    //         // 检查currentFileIndex是否在有效范围内
    //         if (currentFileIndex >= 0 && currentFileIndex < poseArray.size()) {
    //             QJsonArray currentFrame = poseArray[currentFileIndex].toArray();

    //             // 遍历当前帧中的所有数据，查找相位差
    //             for (const auto& item : currentFrame) {
    //                 if (item.isArray()) {
    //                     QJsonArray dataArray = item.toArray();
    //                     if (dataArray.size() >= 2 && dataArray[1].isString() &&
    //                         dataArray[1].toString() == "phase_diff") {
    //                         phaseDiffRad = dataArray[0].toDouble();
    //                         break;
    //                     }
    //                 }
    //             }
    //         }
    //     }
    // }
    // 2. 获取当前卡盘角度和相关参数
    float currentAngle = accumulatedAngle;

    // 3. 根据相位差计算焊枪角度（参考3422-3472行的计算方法）
    double angleBase = currentAngle + ServoStartangle;
    angleBase = fmodf(angleBase, 360.0f);
    if (angleBase < 0) {
        angleBase += 360.0f;
    }

    // 将相位差从弧度转换为角度
    double phaseDiffDeg = phaseDiffRad * 180.0 / M_PI;

    // 根据公式计算焊枪角度：discwidget = accumulatedangle + 90 - 相位差
    float torchAngle = angleBase - phaseDiffDeg;

    // 归一化角度到0-360度范围
    torchAngle = fmodf(torchAngle, 360.0f);
    if (torchAngle < 0) {
        torchAngle += 360.0f;
    }

    // 4. 根据焊枪角度获取所在区域
    int currentZoneId = m_discWidget->getRegionByAngle(torchAngle);
    // 在启动同步操作前先启动卡盘转动10°
    float stepToMove = angleStep; // 默认正方向
    stepToMove = std::round(angleStep);
    float remainder = fmod(fabs(stepToMove), 10.0f);
    if (remainder > 0.1f) { // 考虑浮点数精度问题
        // 调整为最接近的10的倍数
        stepToMove = std::round(stepToMove / 10.0f) * 10.0f;
        LOGDEBUG << "警告：stepToMove不是10的倍数，已自动调整为：" << stepToMove;
    }
    bkRate = std::round(bkRate * 10.0f) / 10.0f;
    double inspectDurationMs = (1000 * 60 * fabs(stepToMove)) / (360 * bkRate);

    // 记录启动卡盘前的角度
    m_startAngle = accumulatedAngle;
    LOGDEBUG << "准备启动卡盘: 当前角度="<<m_startAngle<<", 转动角度="<<stepToMove;

    float targetAngleForThisStep = currangle + angleStep;
    LOGDEBUG << "当前10°区间：起始角度="<<currangle<<", 转动角度="<<angleStep<<", 目标角度="<<targetAngleForThisStep;

    disconnect(m_armFrameConnection);

    m_armFrameConnection = connect(this, &MainWindow::accumulated_Angle, this, [this, angleStep, currangle, targetAngleForThisStep](float angle){
        LOGDEBUG << "工作坐标系更新完成，角度:"<<angle;
        bool angleReached = (angle >= targetAngleForThisStep - 0.2f && angle <= targetAngleForThisStep + 0.2f);
        isJsonFileProcessing = !angleReached;
        if(!isJsonFileProcessing){
            // stopServo();
            ifGo = false;
            if (rm_set_arm_slow_stop(robot->handle) == 0) {
                LOGDEBUG << "Arm set to stop successfully.";
                this->currentPoseIndex = 0;
            }else{
                LOGDEBUG << "Failed to set arm to stop.";
                stopServo();
                if(ui->cb_setWeld->isChecked()){
                    trans.clear();
                    trans = {0,0,0,0,3};
                    emit signal_trans(trans);
                    if(Timer2){Timer2->stop();}
                }
                batchFlag = false;
                LOGDEBUG << "焊接失败，机械臂通信异常，已停止焊接和卡盘转动，正在退出批处理循环";
                return;
            }

            // if(fabs(accumulatedAngle - currangle) < 2.0f){
            //     accumulatedAngle += stepToMove;
            // }
            // QList<QString> protectedTimerNames = {"Timer", "Timer2","angleUpdateTimer"};
            // for (auto timer : this->findChildren<QTimer*>()) {
            //     bool isProtected = false;
            //     for (const QString& name : protectedTimerNames) {
            //         if (timer->objectName() == name) {
            //             isProtected = true;
            //             break;
            //         }
            //     }
            //     // 如果定时器不在白名单中，则停止它
            //     if (!isProtected && timer->isActive()) {
            //         timer->stop();
            //     }
            // }
            QTimer::singleShot(10, this, [=]() {
                JsonFileProcessing = false;
                // if(ui->cb_setWeld->isChecked()){
                //     trans.clear();
                //     trans = {0,0,0,0,3};
                //     emit signal_trans(trans);
                //     if(Timer2) {Timer2->stop();}
                // }
                disconnect(m_armFrameConnection);
                //stopServo();
                // // 5. 执行机械臂轨迹终止
                // if (rm_set_arm_slow_stop(robot->handle) == 0) {
                //     LOGDEBUG << "Arm set to stop successfully.";
                //     rm_set_arm_continue(robot->handle);
                // } else {
                //     LOGDEBUG << "Failed to set arm to stop.";
                //     stopServo();
                //     if(ui->cb_setWeld->isChecked()){
                //         trans.clear();
                //         trans = {0,0,0,0,3};
                //         emit signal_trans(trans);
                //         if(Timer2) {Timer2->stop();}
                //     }
                //     batchFlag = false;
                //     LOGDEBUG << "焊接失败，机械臂通信异常，已停止焊接和卡盘转动，正在退出批处理循环";
                //     return;
                // }
            });
        }
    });
    
    
    //int maxWaitTime = static_cast<int>(inspectDurationMs * 2.0);
    
    bool servoStarted = startServo(bkRate, stepToMove);
    if (!servoStarted) {
        LOGDEBUG << "警告：发送中卡盘启动失败，退出执行";
        if(ui->cb_setWeld->isChecked()){
            trans.clear();
            trans = {0,0,0,0,3};
            emit signal_trans(trans);
            if(Timer2){Timer2->stop();}
        }
        isJsonFileProcessing = false;
        JsonFileProcessing = false;
        batchFlag = false;
        return;
    }


    if (currentZoneId > 0) {
        // 获取该区域的电流参数
        int current = getCurrentByZoneId(currentZoneId);
        int voltageCorr = ui->le_corrV->text().toInt(); // 默认电压修正值

        int volume = getVolumeByZoneId(currentZoneId);
        robot->setVolumn(volume);

        LOGDEBUG << "当前卡盘角度:"<<currentAngle<<", 焊枪角度:"<<torchAngle<<
                    ", 区域:"<<currentZoneId<<", 电流:"<<current<<"A"<<"，机械臂速度:"<<volume;

        // 5. 执行该区域的焊接
        if(ui->cb_setWeld->isChecked()){
            if(current >= 30){
                ACUnify_exe(current, voltageCorr);
            }else{
                //停止焊机
                trans.clear();
                trans = {0,0,0,0,3};
                emit signal_trans(trans);
                if(Timer2 ){Timer2->stop();}
            }
        }
        m_currentSyncStep++;
        if(ifGo){
            sendNextPoseBatchWithSync();
        }
    }else{
        stopServo();
        if(ui->cb_setWeld->isChecked()){
            //停止焊机
            trans.clear();
            trans = {0,0,0,0,3};
            emit signal_trans(trans);
            if(Timer2 ){Timer2->stop();}
        }
        LOGDEBUG << "焊枪区域解算失败";
        return;
    }
}

// 同步版本的轨迹点发送函数
void MainWindow::sendNextPoseBatchWithSync() {
    if (currentPoseIndex >= batchPoseArray.size()) {
        if (ifGo && !ui->cb_bottom->isChecked()) {
            // 如果ifGo为true，说明inspectDurationMs定时器尚未触发
            // 重置currentPoseIndex到第一个位点（注意数组索引从0开始）
            // 根焊不摆动无需反复执行
            currentPoseIndex = 0;
            LOGDEBUG << "当前文件所有位姿数据已发送完毕，开始重新执行第一个位点";
        } else {
            // 如果ifGo为false，说明inspectDurationMs定时器已触发，停止执行
            LOGDEBUG << "当前文件所有位姿数据已发送完毕，定时器已触发，停止执行";
            return;
        }
    }

    // 直接发送当前点，不再使用QTimer::singleShot，而是由同步定时器控制
    if(m_currentSyncStep <= totalSyncSteps && ifGo) {
        QJsonArray point = batchPoseArray[currentPoseIndex].toArray();
        if (point.size() != 6) {
            LOGDEBUG << "位姿数据格式错误";
            stopServo();
            if(ui->cb_setWeld->isChecked()){
                //停止焊机
                trans.clear();
                trans = {0,0,0,0,3};
                emit signal_trans(trans);
                if(Timer2){Timer2->stop();}
            }
            return;
        }

        rm_pose_t pose;
        pose.position.x = point[0].toDouble();
        pose.position.y = point[1].toDouble();
        pose.position.z = point[2].toDouble();
        pose.euler.rx = point[3].toDouble();
        pose.euler.ry = point[4].toDouble();
        pose.euler.rz = point[5].toDouble();

        currentPoseIndex++;
        emit sendBotDataToClient(pose);
        LOGDEBUG << "文件: " << currentJsonFileName << " 发送位姿点: " << currentPoseIndex;

        if (m_currentSyncStep <= totalSyncSteps && ifGo) {
            QTimer::singleShot(robot->gap, this, [=]() {
                sendNextPoseBatchWithSync();
            });
        } 
    }
}

// 获取指定区域的电流值
int MainWindow::getCurrentByZoneId(int zoneId) {
    switch(zoneId) {
        case 1: return ui->sb_zone1A->value();
        case 2: return ui->sb_zone2A->value();
        case 3: return ui->sb_zone3A->value();
        case 4: return ui->sb_zone4A->value();
        case 5: return ui->sb_zone5A->value();
        case 6: return ui->sb_zone6A->value();
        case 7: return ui->sb_zone7A->value();
        case 8: return ui->sb_zone8A->value();
        case 9: return ui->sb_zone9A->value();
        case 10: return ui->sb_zone10A->value();
        case 11: return ui->sb_zone11A->value();
        case 12: return ui->sb_zone12A->value();
        case 13: return ui->sb_zone13A->value();
        case 14: return ui->sb_zone14A->value();
        case 15: return ui->sb_zone15A->value();
        case 16: return ui->sb_zone16A->value();
        default: return 150; // 默认电流值
    }
}


int MainWindow::getVolumeByZoneId(int zoneId) {
    switch(zoneId) {
        case 1: return ui->current_1->value();
        case 2: return ui->current_2->value();
        case 3: return ui->current_3->value();
        case 4: return ui->current_4->value();
        case 5: return ui->current_5->value();
        case 6: return ui->current_6->value();
        case 7: return ui->current_7->value();
        case 8: return ui->current_8->value();
        case 9: return ui->current_1->value();
        case 10: return ui->current_2->value();
        case 11: return ui->current_3->value();
        case 12: return ui->current_4->value();
        case 13: return ui->current_5->value();
        case 14: return ui->current_6->value();
        case 15: return ui->current_7->value();
        case 16: return ui->current_8->value();
        default: return 3; // 默认摆速
    }
}









bool MainWindow::waitForWorkFrameUpdate(int maxWaitTime, int checkInterval, float currangle) {

    QMetaObject::Connection conn = connect(robot, &Robot::armInstallFrameSet, this,
        [this, currangle](float angle) {
            m_workFrameUpdated = (fabs(angle - currangle) <= 0.2f);
            if (m_workFrameUpdated) {
                LOGDEBUG << "信号捕获成功：当前角度="<<angle<<", 目标角度=" << currangle;
            }
        });

    float curr = std::round(accumulatedAngle);
    emit accumulated_Angle(curr);

    QEventLoop loop;
    QTimer checkTimer;
    QTimer timeoutTimer;

    connect(&checkTimer, &QTimer::timeout, this, [&]() {
        if (m_workFrameUpdated) {
            checkTimer.stop();
            timeoutTimer.stop();
            loop.quit();
        }
    });

    connect(&timeoutTimer, &QTimer::timeout, this, [&]() {
        checkTimer.stop();
        timeoutTimer.stop();
        loop.quit();
    });

    checkTimer.start(checkInterval);
    timeoutTimer.start(maxWaitTime);
    loop.exec();

    disconnect(conn);

    if(!m_workFrameUpdated){
        LOGDEBUG << "警告：工作坐标系更新超时！尝试补救";
        float currentang = std::round(accumulatedAngle);
        emit accumulated_Angle(currentang);
        if(fabs(currentang - currangle) < 0.3f){
            m_workFrameUpdated = true;
            LOGDEBUG << "补救成功，角度:"<<currentang;
            return true;
        }else{
            LOGDEBUG << "补救失败，角度:"<<currentang;
            return false;
        }

    }
    return true;
}

void MainWindow::on_cb_adjustangle_clicked()
{
    // QString sourceFilePath = __FILE__;
    // QFileInfo fileInfo(sourceFilePath);
    // QString sourceFileDir = fileInfo.absolutePath();
    QString jsonFilePath = sourceFileDir + "\\generated_weld_path\\"+ui->le_savename->text()+".json";
    LOGDEBUG <<jsonFilePath;
    //判断文件是否存在
    // 2. 检查文件夹是否存在
    if (!QFile::exists(jsonFilePath)) {
        LOGDEBUG << "错误：文件不存在，路径:" << jsonFilePath;
        return;
    }
    rm_pose_t P1;
    rm_pose_t P2;
    rm_pose_t P2_new;
    double radi = 150;
    if(ui->cb_DN300->isChecked()){
        radi = 225;
    }else if(ui->cb_DN400->isChecked()){
        radi = 300;
    }
    QVector3D center_point(0,0,radi);
    bool fromLastIf = ui->cb_fromlast->isChecked();
    if(ui->cb_bkward->isChecked()){
        center_point = center_point*1.2;
    }else if(ui->cb_forward->isChecked()){
        center_point = center_point/1.2;
    }
}

void MainWindow::adjpos(int adjX, int adjY, int adjZ)
{
    // 2. 将毫米转换为米（统一单位为米）
    double offsetX = adjX / 1000.0;
    double offsetY = adjY / 1000.0;
    double offsetZ = adjZ / 1000.0;

    // 3. 首先处理 converted_weld_data.json 文件
    QString convertedFilePath = "d:\\QTfiles\\ModbusWieldTest_exe_4\\GetWavePoint_exe\\converted_weld_data.json";
    if(ui->cb_adjCurrentData->isChecked()){
        convertedFilePath = "d:\\QTfiles\\ModbusWieldTest_exe_4\\GetWavePoint_exe\\current.json";
    }
    QFile convertedFile(convertedFilePath);
    if (!convertedFile.open(QIODevice::ReadOnly | QIODevice::Text)) {
        ui->te_show->appendPlainText(QTime::currentTime().toString("hh:mm:ss ") + "无法打开文件: " + convertedFilePath);
    } else {
        QByteArray jsonData = convertedFile.readAll();
        convertedFile.close();

        QJsonParseError parseError;
        QJsonDocument jsonDoc = QJsonDocument::fromJson(jsonData, &parseError);
        if (parseError.error != QJsonParseError::NoError) {
            ui->te_show->appendPlainText(QTime::currentTime().toString("hh:mm:ss ") + "JSON解析错误 (converted_weld_data.json): " + parseError.errorString());
        } else if (jsonDoc.isObject()) {
            QJsonObject jsonObj = jsonDoc.object();
            if (jsonObj.contains("pose") && jsonObj["pose"].isArray()) {
                QJsonArray framesArray = jsonObj["pose"].toArray();
                int modifiedPoints = 0;

                // 处理每帧数据（converted_weld_data.json是三维数组结构）
                for (int i = 0; i < framesArray.size(); i++) {
                    QJsonValue frameValue = framesArray[i];
                    if (frameValue.isArray()) {
                        QJsonArray pointsArray = frameValue.toArray();

                        // 处理每帧中的每个点位
                        for (int j = 0; j < pointsArray.size(); j++) {
                            QJsonValue pointValue = pointsArray[j];
                            if (pointValue.isArray()) {
                                QJsonArray pointData = pointValue.toArray();
                                if (pointData.size() >= 3) {
                                    // 调整x、y、z坐标（前三个元素）
                                    double x = pointData[0].toDouble() + offsetX;
                                    double y = pointData[1].toDouble() + offsetY;
                                    double z = pointData[2].toDouble() + offsetZ;

                                    // 更新JSON数组
                                    pointData[0] = x;
                                    pointData[1] = y;
                                    pointData[2] = z;

                                    // 将更新后的数组放回pointsArray
                                    pointsArray[j] = pointData;
                                    modifiedPoints++;
                                }
                            }
                        }

                        // 将更新后的pointsArray放回framesArray
                        framesArray[i] = pointsArray;
                    }
                }

                // 更新JSON对象
                jsonObj["pose"] = framesArray;
                jsonDoc.setObject(jsonObj);

                // 保存修改后的JSON文件
                if (!convertedFile.open(QIODevice::WriteOnly | QIODevice::Text | QIODevice::Truncate)) {
                    ui->te_show->appendPlainText(QTime::currentTime().toString("hh:mm:ss ") + "无法保存文件: " + convertedFilePath);
                } else {
                    convertedFile.write(jsonDoc.toJson());
                    convertedFile.close();
                    ui->te_show->appendPlainText(QTime::currentTime().toString("hh:mm:ss ") + QString("成功调整了converted_weld_data.json中的%1个点位。").arg(modifiedPoints));
                }
            } else {
                ui->te_show->appendPlainText(QTime::currentTime().toString("hh:mm:ss ") + "pose字段不存在或格式错误 (converted_weld_data.json)");
            }
        } else {
            ui->te_show->appendPlainText(QTime::currentTime().toString("hh:mm:ss ") + "JSON格式错误 (converted_weld_data.json)");
        }
    }

    // 4. 根据cb_round的状态处理generated_weld_path目录下的文件
    QString path;
    QStringList fileList;

    if (ui->cb_round->isChecked()) {
        // 处理环缝路径文件夹下所有JSON文件
        path = "d:\\Qtfiles\\ModbusWieldTest_exe_4\\generated_round_weld_path\\";
        QDir dir(path);
        QStringList filters;
        filters << "*.json";
        dir.setNameFilters(filters);
        fileList = dir.entryList(QDir::Files | QDir::NoDotAndDotDot);
        ui->te_show->appendPlainText(QTime::currentTime().toString("hh:mm:ss ") + "将处理环缝路径目录下所有JSON文件");
    } else if(ui->cb_adjCurrentData->isChecked()){
        path = "d:\\QTfiles\\ModbusWieldTest_exe_4\\GetWavePoint_exe\\";
        QString Handy = "current.json";

        if (QFile::exists(path + Handy)) {
            fileList << Handy;
            ui->te_show->appendPlainText(QTime::currentTime().toString("hh:mm:ss ") + "将处理指定文件：" + Handy);
        } else {
            QMessageBox::warning(this, "警告", QString("文件 %1 不存在！").arg(Handy));
            ui->te_show->appendPlainText(QTime::currentTime().toString("hh:mm:ss ") + "错误：文件" + Handy + "不存在");
            return;
        }
    }else {
        // 处理普通路径文件夹下指定的文件
        path = "d:\\Qtfiles\\ModbusWieldTest_exe_4\\generated_weld_path\\";
        QString fileName = ui->le_savename->text().trimmed();
        if (fileName.isEmpty()) {
            QMessageBox::warning(this, "警告", "请输入要处理的文件名！");
            ui->te_show->appendPlainText(QTime::currentTime().toString("hh:mm:ss ") + "错误：未输入文件名");
            return;
        }

        // 确保文件名有.json后缀
        if (!fileName.endsWith(".json", Qt::CaseInsensitive)) {
            fileName += ".json";
        }

        if (QFile::exists(path + fileName)) {
            fileList << fileName;
            ui->te_show->appendPlainText(QTime::currentTime().toString("hh:mm:ss ") + "将处理指定文件：" + fileName);
        } else {
            QMessageBox::warning(this, "警告", QString("文件 %1 不存在！").arg(fileName));
            ui->te_show->appendPlainText(QTime::currentTime().toString("hh:mm:ss ") + "错误：文件" + fileName + "不存在");
            return;
        }
    }

    if (fileList.isEmpty()) {
        QMessageBox::warning(this, "警告", "没有找到JSON文件！");
        return;
    }

    // 5. 遍历所有需要处理的JSON文件并调整坐标
    int modifiedCount = 0;
    for (const QString& fileName : fileList) {
        QString filePath = path + fileName;

        // 打开并读取JSON文件
        QFile file(filePath);
        if (!file.open(QIODevice::ReadOnly | QIODevice::Text)) {
            ui->te_show->appendPlainText(QTime::currentTime().toString("hh:mm:ss ") + "无法打开文件: " + fileName);
            continue;
        }

        QByteArray jsonData = file.readAll();
        file.close();

        // 解析JSON数据
        QJsonParseError parseError;
        QJsonDocument jsonDoc = QJsonDocument::fromJson(jsonData, &parseError);
        if (parseError.error != QJsonParseError::NoError) {
            ui->te_show->appendPlainText(QTime::currentTime().toString("hh:mm:ss ") + "JSON解析错误 (" + fileName + "): " + parseError.errorString());
            continue;
        }

        if (!jsonDoc.isObject()) {
            ui->te_show->appendPlainText(QTime::currentTime().toString("hh:mm:ss ") + "JSON格式错误 (" + fileName + ")");
            continue;
        }

        QJsonObject jsonObj = jsonDoc.object();
        if (!jsonObj.contains("pose") || !jsonObj["pose"].isArray()) {
            ui->te_show->appendPlainText(QTime::currentTime().toString("hh:mm:ss ") + "pose字段不存在或格式错误 (" + fileName + ")");
            continue;
        }

        // 调整坐标（generated_round_weld_path目录下的文件是二维数组结构）
        QJsonArray poseArray = jsonObj["pose"].toArray();
        for (int i = 0; i < poseArray.size(); i++) {
            QJsonValue poseValue = poseArray[i];
            if (!poseValue.isArray()) {
                continue;
            }

            QJsonArray poseData = poseValue.toArray();
            if (poseData.size() < 3) {
                continue;
            }

            // 调整x、y、z坐标（前三个元素）
            double x = poseData[0].toDouble() + offsetX;
            double y = poseData[1].toDouble() + offsetY;
            double z = poseData[2].toDouble() + offsetZ;

            // 更新JSON数组
            poseData[0] = x;
            poseData[1] = y;
            poseData[2] = z;

            // 将更新后的数组放回poseArray
            poseArray[i] = poseData;
        }

        // 更新JSON对象
        jsonObj["pose"] = poseArray;
        jsonDoc.setObject(jsonObj);

        // 保存修改后的JSON文件
        if (!file.open(QIODevice::WriteOnly | QIODevice::Text | QIODevice::Truncate)) {
            ui->te_show->appendPlainText(QTime::currentTime().toString("hh:mm:ss ") + "无法保存文件: " + fileName);
            continue;
        }

        file.write(jsonDoc.toJson());
        file.close();
        modifiedCount++;
    }

    // 显示操作结果
    ui->te_show->appendPlainText(QTime::currentTime().toString("hh:mm:ss ") + QString("坐标调整完成，共修改了%1个文件。").arg(modifiedCount));
    QMessageBox::information(this, "成功", QString("坐标调整完成，共修改了%1个文件。\n"
        "偏移量：X=%2mm, Y=%3mm, Z=%4mm").arg(modifiedCount).arg(adjX).arg(adjY).arg(adjZ));
}

void MainWindow::on_pb_adj_clicked()
{
    // 1. 获取spinbox的值（单位：毫米）
    int X = ui->sb_x->value();
    int Y = ui->sb_y->value();
    int Z = ui->sb_z->value();

    adjpos(X, Y, Z);
}

void MainWindow::on_cb_step_stateChanged(int arg1)
{
    if(ui->cb_step->isChecked()){
        rm_current_arm_state_t current_state;
        int ret = rm_get_current_arm_state(robot->handle, &current_state);

        if (ret != 0) {
            QMessageBox::warning(this, "错误", "获取机械臂当前位姿失败！");
            return;
        }else{
            temp_rx = current_state.pose.euler.rx;
            temp_ry = current_state.pose.euler.ry;
            temp_rz = current_state.pose.euler.rz;
            ui->robotsend->appendPlainText(QString("已保存当前机械臂信息Rx=%1,Ry=%2,Rz=%3").arg(temp_rx).arg(temp_ry).arg(temp_rz));
        }
    }

}



void MainWindow::on_pb_leftup_clicked()
{
    // 1. 获取调整值（单位：毫米）
    int X = 0;
    int Y = -1;
    int Z = 1;

    adjpos(X, Y, Z);
}


void MainWindow::on_pb_up_clicked()
{
    // 1. 获取调整值（单位：毫米）
    int X = 0;
    int Y = 0;
    int Z = 1;

    adjpos(X, Y, Z);
}


void MainWindow::on_pb_rgtup_clicked()
{
    // 1. 获取调整值（单位：毫米）
    int X = 0;
    int Y = 1;
    int Z = 1;

    adjpos(X, Y, Z);
}


void MainWindow::on_pb_left_clicked()
{
    // 1. 获取调整值（单位：毫米）
    int X = 0;
    int Y = -1;
    int Z = 0;

    adjpos(X, Y, Z);
}


void MainWindow::on_pb_pause_clicked()
{

}


void MainWindow::on_pb_right_clicked()
{
    // 1. 获取调整值（单位：毫米）
    int X = 0;
    int Y = 1;
    int Z = 0;

    adjpos(X, Y, Z);
}


void MainWindow::on_pb_leftdown_clicked()
{
    // 1. 获取调整值（单位：毫米）
    int X = 0;
    int Y = -1;
    int Z = -1;

    adjpos(X, Y, Z);
}


void MainWindow::on_pb_down_clicked()
{
    // 1. 获取调整值（单位：毫米）
    int X = 0;
    int Y = 0;
    int Z = -1;

    adjpos(X, Y, Z);
}


void MainWindow::on_pb_rgtdown_clicked()
{
    // 1. 获取调整值（单位：毫米）
    int X = 0;
    int Y = 1;
    int Z = -1;

    adjpos(X, Y, Z);
}

void MainWindow::on_pb_adjFDiff_clicked()
{
    float firstAngle = ui->le_FirstDiff->text().toFloat();
    float firstDiff = firstAngle / 180.0 * M_PI;
    if(firstDiff > M_PI){
        firstDiff -= M_PI;
    }else if(firstDiff < -M_PI){
        firstDiff += M_PI;
    }
    firstFramePhaseDiff = firstDiff;
    LOGDEBUG << "firstFramePhaseDiff:" << firstFramePhaseDiff;
}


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


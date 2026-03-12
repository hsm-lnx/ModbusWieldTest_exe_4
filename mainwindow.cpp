#include "mainwindow.h"
#include "ui_mainwindow.h"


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
                m_currentPixmap = *ui->Imglabel->pixmap();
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



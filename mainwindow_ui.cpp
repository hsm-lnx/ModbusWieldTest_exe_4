#include "mainwindow.h"
#include "ui_mainwindow.h"



/***
 * 一、清除所有直缝轨迹、手动示教录入修改清除轨迹、以及卡盘急停清零等UI便捷控制按钮，以及LED工具
 ***/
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
//轨迹倒转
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
//切换路径文件号
void MainWindow::on_sb_routeNum_valueChanged(int arg1)
{
    ui->le_savename->setText(QString::number(arg1));
}
//选择轨迹文件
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
//通信监控清空(考虑后面AI接口设在这里)
void MainWindow::on_pb_clear_clicked()
{
    ui->te_show->clear();
}
//LED工具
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







/***
 * 二、激光图像画面设置与方法、手动点击功能实现、焊缝分区示意图绘制
 ***/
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

//焊缝分区图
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





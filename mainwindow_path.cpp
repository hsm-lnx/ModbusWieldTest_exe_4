#include "mainwindow.h"
#include "ui_mainwindow.h"



/***
 * 零、开始识别焊缝(直缝/环缝、重要函数)
 ***/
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

        if(t!=0){//说明是跟踪环缝
            if(!ui->cb_round->isChecked()){//防呆
                QMessageBox::warning(this, "警告", "当前不是环缝跟踪，请清空卡盘数据！");
                return;
            }
            stopServo();  // 停止卡盘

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
            const int maxRetries = 10;      // 每帧识别最多重试次数，识别失败超过10次，先保存焊缝图片以及空白位姿，继续识别后续焊缝
            const float angleStep = 10.0f;  // 步进角度，每10°进行一帧识别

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




/***
 * 一、搭接环缝焊接
 ***/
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

// batchRunJsonFiles函数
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
                    //给焊机发送启动指令的代码块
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




/***
 * 二、对接环缝焊接
 ***/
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




/***
 * 三、分区参数获取
 ***/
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
// 获取指定区域的摆速值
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




/***
 * 四、手动微调轨迹
 ***/
/***
 * 输入XYZ轴调整量，微调已有轨迹，以及向各个方向步进调节位置
 ***/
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
//手动设置首帧相位差(机械臂-焊枪)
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




/***
 * 五、焊枪角度自动调整(未使用)
 ***/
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



/***
 * 六、直缝执行焊接
 ***/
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
//递归下发JSON文件下一位姿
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





/***
 * 七、生成轨迹按钮(调用python程序)
 ***/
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







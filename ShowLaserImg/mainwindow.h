#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>
#include"laser_camerathread.h"
QT_BEGIN_NAMESPACE
namespace Ui { class MainWindow; }
QT_END_NAMESPACE

class MainWindow : public QMainWindow
{
    Q_OBJECT

public:
    MainWindow(QWidget *parent = nullptr);
    ~MainWindow();
public slots:
    void showCameraImage(cv::Mat mat);
    void btn_start_get_img_clicked();
private:
    Ui::MainWindow *ui;
    Laser_CameraThread *laser_cameraThread=nullptr;
    QImage mat_to_image(const cv::Mat& mat);


};

#endif // MAINWINDOW_H

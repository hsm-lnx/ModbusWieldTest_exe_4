#ifndef LASER_CAMERATHREAD_H
#define LASER_CAMERATHREAD_H

#include <QObject>
#include <QThread>
#include <iostream>
#include <qnamespace.h>
#ifdef Q_OS_WIN
#include <Windows.h>
#endif
#include <opencv2/opencv.hpp>


class Laser_CameraThread : public QThread
{
    Q_OBJECT
public:
    Laser_CameraThread();
    ~Laser_CameraThread();
    void stop_grab_img();
    void run();
signals:
    void showCameraImage(cv::Mat mat);
private:
     char* pBuf;
     HANDLE hMapFile;
     bool stop_flag=0;
};

#endif // LASER_CAMERATHREAD_H

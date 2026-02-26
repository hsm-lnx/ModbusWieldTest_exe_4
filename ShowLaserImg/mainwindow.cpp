#include "mainwindow.h"
#include "ui_mainwindow.h"

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
    , ui(new Ui::MainWindow)
{
    ui->setupUi(this);
    connect(ui->btn_start_get_img,&QPushButton::clicked,this,&MainWindow::btn_start_get_img_clicked);
    qRegisterMetaType<cv::Mat>("cv::Mat");
}

MainWindow::~MainWindow()
{
    delete ui;
}

void MainWindow::showCameraImage(cv::Mat mat)
{
    cv::Mat img = mat.clone();
    cvtColor(img, img, cv::COLOR_BGR2RGB);
    auto Img=mat_to_image(mat);
    QPixmap _pix = QPixmap::fromImage(Img).scaled(ui->label->size(), Qt::KeepAspectRatio, Qt::SmoothTransformation);
    ui->label->setPixmap(_pix);
}

void MainWindow::btn_start_get_img_clicked()
{

    if(laser_cameraThread!=nullptr)
    {laser_cameraThread->stop_grab_img();
        Sleep(100);
        delete laser_cameraThread;
    }
    laser_cameraThread=new Laser_CameraThread;
    connect(laser_cameraThread,&Laser_CameraThread::showCameraImage,this,&MainWindow::showCameraImage);
    laser_cameraThread->start();

}

QImage MainWindow::mat_to_image(const cv::Mat& mat)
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
        QImage   img = QImage((const uchar*)(mat.data),mat.cols, mat.rows, mat.step,QImage::Format_Grayscale8);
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

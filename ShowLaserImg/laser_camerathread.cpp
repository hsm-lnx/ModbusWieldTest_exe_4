#include "laser_camerathread.h"
#include<QDebug>
Laser_CameraThread::Laser_CameraThread()
{
    hMapFile = OpenFileMapping(FILE_MAP_ALL_ACCESS, FALSE, L"SharedMat");
    if (hMapFile == NULL) {
        qDebug() << "Could not open file mapping object: " << GetLastError() ;

    }

    // 映射共享内存
    pBuf = (char*)MapViewOfFile(hMapFile, FILE_MAP_ALL_ACCESS, 0, 0, 0);
    if (pBuf == NULL) {
        qDebug()<< "Could not map view of file: " << GetLastError() ;
        CloseHandle(hMapFile);

    }
}

Laser_CameraThread::~Laser_CameraThread()
{

}

void Laser_CameraThread::stop_grab_img()
{
    stop_flag=true;
}

void Laser_CameraThread::run()
{
    while (true) {
        if(stop_flag==true)break;
        if (pBuf == NULL) {
            //            std::cerr << "Could not map view of file: " << GetLastError() << std::endl;

            hMapFile = OpenFileMapping(FILE_MAP_ALL_ACCESS, FALSE, L"SharedMat");
            if (hMapFile == NULL) {
                //                std::cerr << "Could not open file mapping object: " << GetLastError() << std::endl;

            }

            // 映射共享内存
            pBuf = (char*)MapViewOfFile(hMapFile, FILE_MAP_ALL_ACCESS, 0, 0, 0);
            if (pBuf == NULL) {
                //               std::cerr << "Could not map view of file: " << GetLastError() << std::endl;

                CloseHandle(hMapFile);

            }
            continue;
        }
        // 从共享内存读取数据
        int* pHeader = (int*)pBuf;
        int rows = pHeader[0];
        int cols = pHeader[1];
        int type = pHeader[2];
        cv::Mat mat(rows, cols, type, pBuf + sizeof(int) * 3);
        emit showCameraImage(mat);
        Sleep(100);
    }
    if (pBuf != NULL) {
        // 卸载共享内存
        UnmapViewOfFile(pBuf);

        // 关闭句柄
        CloseHandle(hMapFile);
    }
}

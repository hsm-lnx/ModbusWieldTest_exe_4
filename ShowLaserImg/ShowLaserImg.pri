DEFINES += QT_DEPRECATED_WARNINGS

SOURCES += \
    $$PWD/laser_camerathread.cpp



HEADERS += \
    $$PWD/laser_camerathread.h



LIBS += -L$$PWD/OpenCV-MinGW-4.5.5-x64/x64/mingw/bin/ \
        -lopencv_core455 \
        -lopencv_highgui455 \
        -lopencv_imgproc455

INCLUDEPATH += $$PWD/OpenCV-MinGW-4.5.5-x64/include

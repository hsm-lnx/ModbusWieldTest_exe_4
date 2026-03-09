QT  += core gui sql


greaterThan(QT_MAJOR_VERSION, 4): QT += widgets

CONFIG += c++17

# You can make your code fail to compile if it uses deprecated APIs.
# In order to do so, uncomment the following line.
#DEFINES += QT_DISABLE_DEPRECATED_BEFORE=0x060000    # disables all the APIs deprecated before Qt 6.0.0

include (./mytcp/mytcp.pri)
include (./Transition/transmodule.pri)
include (./Robot/Robot.pri)
include (./ShowLaserImg/ShowLaserImg.pri)
include (./PixToWorld/pix2world.pri)
include (./Robot2/robot2.pri)
include (./discWidget/discwidget.pri)

INCLUDEPATH += $$PWD/json-develop/include

LIBS += -L$$PWD/OpenCV-MinGW-4.5.5-x64/x64/mingw/lib/ \
        -lopencv_core455 \
        -lopencv_imgcodecs455 \
        -lopencv_imgproc455

INCLUDEPATH += $$PWD/OpenCV-MinGW-4.5.5-x64/include

SOURCES += \
    main.cpp \
    mainwindow.cpp \
    mainwindow_chuck.cpp \
    mainwindow_database.cpp \
    mainwindow_image.cpp \
    mainwindow_modbus.cpp \
    mainwindow_path.cpp \
    mainwindow_robot.cpp \
    mainwindow_ui.cpp \
    mainwindow_welding.cpp


HEADERS += \
    mainwindow.h



FORMS += \
    mainwindow.ui



# Default rules for deployment.
qnx: target.path = /tmp/$${TARGET}/bin
else: unix:!android: target.path = /opt/$${TARGET}/bin
!isEmpty(target.path): INSTALLS += target

DISTFILES +=

RESOURCES += \
    pictures/logo.qrc


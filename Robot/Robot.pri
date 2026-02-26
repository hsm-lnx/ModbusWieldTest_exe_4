QT       += network

HEADERS += \
        $$PWD/robot.h \
        $$PWD/rm_define.h \
        $$PWD/rm_interface.h \
        $$PWD/rm_interface_global.h \
        $$PWD/rm_service.h

	
SOURCES += \
        $$PWD/robot.cpp

LIBS += -L$$PWD/lib -lapi_c
LIBS += -L$$PWD/lib -lapi_cpp

win{
    LIB_DLL = $$PWD/lib/api_c.dll
    QMAKE_POST_LINK += $$QMAKE_COPY $$quote($$LIB_DLL) $$quote($$OUT_PWD)
}else:linux{
    LIB_SOURCE = $$PWD/lib/api_c.so
    QMAKE_POST_LINK += $$QMAKE_COPY $$quote($$LIB_SOURCE) $$quote($$OUT_PWD)
}

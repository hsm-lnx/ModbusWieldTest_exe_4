# 源文件列表
SOURCES += \
    $$PWD/zfollow.cpp

# 头文件列表
HEADERS += \
    $$PWD/zfollow.h

# C++标准设置
QMAKE_CXXFLAGS += -std=c++17

# 头文件搜索路径
INCLUDEPATH += $$PWD/rbt_inc

# 库文件搜索路径
LIBS += -L$$PWD/lib -lapi_cpp

#ifndef ZFOLLOW_H
#define ZFOLLOW_H

/*
 * @brief 力位混合控制
 * @author K
 * @date 2025.06.25
 * 
 * 使用方法：
 * 1 动态创建ZFollow对象，在构造函数传入机械臂句柄
 * 2 调用Start，传入JSON文件路径
 * 3 此时已经开始执行，如果需要停止，调用Stop 
 * */
#include <utility>
#include <thread>
#include <chrono>

 #include <QObject>
 #include <QString>
 #include <QVector>
 #include <QJsonObject>
 #include <QJsonDocument>
 #include <QJsonArray>  
 #include <QJsonParseError>
 #include <QFile>
 #include <QDebug>
 #include <QVariant>
 #include <QMap>
 #include <QVariantMap>
 #include <QDir>

 #include <rm_define.h>
 #include <rm_interface.h>

 #include <QLoggingCategory>
  // in a header
 Q_DECLARE_LOGGING_CATEGORY(zf)

 #define ZLOG qCDebug(zf)
 #define ZERR qCCritical(zf)
 #define ZWARN qCWarning(zf)
 #define LOGDEBUG qDebug()<<__FILE__<<__LINE__

class ZFollow : public QObject
{
    Q_OBJECT
public:
    /// @brief ZFOLLOW构造函数
    /// @param fhandle 机械臂句柄 这里只是引用句柄，申请、释放句柄由外部其它啊对象执行；因为官方的句柄定义范围未明确说明错误范围，也无法在此检测句柄是否有效 
    /// @param parent 
    ZFollow(rm_robot_handle* fhandle, QObject *parent = nullptr);
    ~ZFollow();

    //============================================
    enum Status
    {
        Idle = 0,
        LoadingFile,
        Ready,
        Running,
        Paused,
        Error,
    };

    /// @brief 执行力位混合控制
    ///   包括
    ///     1. 力位数据载入
    ///     2. 解析数据
    ///     3. 力位控制 启动力位控制线程
    /// @param follow_data_path 
    /// @return 
    bool Start(QString follow_data_path);

    /// @brief 终止力位控制线程
    /// @return 
    bool Stop();
    // bool Pause();
    // bool Resume();


     
private:
    /// @brief 载入json数据文件，存放到本地
    ///    如果当前已存在数据，在读取成功之后会释放旧数据
    /// @param follow_data_path 
    /// @return true 成功 false 失败
    bool LoadFollowData(QString follow_data_path);  // 加载力位数据

    /// @brief 解析数据，存入对应的机械臂数据结构体
    ///    解析 m_follow_raw_data 到 m_follow_data
    ///    前提是文件正确载入
    /// @return 
    bool ParseFollowData();  // 解析力位数据

    void Run();  // 力位控制线程
    
private:
    rm_robot_handle* m_rbt;  // 机械臂句柄
    QVariantMap m_follow_raw_data;  // 力位数据
    QVector<rm_force_position_move_t> m_follow_data;  // 解析后的数据

    bool m_quit = false;  // 退出标志

    uint32_t m_cmd_delay = 50;  // 2条运动指令的间隔，单位ms
};

#endif // ZFOLLOW_H

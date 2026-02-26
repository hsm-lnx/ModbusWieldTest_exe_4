#include "zfollow.h"

 // in one source file
 Q_LOGGING_CATEGORY(zf, "ZFollow.log")



ZFollow::ZFollow(rm_robot_handle* fhandle, QObject *parent) : QObject(parent), m_rbt(fhandle)
{
}

ZFollow::~ZFollow()
{
}

bool ZFollow::Start(QString follow_data_path)
{
    m_quit = false;

    // 1 加载跟随数据
    if(!LoadFollowData(follow_data_path)) return false;

    // 2 解析跟随数据
    if(!ParseFollowData()) return false;

    // 3 启动运动线程
    std::thread m_thread(&ZFollow::Run, this);
    m_thread.detach();

    return false;
}

bool ZFollow::Stop()
{
    ZLOG << "stop follow";
    m_quit = true;
    return true;
}

bool ZFollow::LoadFollowData(QString follow_data_path)
{
    bool ret = false;
    // 固定JSON文件所在的基准目录
    QString baseDir = "D:/Qtfiles/ModbusWieldTest_exe_4/generatred_weld_path";
    // 构建完整的绝对路径（基准目录 + 文件名）
    QString absolutePath = QDir(baseDir).absoluteFilePath(follow_data_path);
    // 验证文件是否存在
    if (!QFile::exists(absolutePath)) {
        LOGDEBUG << "文件不存在:" << absolutePath;
        return false;
    }

    QString content;
    QJsonParseError error;
    QJsonDocument json_doc;
    QVariantMap follow_data_raw;
    QFile file(absolutePath);  // 使用固定目录构建的绝对路径打开

    // 1 检查文件是否存在（使用构建后的绝对路径）
    if(!QFile::exists(absolutePath)) goto error1;

    // 2 读取文件内容
    if(!file.open(QIODevice::ReadOnly)) goto error2;

    // 读取所有数据 如果文件过大会卡，如果有需求再做优化
    content = file.readAll();
    file.close();

    // 3 内容转换为QJson
    json_doc = QJsonDocument::fromJson(content.toUtf8(), &error);
    if(error.error != QJsonParseError::NoError) goto error3;

    // 4 转换为QVariantMap
    follow_data_raw = json_doc.object().toVariantMap();
    // 检查数量是否足够
    if(follow_data_raw.count() < 1) goto error4;
    // MARK 是否有必要在此做最小数量检测？？？

    // 转移获取的参数
    m_follow_raw_data = std::move(follow_data_raw);
    goto sucess;

error1:
    ZERR << "load follow data failed, file not exist";
    goto done;

error2:
    ZERR << "load follow data failed, open file failed";
    goto done;

error3:
    ZERR << "load follow data failed, parse json failed, error: " << error.errorString();
    goto done;

error4:
    ZERR << "load follow data failed, data count less than 1";
    goto done;

sucess:
    ret = true;
    ZLOG << "load follow data success";

done:
    return ret;
}

#include <QDebug>
#include <QDir>
bool ZFollow::ParseFollowData()
{
    bool ret = false;
    
    auto fd = m_follow_raw_data["pose"];
    QVariantList weld_path = fd.toList();
    int weild_ct = weld_path.count();

    QVector<rm_force_position_move_t> follow_data(weild_ct);
    int i = 0;

    rm_force_position_move_t rfp;

    if(weild_ct < 1) goto error1;

    rfp.flag = 1;  // 标志位, 1: 指令目标是位姿(pose)
    rfp.sensor = 1;  // 传感器类型, 1: 使用末端六维力传感器
    rfp.mode = 1;  // 控制坐标系, 1: 沿工具坐标系进行力控
    rfp.follow = true;  // 这里使用低跟随跟随性差但是运动不会一抖一抖的
    rfp.control_mode[0] = 2;  // 力控模式, 4: 力控模式
    rfp.control_mode[1] = 2;
    rfp.control_mode[2] = 2;
    rfp.control_mode[3] = 2;
    rfp.control_mode[4] = 2;
    rfp.control_mode[5] = 2;
    rfp.desired_force[0] = 5.5;  // 期望力, 这里不设置期望力
    rfp.desired_force[1] = -4;
    rfp.desired_force[2] = -2.8;
    rfp.desired_force[3] = 0;  
    rfp.desired_force[4] = 0;  
    rfp.desired_force[5] = 0;  
    rfp.limit_vel[0] = 0.2;  // 力控轴的最大线速度和最大角速度限制，只对开启力控方向生效。
    rfp.limit_vel[1] = 0.2;  
    rfp.limit_vel[2] = 0.2;  
    rfp.limit_vel[3] = 1.0;  
    rfp.limit_vel[4] = 1.0;  
    rfp.limit_vel[5] = 1.0;  
    rfp.trajectory_mode = 0;  // 轨迹模式 (仅在高跟随模式下生效): 0 -> 完全透传模式，不对预计算路径做额外处理，最适合本场景
    

    for(const auto& item : weld_path)  // 控制坐标系, 1: 沿工具坐标系进行力控
    {
        auto vmitem = item.toList();
        rfp.pose.position.x = vmitem[0].toDouble();  // 单位: mm -> m
        rfp.pose.position.y = vmitem[1].toDouble();  // 单位: mm -> m
        rfp.pose.position.z = vmitem[2].toDouble();  // 单位: mm -> m
        rfp.pose.euler.rx = vmitem[3].toDouble();  // 单位: deg -> rad
        rfp.pose.euler.ry = vmitem[4].toDouble();  // 单位: deg -> rad
        rfp.pose.euler.rz = vmitem[5].toDouble();  // 单位: deg -> rad

        follow_data[i] = std::move(rfp);
        i++;
    }

    m_follow_data = std::move(follow_data);
    goto sucess;

error1:
    ZERR << "parse follow data failed, data count less than 1";
    goto done;

sucess:
    ret = true;
    ZLOG << "parse follow data success";

done:
    return ret;
}

void ZFollow::Run()
{
    ZLOG << tr("力位控制线程开始");

    int i = 0;
    int err = 0;  // 运动指令错误代码

    // mark 这里是不是有一些需要进行的动作，比如走到初始位姿??

    // 1 循环执行力位控制
    while(true)
    {
        if(m_quit)
        {
            ZLOG << tr("力位控制线程退出");
            break;
        }
        
        if(i >= m_follow_data.size())
        {
            ZLOG << tr("力位控制线程正常执行完毕");
            break;

        }

        // 2 发送力位控制指令
        const rm_force_position_move_t& rfp = m_follow_data[i];

        err = rm_force_position_move(m_rbt, rfp);
        if(err != 0)
        {
            ZERR << tr("力位控制失败, 错误代码: ") << err;
            // break;
        }

        std::this_thread::sleep_for(std::chrono::milliseconds(m_cmd_delay));  // 延时100ms
        ZLOG << tr("力位控制指令发送成功, 指令编号: ") << i;
        i++;
    }


    ZLOG << tr("力位控制线程结束");
}

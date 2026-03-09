#ifndef MYTCP_H
#define MYTCP_H

#include "qmodbustcpclient.h"
#include <QObject>
#include <QModbusTcpClient>
#include <QModbusDataUnit>
#include <QDebug>
#include <QQueue>
#include <QDateTime>
#include <QTimer>
#include <QVariant>

#define LOGDEBUG qDebug()<<__FILE__<<__LINE__

/***保活机制使用***/
// 连接状态枚举
enum class ConnectionState {
    Disconnected,       // 未连接
    Connecting,         // 正在连接
    Connected,          // 已连接
    HeartbeatChecking,  // 心跳检测中
    Reconnecting,       // 正在重连
    ConnectionLost      // 连接丢失
};

// 连接质量统计
struct ConnectionQuality {
    qint64 totalRequests = 0;       // 总请求数
    qint64 successfulRequests = 0;  // 成功请求数
    qint64 failedRequests = 0;      // 失败请求数
    qint64 timeoutRequests = 0;     // 超时请求数
    double averageLatency = 0.0;    // 平均延迟(ms)
    QQueue<qint64> latencyHistory;  // 延迟历史记录
    QDateTime lastHeartbeatTime;    // 最后心跳时间
    int consecutiveFailures = 0;    // 连续失败次数
};


class ModbusTCP : public QObject
{
    Q_OBJECT

public:
    explicit ModbusTCP(QObject *parent = nullptr);
    ~ModbusTCP();

    // 初始化
    void initModbus();
    
    // 连接管理
    void connectToModbus(const QString &ip, int port);
    void disconnectFromModbus();
    
    // 数据读写
    bool readModbusData(int typeNum, int startAdd, quint16 numbers);
    bool writeModbusData(int typeNum, int startAdd, const QVector<quint16>& values, quint16 multiNum);
    
    // 保活机制控制
    void enableKeepAlive(bool enable);
    void setKeepAliveInterval(int intervalMs);
    void setHeartbeatTimeout(int timeoutMs);
    void setMaxReconnectAttempts(int maxAttempts);
    
    // 状态查询
    bool isConnected() const;
    ConnectionState getConnectionState() const;
    ConnectionQuality getConnectionQuality() const;
    QString getConnectionStateString() const;

    QModbusTcpClient *My_client;

signals:
    void signal_stateChanged(bool flags);           // 连接状态变化
    void signal_connectionQualityChanged(const ConnectionQuality &quality);
    void signal_heartbeatTimeout();                  // 心跳超时
    void signal_reconnectAttempt(int attempt, int maxAttempts);
    void signal_reconnectSuccess();
    void signal_reconnectFailed();
    void signal_readCoils(QVector<quint16> vAllData);
    void signal_readRegisters(QVector<quint16> valueList);

private slots:
    void slot_stateChanged();
    void slot_readReadyCoils();
    void slot_readReadyRegisters();
    
    // 保活机制相关槽函数
    void slot_keepAliveTimeout();           // 保活定时器超时
    void slot_heartbeatResponse();          // 心跳响应
    void slot_heartbeatTimeout();           // 心跳超时
    void slot_reconnectTimeout();           // 重连定时器超时

private:
    // 初始化TCP KeepAlive参数
    void setupTcpKeepAlive();
    
    // 心跳检测
    void startHeartbeat();
    void stopHeartbeat();
    void sendHeartbeat();
    bool checkHeartbeatResponse();
    
    // 自动重连
    void startReconnect();
    void stopReconnect();
    void attemptReconnect();
    
    // 连接质量统计
    void updateConnectionQuality(bool success, qint64 latency = -1);
    void resetConnectionQuality();
    
    // 辅助函数
    void setConnectionState(ConnectionState state);
    void logConnectionState();

    // 连接参数
    QString m_serverIp;
    int m_serverPort;
    
    // 状态管理
    ConnectionState m_connectionState;
    ConnectionQuality m_connectionQuality;
    
    // 保活定时器
    QTimer *m_keepAliveTimer = nullptr;     // 保活检测定时器
    QTimer *m_heartbeatTimer = nullptr;     // 心跳超时定时器
    QTimer *m_reconnectTimer = nullptr;     // 重连定时器
    
    // 保活参数
    bool m_keepAliveEnabled = true;
    int m_keepAliveInterval = 5000;         // 保活间隔(ms)
    int m_heartbeatTimeout = 3000;          // 心跳超时(ms)
    int m_maxReconnectAttempts = 5;         // 最大重连次数
    int m_currentReconnectAttempt = 0;      // 当前重连次数
    
    // 心跳检测
    bool m_waitingForHeartbeat = false;
    QDateTime m_lastHeartbeatSent;
    quint16 m_heartbeatRequestId = 0;
    
    // 统计
    static const int MAX_LATENCY_HISTORY = 10;
};

#endif // MYTCP_H

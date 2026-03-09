// mytcp.cpp
#include "mytcp.h"
#include <QTcpSocket>

ModbusTCP::ModbusTCP(QObject *parent)
    : QObject{parent}
    , m_connectionState(ConnectionState::Disconnected)
{
    this->initModbus();
    setupTcpKeepAlive();
}

ModbusTCP::~ModbusTCP()
{
    stopHeartbeat();
    stopReconnect();

    if (m_keepAliveTimer) {
        m_keepAliveTimer->stop();
        delete m_keepAliveTimer;
    }
    if (m_heartbeatTimer) {
        m_heartbeatTimer->stop();
        delete m_heartbeatTimer;
    }
    if (m_reconnectTimer) {
        m_reconnectTimer->stop();
        delete m_reconnectTimer;
    }

    if (My_client) {
        My_client->disconnectDevice();
        delete My_client;
    }
}

void ModbusTCP::initModbus()
{
    My_client = new QModbusTcpClient(this);

    // 连接状态变化信号
    connect(My_client, &QModbusTcpClient::stateChanged,
            this, &ModbusTCP::slot_stateChanged);

    // 错误处理
    connect(My_client, &QModbusTcpClient::errorOccurred,
            [this](QModbusDevice::Error error) {
        LOGDEBUG << "Modbus错误:" << error << My_client->errorString();
        updateConnectionQuality(false);
    });
}

void ModbusTCP::setupTcpKeepAlive()
{
    // 创建保活定时器
    m_keepAliveTimer = new QTimer(this);
    m_keepAliveTimer->setInterval(m_keepAliveInterval);
    connect(m_keepAliveTimer, &QTimer::timeout,
            this, &ModbusTCP::slot_keepAliveTimeout);

    // 创建心跳超时定时器
    m_heartbeatTimer = new QTimer(this);
    m_heartbeatTimer->setSingleShot(true);
    connect(m_heartbeatTimer, &QTimer::timeout,
            this, &ModbusTCP::slot_heartbeatTimeout);

    // 创建重连定时器
    m_reconnectTimer = new QTimer(this);
    m_reconnectTimer->setSingleShot(true);
    connect(m_reconnectTimer, &QTimer::timeout,
            this, &ModbusTCP::slot_reconnectTimeout);
}

void ModbusTCP::connectToModbus(const QString &ip, int port)
{
    if (!My_client) {
        return;
    }

    // 保存连接参数
    m_serverIp = ip;
    m_serverPort = port;

    if (My_client->state() != QModbusDevice::ConnectedState) {
        setConnectionState(ConnectionState::Connecting);

        My_client->setConnectionParameter(
            QModbusDevice::NetworkAddressParameter, ip);
        My_client->setConnectionParameter(
            QModbusDevice::NetworkPortParameter, port);

        // 设置响应超时参数
        My_client->setTimeout(5000);

        My_client->connectDevice();

        LOGDEBUG << "正在连接Modbus服务器:" << ip << ":" << port;
    } else {
        LOGDEBUG << "已经处于连接状态";
    }
}

void ModbusTCP::disconnectFromModbus()
{
    stopHeartbeat();
    stopReconnect();

    if (My_client) {
        My_client->disconnectDevice();
    }

    setConnectionState(ConnectionState::Disconnected);
    resetConnectionQuality();
}

void ModbusTCP::slot_stateChanged()
{
    auto state = My_client->state();
    LOGDEBUG << "Modbus状态变化:" << state;

    switch (state) {
    case QModbusDevice::ConnectedState:
        setConnectionState(ConnectionState::Connected);
        emit signal_stateChanged(true);

        // 启动保活机制
        if (m_keepAliveEnabled) {
            startHeartbeat();
        }

        // 重置重连计数
        m_currentReconnectAttempt = 0;
        break;

    case QModbusDevice::UnconnectedState:
        setConnectionState(ConnectionState::Disconnected);
        emit signal_stateChanged(false);

        // 停止保活
        stopHeartbeat();

        // 触发自动重连
        if (m_keepAliveEnabled && m_currentReconnectAttempt < m_maxReconnectAttempts) {
            startReconnect();
        }
        break;

    case QModbusDevice::ConnectingState:
        setConnectionState(ConnectionState::Connecting);
        break;

    default:
        break;
    }
}

// ========== 保活机制实现 ==========

void ModbusTCP::enableKeepAlive(bool enable)
{
    m_keepAliveEnabled = enable;

    if (enable && isConnected()) {
        startHeartbeat();
    } else {
        stopHeartbeat();
    }
}

void ModbusTCP::setKeepAliveInterval(int intervalMs)
{
    m_keepAliveInterval = intervalMs;
    if (m_keepAliveTimer) {
        m_keepAliveTimer->setInterval(intervalMs);
    }
}

void ModbusTCP::setHeartbeatTimeout(int timeoutMs)
{
    m_heartbeatTimeout = timeoutMs;
}

void ModbusTCP::setMaxReconnectAttempts(int maxAttempts)
{
    m_maxReconnectAttempts = maxAttempts;
}

void ModbusTCP::startHeartbeat()
{
    if (!m_keepAliveTimer->isActive()) {
        m_keepAliveTimer->start();
        LOGDEBUG << "心跳检测已启动，间隔:" << m_keepAliveInterval << "ms";
    }
}

void ModbusTCP::stopHeartbeat()
{
    if (m_keepAliveTimer->isActive()) {
        m_keepAliveTimer->stop();
    }
    if (m_heartbeatTimer->isActive()) {
        m_heartbeatTimer->stop();
    }
    m_waitingForHeartbeat = false;
}

void ModbusTCP::sendHeartbeat()
{
    if (!isConnected() || m_waitingForHeartbeat) {
        return;
    }

    // 使用读取设备标识作为心跳（功能码0x2B）
    // 或者读取一个固定的状态寄存器
    m_lastHeartbeatSent = QDateTime::currentDateTime();
    m_waitingForHeartbeat = true;
    m_heartbeatRequestId++;

    // 发送心跳请求：读取一个固定的寄存器（例如设备状态寄存器）
    // 这里使用读取输入寄存器作为心跳检测
    QModbusDataUnit heartbeatUnit(QModbusDataUnit::InputRegisters, 0, 1);

    if (auto *reply = My_client->sendReadRequest(heartbeatUnit, 1)) {
        if (!reply->isFinished()) {
            connect(reply, &QModbusReply::finished, [this, reply]() {
                if (reply->error() == QModbusDevice::NoError) {
                    slot_heartbeatResponse();
                } else {
                    LOGDEBUG << "心跳响应错误:" << reply->error();
                    updateConnectionQuality(false);
                }
                reply->deleteLater();
            });

            // 启动超时定时器
            m_heartbeatTimer->start(m_heartbeatTimeout);
        } else {
            reply->deleteLater();
            updateConnectionQuality(false);
        }
    } else {
        LOGDEBUG << "发送心跳请求失败";
        updateConnectionQuality(false);
    }
}

bool ModbusTCP::checkHeartbeatResponse()
{
    if (!m_waitingForHeartbeat) {
        return true; // 没有在等待心跳响应
    }

    // 检查是否超时
    qint64 elapsed = m_lastHeartbeatSent.msecsTo(QDateTime::currentDateTime());
    return elapsed < m_heartbeatTimeout;
}

void ModbusTCP::slot_keepAliveTimeout()
{
    // 保活定时器触发，发送心跳
    if (isConnected()) {
        if (m_waitingForHeartbeat) {
            // 上一次心跳还未响应，判定为超时
            LOGDEBUG << "上一次心跳未响应，连接可能异常";
            updateConnectionQuality(false);

            // 连续失败次数增加
            m_connectionQuality.consecutiveFailures++;

            if (m_connectionQuality.consecutiveFailures >= 3) {
                // 连续3次失败，判定连接丢失
                LOGDEBUG << "连续心跳失败，判定连接丢失";
                setConnectionState(ConnectionState::ConnectionLost);
                emit signal_heartbeatTimeout();

                // 断开并触发重连
                My_client->disconnectDevice();
                return;
            }
        }

        sendHeartbeat();
    }
}

void ModbusTCP::slot_heartbeatResponse()
{
    // 心跳响应成功
    m_waitingForHeartbeat = false;
    m_heartbeatTimer->stop();

    qint64 latency = m_lastHeartbeatSent.msecsTo(QDateTime::currentDateTime());
    m_connectionQuality.lastHeartbeatTime = QDateTime::currentDateTime();
    m_connectionQuality.consecutiveFailures = 0;

    updateConnectionQuality(true, latency);

    LOGDEBUG << "心跳响应成功，延迟:" << latency << "ms";
}

void ModbusTCP::slot_heartbeatTimeout()
{
    // 心跳超时
    m_waitingForHeartbeat = false;
    LOGDEBUG << "心跳超时";

    updateConnectionQuality(false);
    m_connectionQuality.consecutiveFailures++;

    if (m_connectionQuality.consecutiveFailures >= 3) {
        LOGDEBUG << "连续心跳超时，判定连接丢失";
        setConnectionState(ConnectionState::ConnectionLost);
        emit signal_heartbeatTimeout();

        My_client->disconnectDevice();
    }
}

// ========== 自动重连机制 ==========

void ModbusTCP::startReconnect()
{
    if (m_currentReconnectAttempt >= m_maxReconnectAttempts) {
        LOGDEBUG << "达到最大重连次数，放弃重连";
        emit signal_reconnectFailed();
        return;
    }

    setConnectionState(ConnectionState::Reconnecting);
    m_currentReconnectAttempt++;

    emit signal_reconnectAttempt(m_currentReconnectAttempt, m_maxReconnectAttempts);

    // 使用指数退避算法计算重连间隔
    int reconnectDelay = qMin(1000 * (1 << (m_currentReconnectAttempt - 1)), 30000);
    LOGDEBUG << "将在" << reconnectDelay << "ms后尝试第"
             << m_currentReconnectAttempt << "次重连";

    m_reconnectTimer->start(reconnectDelay);
}

void ModbusTCP::stopReconnect()
{
    if (m_reconnectTimer->isActive()) {
        m_reconnectTimer->stop();
    }
    m_currentReconnectAttempt = 0;
}

void ModbusTCP::attemptReconnect()
{
    if (isConnected()) {
        LOGDEBUG << "已经连接，取消重连";
        stopReconnect();
        return;
    }

    LOGDEBUG << "执行第" << m_currentReconnectAttempt << "次重连尝试";
    connectToModbus(m_serverIp, m_serverPort);
}

void ModbusTCP::slot_reconnectTimeout()
{
    attemptReconnect();
}

// ========== 连接质量统计 ==========

void ModbusTCP::updateConnectionQuality(bool success, qint64 latency)
{
    m_connectionQuality.totalRequests++;

    if (success) {
        m_connectionQuality.successfulRequests++;
        if (latency > 0) {
            m_connectionQuality.latencyHistory.enqueue(latency);
            if (m_connectionQuality.latencyHistory.size() > MAX_LATENCY_HISTORY) {
                m_connectionQuality.latencyHistory.dequeue();
            }

            // 计算平均延迟
            qint64 sum = 0;
            for (auto l : m_connectionQuality.latencyHistory) {
                sum += l;
            }
            m_connectionQuality.averageLatency =
                static_cast<double>(sum) / m_connectionQuality.latencyHistory.size();
        }
    } else {
        m_connectionQuality.failedRequests++;
        if (m_waitingForHeartbeat) {
            m_connectionQuality.timeoutRequests++;
        }
    }

    emit signal_connectionQualityChanged(m_connectionQuality);
}

void ModbusTCP::resetConnectionQuality()
{
    m_connectionQuality = ConnectionQuality();
}

// ========== 状态查询接口 ==========

bool ModbusTCP::isConnected() const
{
    return My_client && My_client->state() == QModbusDevice::ConnectedState;
}

ConnectionState ModbusTCP::getConnectionState() const
{
    return m_connectionState;
}

ConnectionQuality ModbusTCP::getConnectionQuality() const
{
    return m_connectionQuality;
}

QString ModbusTCP::getConnectionStateString() const
{
    switch (m_connectionState) {
    case ConnectionState::Disconnected:
        return "未连接";
    case ConnectionState::Connecting:
        return "正在连接";
    case ConnectionState::Connected:
        return "已连接";
    case ConnectionState::HeartbeatChecking:
        return "心跳检测中";
    case ConnectionState::Reconnecting:
        return "正在重连";
    case ConnectionState::ConnectionLost:
        return "连接丢失";
    default:
        return "未知状态";
    }
}

void ModbusTCP::setConnectionState(ConnectionState state)
{
    if (m_connectionState != state) {
        m_connectionState = state;
        logConnectionState();
    }
}

void ModbusTCP::logConnectionState()
{
    LOGDEBUG << "连接状态:" << getConnectionStateString();
}

// ========== 数据读写接口（保持原有功能） ==========

bool ModbusTCP::readModbusData(int typeNum, int startAdd, quint16 numbers)
{
    if (!isConnected()) {
        LOGDEBUG << "读取失败：未连接";
        return false;
    }

    // 记录请求时间用于统计
    QDateTime requestTime = QDateTime::currentDateTime();

    QModbusDataUnit ReadUnit;
    if (typeNum == 1) {
        ReadUnit = QModbusDataUnit(QModbusDataUnit::Coils, startAdd, numbers);
    } else if (typeNum == 2) {
        ReadUnit = QModbusDataUnit(QModbusDataUnit::DiscreteInputs, startAdd, numbers);
    } else if (typeNum == 3) {
        ReadUnit = QModbusDataUnit(QModbusDataUnit::HoldingRegisters, startAdd, numbers);
    } else if (typeNum == 4) {
        ReadUnit = QModbusDataUnit(QModbusDataUnit::InputRegisters, startAdd, numbers);
    } else {
        LOGDEBUG << "读取寄存器类型错误";
        return false;
    }

    if (auto *reply = My_client->sendReadRequest(ReadUnit, 1)) {
        if (!reply->isFinished()) {
            if (typeNum == 1 || typeNum == 2) {
                connect(reply, &QModbusReply::finished,
                        this, &ModbusTCP::slot_readReadyCoils);
            }
            if (typeNum == 3 || typeNum == 4) {
                connect(reply, &QModbusReply::finished,
                        this, &ModbusTCP::slot_readReadyRegisters);
            }

            // 连接统计更新
            connect(reply, &QModbusReply::finished, [this, requestTime, reply]() {
                qint64 latency = requestTime.msecsTo(QDateTime::currentDateTime());
                updateConnectionQuality(
                    reply->error() == QModbusDevice::NoError, latency);
            });

            return true;
        } else {
            reply->deleteLater();
            updateConnectionQuality(false);
            return false;
        }
    } else {
        LOGDEBUG << "读取错误：" << My_client->errorString();
        updateConnectionQuality(false);
        return false;
    }
}

bool ModbusTCP::writeModbusData(int typeNum, int startAdd,
                                const QVector<quint16>& values,
                                quint16 multiNum)
{
    if (!isConnected()) {
        LOGDEBUG << "写入失败：未连接";
        return false;
    }

    QModbusDataUnit writeUnit;
    int writenum = values.size();
    quint16 writeNum = static_cast<quint16>(writenum);

    if (typeNum == 5) {
        bool coilvalue = (values[0] & 1) != 0;
        writeUnit = QModbusDataUnit(QModbusDataUnit::Coils, startAdd, 1);
        writeUnit.setValue(0, coilvalue ? 1 : 0);
    } else if (typeNum == 6) {
        writeUnit = QModbusDataUnit(QModbusDataUnit::HoldingRegisters, startAdd, 1);
        writeUnit.setValue(0, values[0]);
    } else if (typeNum == 15) {
        if (multiNum > (writeNum * 16)) {
            LOGDEBUG << "写入线圈数量错误";
            return false;
        }
        bool shouldBreak = false;
        writeUnit = QModbusDataUnit(QModbusDataUnit::Coils, startAdd, multiNum);
        for (int i = 0; i < writenum; i++) {
            if (shouldBreak) break;
            quint16 curvalue = values[i];
            for (int j = 0; j < 16; j++) {
                if (static_cast<quint16>(i * 16 + j) > multiNum) {
                    shouldBreak = true;
                    break;
                }
                bool curcoil = ((curvalue & (1 << j)) != 0);
                writeUnit.setValue(i * 16 + j, curcoil ? 1 : 0);
            }
        }
    } else if (typeNum == 16) {
        if (multiNum != writeNum) {
            LOGDEBUG << "写入寄存器数量错误";
            return false;
        }
        writeUnit = QModbusDataUnit(QModbusDataUnit::HoldingRegisters, startAdd, multiNum);
        for (int i = 0; i < writenum; i++) {
            writeUnit.setValue(i, values[i]);
        }
    } else {
        LOGDEBUG << "写入类型错误";
        return false;
    }

    QDateTime requestTime = QDateTime::currentDateTime();

    if (auto *reply = My_client->sendWriteRequest(writeUnit, 1)) {
        if (!reply->isFinished()) {
            connect(reply, &QModbusReply::finished, [this, reply, requestTime]() {
                if (reply->error() == QModbusDevice::NoError) {
                    LOGDEBUG << "写入成功";
                    qint64 latency = requestTime.msecsTo(QDateTime::currentDateTime());
                    updateConnectionQuality(true, latency);
                } else {
                    LOGDEBUG << "写入返回错误:" << reply->error();
                    updateConnectionQuality(false);
                }
                reply->deleteLater();
            });
            return true;
        } else {
            reply->deleteLater();
            updateConnectionQuality(false);
            return false;
        }
    } else {
        LOGDEBUG << "写入请求发送失败";
        updateConnectionQuality(false);
        return false;
    }
}

void ModbusTCP::slot_readReadyCoils()
{
    auto reply = qobject_cast<QModbusReply *>(sender());
    if (!reply) {
        return;
    }

    if (reply->error() == QModbusDevice::NoError) {
        const QModbusDataUnit unit = reply->result();
        QVector<quint16> vAllData;

        for (uint i = 0; i < unit.valueCount(); i++) {
            vAllData.append(unit.value(i));
        }

        emit signal_readCoils(vAllData);
    } else {
        LOGDEBUG << "读取线圈错误:" << reply->error();
        updateConnectionQuality(false);
    }

    reply->deleteLater();
}

void ModbusTCP::slot_readReadyRegisters()
{
    auto reply = qobject_cast<QModbusReply *>(sender());
    if (!reply) {
        return;
    }

    if (reply->error() == QModbusDevice::NoError) {
        const QModbusDataUnit unit = reply->result();
        QVector<quint16> valueList;

        for (uint i = 0; i < unit.valueCount(); i++) {
            valueList.append(unit.value(i));
        }

        emit signal_readRegisters(valueList);
    } else {
        LOGDEBUG << "读取寄存器错误:" << reply->error();
        updateConnectionQuality(false);
    }

    reply->deleteLater();
}

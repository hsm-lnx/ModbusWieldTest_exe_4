#ifndef MYTCP_H
#define MYTCP_H

#include "qmodbustcpclient.h"
#include <QObject>
#include <QModbusTcpClient>
#include <QModbusDataUnit>
#include <QDebug>
#include <QVariant>

#define LOGDEBUG qDebug()<<__FILE__<<__LINE__

class ModbusTCP : public QObject
{
    Q_OBJECT

public:
    explicit ModbusTCP(QObject *parent = nullptr);
    ~ModbusTCP();

    void initModbus();

    void connectToModbus(QString ip, int port);

    bool readModbusData(int typeNum, int startAdd, quint16 numbers);
    bool writeModbusData(int typeNum, int startAdd, const QVector<quint16>& values,quint16 multiNum);

    QModbusTcpClient *My_client;

signals:
    void signal_stateChanged(bool flags);   //供主窗体程序使用
    void signal_readCoils(QVector<quint16> vAllData);
    void signal_readRegisters(QVector<quint16> valueList);

private slots:
    void slot_stateChanged();
    void slot_readReadyCoils();
    void slot_readReadyRegisters();

};

#endif // MYTCP_H

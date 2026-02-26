#include "mytcp.h"

ModbusTCP::ModbusTCP(QObject *parent)
    : QObject{parent}
{
    this->initModbus();
}

ModbusTCP::~ModbusTCP()
{}

void ModbusTCP::initModbus()
{
    My_client = new QModbusTcpClient();

    connect(My_client, &QModbusTcpClient::stateChanged, this, &ModbusTCP::slot_stateChanged);  //本链接中的信号是随着My_client状态变化自动形成的
}

/**
本函数中发射的信号在主窗体程序中链接槽函数
**/
void ModbusTCP::slot_stateChanged()
{
    LOGDEBUG<<My_client->state();
    if(My_client->state() == QModbusDevice::ConnectedState)
    {
        emit signal_stateChanged(true);
    }
    else if(My_client->state() == QModbusDevice::UnconnectedState)
    {
        emit signal_stateChanged(false);
    }
}


void ModbusTCP::connectToModbus(QString ip, int port)
{
    if(!My_client){
        return;
    }

    if(My_client->state() != QModbusDevice::ConnectedState){
        My_client->setConnectionParameter(QModbusDevice::NetworkAddressParameter, ip);
        My_client->setConnectionParameter(QModbusDevice::NetworkPortParameter, port);
        My_client->connectDevice();
    }
}


/**
读取线圈或寄存器中的信息
typeNum: 1_coils 2_DiscreteInputs 3_HoldingRegisters 4_InputRegisters
***/
bool ModbusTCP::readModbusData(int typeNum, int startAdd, quint16 numbers)
{
    if(My_client->state() != QModbusDevice::ConnectedState){
        return false;
    }
    //确定寄存器/线圈类型
    QModbusDataUnit ReadUnit;  //对应着1bit或16bit数据单位
    if(typeNum == 1){
        ReadUnit = QModbusDataUnit(QModbusDataUnit::Coils, startAdd, numbers);
    }
    else if(typeNum == 2){
        ReadUnit = QModbusDataUnit(QModbusDataUnit::DiscreteInputs, startAdd, numbers);
    }
    else if(typeNum == 3){
        ReadUnit = QModbusDataUnit(QModbusDataUnit::HoldingRegisters, startAdd, numbers);
    }
    else if(typeNum == 4){
        ReadUnit = QModbusDataUnit(QModbusDataUnit::InputRegisters, startAdd, numbers);
    }
    else{
        LOGDEBUG<<"读取寄存器类型错误";
        return false;
    }
    LOGDEBUG<<"readModbusData typeNum"<<typeNum;

    //根据读取对象类型选择不同的读取结果处理策略
    if(auto *reply = My_client->sendReadRequest(ReadUnit, 1))  //此处发送指令开始读取
    {
        if(!reply->isFinished())
        {
            if(typeNum == 1 || typeNum == 2)
            {
                connect(reply, &QModbusReply::finished, this, &ModbusTCP::slot_readReadyCoils);
                //finished信号触发，读取完毕，在槽函数中取出读到数据，通过信号发给主窗口槽函数处理
            }
            if(typeNum == 3 || typeNum == 4)
            {
                connect(reply, &QModbusReply::finished, this, &ModbusTCP::slot_readReadyRegisters);
            }
            return true;
        }
        else
        {
            reply->deleteLater();
            return false;
        }
    }
    else
    {
        LOGDEBUG<<"读取错误："+My_client->errorString();
        return false;
    }
}

bool ModbusTCP::writeModbusData(int typeNum, int startAdd, const QVector<quint16>& values, quint16 multiNum)
{
    if(My_client->state() != QModbusDevice::ConnectedState)
    {
        return false;
    }

    //确定寄存器类型
    QModbusDataUnit writeUnit;
    int writenum = values.size();
    quint16 writeNum = static_cast<quint16>(writenum);

    if(typeNum == 5)
    {
        bool coilvalue = (values[0] & 1) != 0;
        writeUnit = QModbusDataUnit(QModbusDataUnit::Coils,startAdd,1);   //写入一个线圈的数据
        writeUnit.setValue(0,coilvalue?1:0);

    }
    else if(typeNum == 6)
    {
        writeUnit = QModbusDataUnit(QModbusDataUnit::HoldingRegisters,startAdd,1);   //写入一个寄存器数据
        writeUnit.setValue(0,values[0]);
    }
    else if(typeNum == 15)
    {
        if(multiNum > (writeNum*16))
        {
            LOGDEBUG << "写入线圈数量错误";
            return false;
        }
        bool shouldBreak = false;
        writeUnit = QModbusDataUnit(QModbusDataUnit::Coils,startAdd,multiNum);
        for(int i=0; i<writenum; i++)
        {
            if(shouldBreak){
                break;
            }
            quint16 curvalue = values[i];
            for(int j=0; j<16; j++)
            {
                if(static_cast<quint16>(i*16+j) > multiNum){
                    shouldBreak = true;
                    break;
                }
                bool curcoil = ((curvalue & (1<<j)) != 0);
                writeUnit.setValue(i*16+j, curcoil ? 1:0);
            }
        }
    }
    else if(typeNum == 16)
    {
        if(multiNum != writeNum)
        {
            LOGDEBUG << "写入寄存器数量错误";
            return false;
        }
        writeUnit = QModbusDataUnit(QModbusDataUnit::HoldingRegisters,startAdd,multiNum);
        for(int i=0; i<writenum; i++)
        {
            writeUnit.setValue(i,values[i]);
        }
    }
    else
    {
        LOGDEBUG<<"写入类型错误";
        return false;
    }
    LOGDEBUG<<"writeModbusData typeNum:"<<typeNum<<"   multiNum:"<<multiNum;
    if(auto *reply = My_client->sendWriteRequest(writeUnit,1))
    {
        if(!reply->isFinished())
        {
            connect(reply,&QModbusReply::finished,this,[reply]()
            {
                if(reply->error() == QModbusDevice::NoError)
                {
                    LOGDEBUG<<"写入成功:";
                    reply->deleteLater();
                    return true;
                }
                else
                {
                    LOGDEBUG<<"写入返回错误:"<<reply->error();
                    reply->deleteLater();
                    return false;
                }
            });
        }
        else
        {
            reply->deleteLater();
            return false;
        }
    }
    else
    {
        LOGDEBUG<<"写入错误:" + My_client->errorString();
        return false;
    }
    return true;
}



void ModbusTCP::slot_readReadyCoils()
{
    QVector<quint16> vALLData;
    QModbusReply *reply = qobject_cast<QModbusReply *>(sender());
    if(!reply)
    {
        LOGDEBUG<<"读取Coils/DiscreteInputs错误";
        return;
    }

    if(reply->error() == QModbusDevice::NoError)
    {
        const QModbusDataUnit unit = reply->result();   //此处取到了读取结果
        vALLData = unit.values();
        emit signal_readCoils(vALLData);
    }
    else
    {
        LOGDEBUG<<"Coils/DiscreteInputs回复错误"<<reply->error();
    }
    reply->deleteLater();
}

void ModbusTCP::slot_readReadyRegisters()
{
    QModbusReply *reply = qobject_cast<QModbusReply *>(sender());
    if(!reply)
    {
        LOGDEBUG<<"读取InputRegisters/HoldingRegisters错误";
        return;
    }
    if(reply->error() == QModbusDevice::NoError)
    {
        const QModbusDataUnit unit = reply->result();
        auto valueList = unit.values();
        //int nSize = valueList.size();
        emit signal_readRegisters(valueList);
    }
    else
    {
        LOGDEBUG<<"保持/输入寄存器回复错误:"<<reply->error();
    }
    reply->deleteLater();
}









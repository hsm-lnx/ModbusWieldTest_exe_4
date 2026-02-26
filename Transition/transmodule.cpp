#include "transmodule.h"

TransModule::TransModule(QObject *parent)
    : QObject{parent}
{
}


void TransModule::slot_recvTrans(QVector<int> trans)
{
    int res = 0;
    int res2 = 0;
    int res3 = 0;
    QVector<int> result;
    QVector<quint16> vector;
    if(trans[4] == 1){ //执行
        res |= 1;
    }
    else if(trans[4] == 2 || trans[4] == 3){ //复位 急停
        res &= 0;
        res |= (1 << 11);
        result = {res, res2, res3};
        vector = intToVector(result);
        LOGDEBUG<<"vector size:"<<vector.size();
        emit signal_sendTrans(vector);
        return;
    }

    if(trans[3] == 0){ //直流一元化
        res |= (0 << 2);
        int inputA = static_cast<int>(trans[1]*65535.0/500.0);
        LOGDEBUG<<"inputA"<<inputA;
        res2 |= inputA;
        int corrV = static_cast<int>((trans[0]+30)*65535.0/60.0);
        res2 |= (corrV << 16);
    }
    else if(trans[3] == 1){//脉冲一元化
        res |= (1 << 2);
        int inputA = static_cast<int>(trans[1]*65535.0/500.0);
        res2 |= inputA;
        int corrV = static_cast<int>((trans[0]+30)*65535.0/60.0);
        res2 |= (corrV << 16);
    }
    else if(trans[3] == 2){//JOB
        //res |= (1 << 3);
        LOGDEBUG<<"警告,JOB暂未开放！";
        return;
    }
    else if(trans[3] == 3){//近控
        //res |= (3 << 2);
        LOGDEBUG<<"警告,使用手动调参！";
        return;
    }
    else if(trans[3] == 4){//分别
        res |= (1 << 4);
        int inputA = static_cast<int>(trans[1]*65535.0/500.0);
        res2 |= inputA;
        int inputV = static_cast<int>(trans[0]*65535.0/50.0);
        res2 |= (inputV << 16);
    }
    else{
        LOGDEBUG<<"警告,工作模式错误！";
        return;
    }

    int func = trans[2];
    int high = (func & 8) << 1;
    int low = func & 7;
    func = high | low;
    res |= func << 8;

    result = {res, res2, res3};
    vector = intToVector(result);
    emit signal_sendExec(vector);
}


QVector<quint16> TransModule::intToVector(QVector<int> input)
{
    Q_ASSERT(input.size() == 3);
    QVector<quint16> output;
    output.reserve(19); // 预分配空间以提高效率

    for (int value : input) {
        // 提取高16位和低16位
        quint16 low = static_cast<quint16>(value & 0xFFFF);  // 低16位
        quint16 high = static_cast<quint16>((value >> 16) & 0xFFFF);//高16位

        output.append(low);
        output.append(high);
    }
    for(int i=0; i<13; i++){
        output.append(static_cast<quint16>(0x0000));
    }

    return output;
}

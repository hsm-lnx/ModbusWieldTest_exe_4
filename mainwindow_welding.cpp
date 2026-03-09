#include "mainwindow.h"
#include "ui_mainwindow.h"



/***
 * 一、多层多道、焊接形式、管径、摆动方式、焊缝形式等工艺参数控制选择
**/
void MainWindow::onCheckBoxStateChanged(int state)
{
    // 仅处理选中状态的变化
    if (state == Qt::Checked)
    {
        // 获取发送信号的Checkbox对象
        QCheckBox *senderCheckBox = qobject_cast<QCheckBox*>(sender());
        if (!senderCheckBox) return;

        // 取消其他两个Checkbox的选中状态
        if (senderCheckBox == ui->cb_bottom)
        {
            ui->cb_premid->setChecked(false);
            ui->cb_mid->setChecked(false);
            ui->cb_cover->setChecked(false);
            ui->cb_sbottom->setChecked(false);
        }
        else if (senderCheckBox == ui->cb_sbottom)
        {
            ui->cb_premid->setChecked(false);
            ui->cb_mid->setChecked(false);
            ui->cb_cover->setChecked(false);
            ui->cb_bottom->setChecked(false);
        }
        else if (senderCheckBox == ui->cb_premid)
        {
            ui->cb_mid->setChecked(false);
            ui->cb_cover->setChecked(false);
            ui->cb_bottom->setChecked(false);
            ui->cb_sbottom->setChecked(false);
        }
        else if (senderCheckBox == ui->cb_mid)
        {
            ui->cb_premid->setChecked(false);
            ui->cb_cover->setChecked(false);
            ui->cb_bottom->setChecked(false);
            ui->cb_sbottom->setChecked(false);
        }
        else if (senderCheckBox == ui->cb_cover)
        {
            ui->cb_premid->setChecked(false);
            ui->cb_bottom->setChecked(false);
            ui->cb_mid->setChecked(false);
            ui->cb_sbottom->setChecked(false);
        }
    }
}

void MainWindow::onCheckBoxStateChanged2(int state)
{
    // 仅处理选中状态的变化
    if (state == Qt::Checked)
    {
        // 获取发送信号的Checkbox对象
        QCheckBox *senderCheckBox = qobject_cast<QCheckBox*>(sender());
        if (!senderCheckBox) return;

        // 取消其他两个Checkbox的选中状态
        if (senderCheckBox == ui->cb_bottom_2)
        {
            ui->cb_premid_2->setChecked(false);
            ui->cb_mid_2->setChecked(false);
            ui->cb_cover_2->setChecked(false);
            ui->cb_sbottom_2->setChecked(false);
        }
        else if (senderCheckBox == ui->cb_sbottom_2)
        {
            ui->cb_premid_2->setChecked(false);
            ui->cb_mid_2->setChecked(false);
            ui->cb_cover_2->setChecked(false);
            ui->cb_bottom_2->setChecked(false);
        }
        else if (senderCheckBox == ui->cb_premid_2)
        {
            ui->cb_mid_2->setChecked(false);
            ui->cb_cover_2->setChecked(false);
            ui->cb_bottom_2->setChecked(false);
            ui->cb_sbottom_2->setChecked(false);
        }
        else if (senderCheckBox == ui->cb_mid_2)
        {
            ui->cb_premid_2->setChecked(false);
            ui->cb_cover_2->setChecked(false);
            ui->cb_bottom_2->setChecked(false);
            ui->cb_sbottom_2->setChecked(false);
        }
        else if (senderCheckBox == ui->cb_cover_2)
        {
            ui->cb_premid_2->setChecked(false);
            ui->cb_bottom_2->setChecked(false);
            ui->cb_mid_2->setChecked(false);
            ui->cb_sbottom_2->setChecked(false);
        }
    }
}

void MainWindow::onCheckBoxStateChanged3(int state)
{
    // 仅处理选中状态的变化
    if (state == Qt::Checked)
    {
        // 获取发送信号的Checkbox对象
        QCheckBox *senderCheckBox = qobject_cast<QCheckBox*>(sender());
        if (!senderCheckBox) return;

        // 取消其他两个Checkbox的选中状态
        if (senderCheckBox == ui->cb_typeV)
        {
            ui->cb_typeLl->setChecked(false);
            ui->cb_typeLr->setChecked(false);
        }
        else if (senderCheckBox == ui->cb_typeLl)
        {
            ui->cb_typeV->setChecked(false);
            ui->cb_typeLr->setChecked(false);
        }
        else if (senderCheckBox == ui->cb_typeLr)
        {
            ui->cb_typeV->setChecked(false);
            ui->cb_typeLl->setChecked(false);
        }
    }
}

void MainWindow::onCheckBoxStateChanged4(int state)
{
    // 仅处理选中状态的变化
    if (state == Qt::Checked)
    {
        // 获取发送信号的Checkbox对象
        QCheckBox *senderCheckBox = qobject_cast<QCheckBox*>(sender());
        if (!senderCheckBox) return;

        // 取消其他两个Checkbox的选中状态
        if (senderCheckBox == ui->cb_V)
        {
            ui->cb_Ll->setChecked(false);
            ui->cb_Lr->setChecked(false);
        }
        else if (senderCheckBox == ui->cb_Ll)
        {
            ui->cb_V->setChecked(false);
            ui->cb_Lr->setChecked(false);
        }
        else if (senderCheckBox == ui->cb_Lr)
        {
            ui->cb_V->setChecked(false);
            ui->cb_Ll->setChecked(false);
        }
    }
}

void MainWindow::onCheckBoxStateChanged5(int state)
{
    // 仅处理选中状态的变化
    if (state == Qt::Checked)
    {
        // 获取发送信号的Checkbox对象
        QCheckBox *senderCheckBox = qobject_cast<QCheckBox*>(sender());
        if (!senderCheckBox) return;

        // 取消其他两个Checkbox的选中状态
        if (senderCheckBox == ui->cb_sine)
        {
            ui->cb_zigzag->setChecked(false);
        }
        else if (senderCheckBox == ui->cb_zigzag)
        {
            ui->cb_sine->setChecked(false);
        }
    }
}

void MainWindow::onCheckBoxStateChanged6(int state)
{
    // 仅处理选中状态的变化
    if (state == Qt::Checked)
    {
        // 获取发送信号的Checkbox对象
        QCheckBox *senderCheckBox = qobject_cast<QCheckBox*>(sender());
        if (!senderCheckBox) return;

        // 取消其他两个Checkbox的选中状态
        if (senderCheckBox == ui->cb_midstrait)
        {
            ui->cb_lftstrait->setChecked(false);
            ui->cb_rgtstrait->setChecked(false);
            ui->cb_midline->setChecked(true);
            ui->cb_round->setChecked(false);

        }
        else if (senderCheckBox == ui->cb_lftstrait)
        {
            ui->cb_rgtstrait->setChecked(false);
            ui->cb_midstrait->setChecked(false);
            ui->cb_rgtline->setChecked(true);
            ui->cb_round->setChecked(false);
            ui->cb_V->setChecked(true);
        }
        else if (senderCheckBox == ui->cb_rgtstrait)
        {
            ui->cb_lftstrait->setChecked(false);
            ui->cb_midstrait->setChecked(false);
            ui->cb_lftline->setChecked(true);
            ui->cb_V->setChecked(true);
            ui->cb_round->setChecked(false);
        }
        else if (senderCheckBox == ui->cb_round)
        {
            ui->cb_rgtstrait->setChecked(false);
            ui->cb_lftstrait->setChecked(false);
            ui->cb_midstrait->setChecked(false);
            ui->cb_midline->setChecked(true);
            QMessageBox::information(this,"环缝","务必选择搭接形式！");
        }
    }
}

void MainWindow::onCheckBoxStateChanged7(int state)
{
    // 仅处理选中状态的变化
    if (state == Qt::Checked)
    {
        // 获取发送信号的Checkbox对象
        QCheckBox *senderCheckBox = qobject_cast<QCheckBox*>(sender());
        if (!senderCheckBox) return;

        // 取消其他两个Checkbox的选中状态
        if (senderCheckBox == ui->cb_midline)
        {
            ui->cb_lftline->setChecked(false);
            ui->cb_rgtline->setChecked(false);
        }
        else if (senderCheckBox == ui->cb_lftline)
        {
            ui->cb_midline->setChecked(false);
            ui->cb_rgtline->setChecked(false);
        }
        else if (senderCheckBox == ui->cb_rgtline)
        {
            ui->cb_midline->setChecked(false);
            ui->cb_lftline->setChecked(false);
        }
    }
}

void MainWindow::onCheckBoxStateChanged8(int state)
{    // 仅处理选中状态的变化
    if (state == Qt::Checked)
    {
        // 获取发送信号的Checkbox对象
        QCheckBox *senderCheckBox = qobject_cast<QCheckBox*>(sender());
        if (!senderCheckBox) return;

        // 取消其他两个Checkbox的选中状态
        if (senderCheckBox == ui->cb_midline_2)
        {
            ui->cb_lftline_2->setChecked(false);
            ui->cb_rgtline_2->setChecked(false);
        }
        else if (senderCheckBox == ui->cb_lftline_2)
        {
            ui->cb_midline_2->setChecked(false);
            ui->cb_rgtline_2->setChecked(false);
        }
        else if (senderCheckBox == ui->cb_rgtline_2)
        {
            ui->cb_midline_2->setChecked(false);
            ui->cb_lftline_2->setChecked(false);
        }
    }
}

void MainWindow::onCheckBoxStateChanged10(int state)
{
    if (state == Qt::Checked)
    {
        // 获取发送信号的Checkbox对象
        QCheckBox *senderCheckBox = qobject_cast<QCheckBox*>(sender());
        if (!senderCheckBox) return;

        if(senderCheckBox == ui->cb_DN200){
            ui->cb_DN300->setChecked(false);
            ui->cb_DN400->setChecked(false);
        }else if(senderCheckBox == ui->cb_DN300){
            ui->cb_DN200->setChecked(false);
            ui->cb_DN400->setChecked(false);
        }else if(senderCheckBox == ui->cb_DN400){
            ui->cb_DN200->setChecked(false);
            ui->cb_DN300->setChecked(false);
        }
    }
}




/***
 * 二、一元化焊接起弧函数（危险！调用成功即起弧！！！）
**/
void MainWindow::ACUnify_exe(int inputA, int corrV)
{
    trans.clear();

    int mode = 0;

    if((corrV<-30) || (corrV >30)){
        QMessageBox::critical(this, "参数错误", "电压修正在-30～30之间！");
        return;
    }
    trans.append(corrV);

    trans.append(inputA);

    int func = 0;
    if(ui->cb_Seekpos->isChecked())
        func |= 1<<3;
    if(ui->cb_Revdraw->isChecked())
        func |= 1<<2;
    if(ui->cb_Jogfeed->isChecked())
        func |= 1<<1;
    if(ui->cb_Gascheck->isChecked())
        func |= 1;
    trans.append(func);
    trans.append(mode);
    trans.append(1);
    emit signal_trans(trans);

    trans.clear();
}




/***
 * 三、焊机启停按钮
**/
void MainWindow::on_pb_stop_2_clicked()
{
    trans.clear();
    trans = {0,0,0,0,3};
    emit signal_trans(trans);
    if(Timer2){Timer2->stop();}
}
void MainWindow::on_pb_execute_2_clicked()
{
    trans.clear();
    int mode = 0;
    if(ui->rb_ACunify->isChecked())
    {
        mode = 0;
        int corrV = ui->le_corrV->text().toInt();
        if((corrV<-30) || (corrV >30)){
            QMessageBox::critical(this, "参数错误", "电压修正在-30～30之间！");
            return;
        }
        trans.append(corrV);
    }
    else if(ui->rb_Ipsunify->isChecked())
    {
        mode = 1;
        int corrV = ui->le_corrV->text().toInt();
        if((corrV<-30) || (corrV >30)){
            QMessageBox::critical(this, "参数错误", "电压修正在-30～30之间！");
            return;
        }
        trans.append(corrV);
    }
    else if(ui->rb_JOB->isChecked()){
        //mode = 2;
        QMessageBox::critical(this, "JOB模式", "暂未开放");
        return;
    }
    else if(ui->rb_Nearctrl->isChecked())
    {
        //mode = 3;
        QMessageBox::critical(this, "近控模式", "请直接使用送丝旋钮");
        return;
    }

    else if(ui->rb_Sepctrl->isChecked())
    {
        mode = 4;
        if(ui->le_inputV->text().isEmpty()){
            QMessageBox::critical(this, "参数错误", "必须输入电压！");
            return;
        }
        else{
            int inputV = ui->le_inputV->text().toInt();
            trans.append(inputV);
        }
        int inputV = ui->le_inputV->text().toInt();
        trans.append(inputV);
    }
    else{
        QMessageBox::warning(this, "警告", "选择工作模式！");
        return;
    }

    if(ui->le_inputA->text().isEmpty()){
        QMessageBox::critical(this, "参数错误", "必须输入电流！");
        return;
    }
    else{
        int inputA = ui->le_inputA->text().toInt();
        trans.append(inputA);
    }

    int func = 0;
    if(ui->cb_Seekpos->isChecked())
        func |= 1<<3;
    if(ui->cb_Revdraw->isChecked())
        func |= 1<<2;
    if(ui->cb_Jogfeed->isChecked())
        func |= 1<<1;
    if(ui->cb_Gascheck->isChecked())
        func |= 1;
    trans.append(func);
    trans.append(mode);
    trans.append(1);
    emit signal_trans(trans);

    robot->setVolumn(ui->sld_robotV->value());

    LOGDEBUG<<"execute size:"<<trans.size();
}
void MainWindow::on_cb_Gascheck_stateChanged(int arg1)
{
    trans.clear();

    if(ui->cb_Gascheck->isChecked()){
        int corrV = ui->le_corrV->text().toInt();
        if((corrV<-30) || (corrV >30)){
            QMessageBox::critical(this, "参数错误", "电压修正在-30～30之间！");
            return;
        }
        trans.append(corrV);

        int inputA = 0;
        trans.append(inputA);

        int func = 0;
        func |= 1;
        trans.append(func);
        int mode = 0;
        trans.append(mode);
        trans.append(0);   //实验一下，观察是0还是1开始送气

        emit signal_trans(trans);
    }else{
        trans = {0,0,0,0,3};
        emit signal_trans(trans);
        if(Timer2){Timer2->stop();}
    }

}

void MainWindow::on_cb_Revdraw_stateChanged(int arg1)
{
    trans.clear();

    if(ui->cb_Revdraw->isChecked()){
        int corrV = ui->le_corrV->text().toInt();
        if((corrV<-30) || (corrV >30)){
            QMessageBox::critical(this, "参数错误", "电压修正在-30～30之间！");
            return;
        }
        trans.append(corrV);

        int inputA = 0;
        trans.append(inputA);

        int func = 0;
        func |= 1<<2;
        trans.append(func);
        int mode = 0;
        trans.append(mode);
        trans.append(0);   //实验一下，观察是0还是1开始送气

        emit signal_trans(trans);
    }else{
        trans = {0,0,0,0,3};
        emit signal_trans(trans);
        if(Timer2){Timer2->stop();}
    }
}

void MainWindow::on_cb_Jogfeed_stateChanged(int arg1)
{
    trans.clear();

    if(ui->cb_Jogfeed->isChecked()){
        int corrV = ui->le_corrV->text().toInt();
        if((corrV<-30) || (corrV >30)){
            QMessageBox::critical(this, "参数错误", "电压修正在-30～30之间！");
            return;
        }
        trans.append(corrV);

        int inputA = 0;
        trans.append(inputA);

        int func = 0;
        func |= 1<<1;
        trans.append(func);
        int mode = 0;
        trans.append(mode);
        trans.append(0);   //实验一下，观察是0还是1开始送气

        emit signal_trans(trans);

    }else{
        trans = {0,0,0,0,3};
        emit signal_trans(trans);
        if(Timer2){Timer2->stop();}
    }
}

void MainWindow::on_pb_reset_clicked()
{
    trans.clear();
    trans = {0,0,0,0,2};
    emit signal_trans(trans);
    if(Timer2){Timer2->stop();}
    LOGDEBUG<<"reset size:"<<trans.size();
}

void MainWindow::on_pb_stop_clicked()
{
    trans.clear();
    trans = {0,0,0,0,3};
    emit signal_trans(trans);
    if(Timer2){Timer2->stop();}
    stopServo();
    LOGDEBUG<<"stop size:"<<trans.size();
}

void MainWindow::on_pb_execute_clicked()
{
    trans.clear();
    int mode = 0;
    if(ui->rb_ACunify->isChecked())
    {
        mode = 0;
        int corrV = ui->le_corrV->text().toInt();
        if((corrV<-30) || (corrV >30)){
            QMessageBox::critical(this, "参数错误", "电压修正在-30～30之间！");
            return;
        }
        trans.append(corrV);
    }
    else if(ui->rb_Ipsunify->isChecked())
    {
        mode = 1;
        int corrV = ui->le_corrV->text().toInt();
        if((corrV<-30) || (corrV >30)){
            QMessageBox::critical(this, "参数错误", "电压修正在-30～30之间！");
            return;
        }
        trans.append(corrV);
    }
    else if(ui->rb_JOB->isChecked()){
        //mode = 2;
        QMessageBox::critical(this, "JOB模式", "暂未开放");
        return;
    }
    else if(ui->rb_Nearctrl->isChecked())
    {
        //mode = 3;
        QMessageBox::critical(this, "近控模式", "请直接使用送丝旋钮");
        return;
    }

    else if(ui->rb_Sepctrl->isChecked())
    {
        mode = 4;
        if(ui->le_inputV->text().isEmpty()){
            QMessageBox::critical(this, "参数错误", "必须输入电压！");
            return;
        }
        else{
            int inputV = ui->le_inputV->text().toInt();
            trans.append(inputV);
        }
        int inputV = ui->le_inputV->text().toInt();
        trans.append(inputV);
    }
    else{
        QMessageBox::warning(this, "警告", "选择工作模式！");
        return;
    }

    if(ui->le_inputA->text().isEmpty()){
        QMessageBox::critical(this, "参数错误", "必须输入电流！");
        return;
    }
    else{
        int inputA = ui->le_inputA->text().toInt();
        trans.append(inputA);
    }

    int func = 0;
    if(ui->cb_Seekpos->isChecked())
        func |= 1<<3;
    if(ui->cb_Revdraw->isChecked())
        func |= 1<<2;
    if(ui->cb_Jogfeed->isChecked())
        func |= 1<<1;
    if(ui->cb_Gascheck->isChecked())
        func |= 1;
    trans.append(func);
    trans.append(mode);
    trans.append(1);
    emit signal_trans(trans);

    float servov = ui->le_servov->text().toFloat();
    servov = std::round(servov * 10.0f) / 10.0f;
    int servoang = ui->le_servoang->text().toInt();
    //X_angle += servoang;
    //ui->le_Angle->setText(QString::number(X_angle));
    //ui->le_Angle_2->setText(QString::number(X_angle));
    startServo(servov, servoang);
    //rm_set_install_pose(robot->handle, X_angle, 0, 0);

    robot->setVolumn(ui->sld_robotV->value());

    LOGDEBUG<<"execute size:"<<trans.size();
}





/***
 * 四、焊机实时返回参数读取记录（待完善）
**/
void MainWindow::saveWeldingParamsToJson() {
    if (!currentParams.isComplete) {
        LOGDEBUG << "参数不完整，无法保存";
        return;
    }

    // 准备JSON文件路径
    QString jsonFilePath = QCoreApplication::applicationDirPath() + "/welding_data.json";

    // 创建新的参数对象
    QJsonObject paramsObj;
    paramsObj["timestamp"] = QDateTime::currentDateTime().toString("yyyy-MM-dd hh:mm:ss.zzz");
    paramsObj["voltage"] = currentParams.voltage;
    paramsObj["current"] = currentParams.current;
    paramsObj["feederCurrent"] = currentParams.feederCurrent;
    paramsObj["feederSpeed"] = currentParams.feederSpeed;

    // 创建JSON文档
    QJsonDocument doc(paramsObj);

    // 以追加方式打开文件
    QFile file(jsonFilePath);
    if (file.open(QIODevice::WriteOnly | QIODevice::Append | QIODevice::Text)) {
        // 写入JSON对象，每行一个
        file.write(doc.toJson(QJsonDocument::Compact));
        file.write("\n");
        file.close();
        LOGDEBUG << "焊接参数已保存到JSON文件: " << jsonFilePath;
        ui->te_show->appendPlainText(QTime::currentTime().toString("hh:mm:ss ") + "焊接参数已保存到JSON文件");
    } else {
        LOGDEBUG << "无法打开JSON文件进行写入: " << jsonFilePath;
    }

    // 重置参数
    currentParams.reset();
}
// 读取焊接电压数据
void MainWindow::readVoltageData() {
    currentReadType = READ_VOLTAGE;
    bool success = mymodbus->readModbusData(4, 32, 16); // A33-A48对应地址32-47
    if (!success) {
        LOGDEBUG << "读取电压数据失败";
        currentReadType = READ_NONE;
    }
}

// 读取焊接电流数据
void MainWindow::readCurrentData() {
    currentReadType = READ_CURRENT;
    bool success = mymodbus->readModbusData(4, 48, 16); // A49-A64对应地址48-63
    if (!success) {
        LOGDEBUG << "读取电流数据失败";
        currentReadType = READ_NONE;
    }
}

// 读取送丝机电流数据
void MainWindow::readFeederCurrentData() {
    currentReadType = READ_FEEDER_CURRENT;
    bool success = mymodbus->readModbusData(4, 64, 8); // A65-A72对应地址64-71
    if (!success) {
        LOGDEBUG << "读取送丝机电流数据失败";
        currentReadType = READ_NONE;
    }
}

// 读取送丝机速度数据
void MainWindow::readFeederSpeedData() {
    currentReadType = READ_FEEDER_SPEED;
    bool success = mymodbus->readModbusData(4, 80, 16); // E81-E96对应地址80-95
    if (!success) {
        LOGDEBUG << "读取送丝机速度数据失败";
        currentReadType = READ_NONE;
    }
}
//不起弧设电流读取电压(从面板上)
void MainWindow::on_pb_test_clicked()
{
    trans.clear();
    int mode = 0;
    if(ui->rb_ACunify->isChecked())
    {
        mode = 0;
        int corrV = ui->le_corrV->text().toInt();
        if((corrV<-30) || (corrV >30)){
            QMessageBox::critical(this, "参数错误", "电压修正在-30～30之间！");
            return;
        }
        trans.append(corrV);
    }
    else if(ui->rb_Ipsunify->isChecked())
    {
        mode = 1;
        int corrV = ui->le_corrV->text().toInt();
        if((corrV<-30) || (corrV >30)){
            QMessageBox::critical(this, "参数错误", "电压修正在-30～30之间！");
            return;
        }
        trans.append(corrV);
    }
    else if(ui->rb_JOB->isChecked()){
        //mode = 2;
        QMessageBox::critical(this, "JOB模式", "暂未开放");
        return;
    }
    else if(ui->rb_Nearctrl->isChecked())
    {
        //mode = 3;
        QMessageBox::critical(this, "近控模式", "请直接使用送丝旋钮");
        return;
    }

    else if(ui->rb_Sepctrl->isChecked())
    {
        mode = 4;
        if(ui->le_inputV->text().isEmpty()){
            QMessageBox::critical(this, "参数错误", "必须输入电压！");
            return;
        }
        else{
            int inputV = ui->le_inputV->text().toInt();
            trans.append(inputV);
        }
        int inputV = ui->le_inputV->text().toInt();
        trans.append(inputV);
    }
    else{
        QMessageBox::warning(this, "警告", "选择工作模式！");
        return;
    }

    if(ui->le_inputA->text().isEmpty()){
        QMessageBox::critical(this, "参数错误", "必须输入电流！");
        return;
    }
    else{
        int inputA = ui->le_inputA->text().toInt();
        trans.append(inputA);
    }

    int func = 0;
    if(ui->cb_Seekpos->isChecked())
        func |= 1<<3;
    if(ui->cb_Revdraw->isChecked())
        func |= 1<<2;
    if(ui->cb_Jogfeed->isChecked())
        func |= 1<<1;
    if(ui->cb_Gascheck->isChecked())
        func |= 1;
    trans.append(func);
    trans.append(mode);
    trans.append(0);
    emit signal_trans(trans);

    LOGDEBUG<<"test size:"<<trans.size();

    // 发送完测试信息后，开始读取焊接参数
    // 先重置参数
    currentParams.reset();
    // 开始读取电压数据（读取流程会在slot_readRegisters中继续）
    readVoltageData();
}


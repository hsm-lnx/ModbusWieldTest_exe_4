#include "mainwindow.h"
#include "ui_mainwindow.h"




/**
 * 一、首页参数设置模块
**/
void MainWindow::on_pb_Call_clicked()
{
    bool ok;
    int id = ui->le_id->text().toInt(&ok);
    if(!ok){
        QMessageBox::warning(this, "警告", "ID字段不合法");
        return;
    }
    QSqlQuery query(QString("select * from Data where id == %1").arg(id));
    if(query.exec())
    {
        while(query.next())
        {
            ui->le_inputA->setText(query.value(1).toString());
            ui->le_SSV->setText(query.value(2).toString());
            ui->le_inputV->setText(query.value(3).toString());
            ui->le_corrV->setText(query.value(4).toString());
            float servov = query.value(7).toFloat();
            servov = std::round(servov * 10.0f) / 10.0f;
            ui->le_servov->setText(QString::number(servov));
            ui->le_servoang->setText(query.value(8).toString());

            QString func = QString::number(query.value(5).toInt(),2)
                               .rightJustified(4,'0');
            ui->cb_Seekpos->setChecked(func[0] == '1');
            ui->cb_Revdraw->setChecked(func[1] == '1');
            ui->cb_Jogfeed->setChecked(func[2] == '1');
            ui->cb_Gascheck->setChecked(func[3] == '1');

            int mode = query.value(6).toInt();
            ui->rb_ACunify->setAutoExclusive(false);
            ui->rb_Ipsunify->setAutoExclusive(false);
            ui->rb_JOB->setAutoExclusive(false);
            ui->rb_Nearctrl->setAutoExclusive(false);
            ui->rb_Sepctrl->setAutoExclusive(false);
            if(mode == 0)
                ui->rb_ACunify->setChecked(true);
            else if(mode ==1)
                ui->rb_Ipsunify->setChecked(true);
            else if(mode == 2)
                ui->rb_JOB->setChecked(true);
            else if(mode ==3)
                ui->rb_Nearctrl->setChecked(true);
            else if(mode ==4)
                ui->rb_Sepctrl->setChecked(true);
            else
            {
                ui->rb_ACunify->setChecked(false);
                ui->rb_Ipsunify->setChecked(false);
                ui->rb_JOB->setChecked(false);
                ui->rb_Nearctrl->setChecked(false);
                ui->rb_Sepctrl->setChecked(false);
            }
            ui->rb_ACunify->setAutoExclusive(true);
            ui->rb_Ipsunify->setAutoExclusive(true);
            ui->rb_JOB->setAutoExclusive(true);
            ui->rb_Nearctrl->setAutoExclusive(true);
            ui->rb_Sepctrl->setAutoExclusive(true);

            int robotv = query.value(9).toInt();
            ui->sld_robotV->setValue(robotv);

            int wieldType = query.value(10).toInt();
            ui->cb_V->setChecked(wieldType == 0);
            ui->cb_Ll->setChecked(wieldType == 1);
            ui->cb_Lr->setChecked(wieldType == 2);

            int wieldLevel = query.value(11).toInt();
            ui->cb_bottom->setChecked(wieldLevel == 0);
            ui->cb_sbottom->setChecked(wieldLevel == 1);
            ui->cb_premid->setChecked(wieldLevel == 2);
            ui->cb_mid->setChecked(wieldLevel == 3);
            ui->cb_cover->setChecked(wieldLevel == 4);

            int wieldLine = query.value(12).toInt();
            ui->cb_midline->setChecked(wieldLine == 0);
            ui->cb_lftline->setChecked(wieldLine == 1);
            ui->cb_rgtline->setChecked(wieldLine == 2);

            QString result = query.value(13).toString();
            ui->le_result->setText(result);
        }
    }
    else{
        LOGDEBUG<< "Call query error:" << query.lastError().text();
    }
}

void MainWindow::on_pb_update_2_clicked()
{
    bool ok;
    /*获取用户输入数据*/
    int id = ui->le_id->text().toInt(&ok);
    if(!ok){
        QMessageBox::warning(this, "警告", "ID 字段不合法");
        return;
    }
    QSqlQuery query;
    QString del = QString("delete from Data where id=%1").arg(id);
    if(!query.exec(del)){
        QMessageBox::critical(this, "修改失败", query.lastError().text());
        return;
    }
    /*插入数据库*/
    /*获取用户输入数据*/
    int A = ui->le_inputA->text().toInt();
    int ssV = ui->le_SSV->text().toInt();
    int V = ui->le_inputV->text().toInt();
    int corrv = ui->le_corrV->text().toInt();
    if((corrv<-30) || (corrv >30)){
        QMessageBox::critical(this, "参数错误", "电压修正在-30～30之间！");
        return;
    }
    int Func = 0;
    if(ui->cb_Seekpos->isChecked())
        Func |= (1<<3);
    if(ui->cb_Revdraw->isChecked())
        Func |= (1<<2);
    if(ui->cb_Jogfeed->isChecked())
        Func |= (1<<1);
    if(ui->cb_Gascheck->isChecked())
        Func |= 1;
    LOGDEBUG<<"func number:"<<Func;

    int Mode = 0;
    if(ui->rb_ACunify->isChecked())
        Mode = 0;
    else if(ui->rb_Ipsunify->isChecked())
        Mode = 1;
    else if(ui->rb_JOB->isChecked()){
        Mode = 2;
        if((V<10) || (V >50)){
            QMessageBox::critical(this, "参数错误", "电压在10～50V之间！");
            return;
        }}
    else if(ui->rb_Nearctrl->isChecked())
        Mode = 3;
    else if(ui->rb_Sepctrl->isChecked()){
        Mode = 4;
        if((V<10) || (V >50)){
            QMessageBox::critical(this, "参数错误", "电压在10～50V之间！");
            return;
        }}
    else{
        QMessageBox::warning(this, "警告", "选择工作模式！");
        return;
    }
    float servoV = ui->le_servov->text().toFloat();
    servoV = std::round(servoV * 10.0f) / 10.0f;
    int servoAng = ui->le_servoang->text().toInt();
    int robotv = ui->sld_robotV->value();
    int wieldType = 3;
    if(ui->cb_V->isChecked()) wieldType = 0;
    if(ui->cb_Ll->isChecked()) wieldType = 1;
    if(ui->cb_Lr->isChecked()) wieldType = 2;

    int wieldLevel = 5;
    if(ui->cb_bottom->isChecked()) wieldLevel = 0;
    if(ui->cb_sbottom->isChecked()) wieldLevel = 1;
    if(ui->cb_premid->isChecked()) wieldLevel = 2;
    if(ui->cb_mid->isChecked()) wieldLevel = 3;
    if(ui->cb_cover->isChecked()) wieldLevel = 4;

    int wieldLine = 3;
    if(ui->cb_midline->isChecked()) wieldLine = 0;
    if(ui->cb_lftline->isChecked()) wieldLine = 1;
    if(ui->cb_rgtline->isChecked()) wieldLine = 2;

    QString result = ui->le_result->text();

    /*插入数据库*/
    query.prepare("INSERT INTO Data "
                  "VALUES (:id,:inputA,:SSV,:inputV,:corrV,:func,"
                  ":mode,:servo_v,:servo_ang,:robotv,:wieldType,:wieldLevel,:wieldresult,:wieldline)");
    query.bindValue(0, id);
    query.bindValue(1, A);
    query.bindValue(2, ssV);
    query.bindValue(3, V);
    query.bindValue(4, corrv);
    query.bindValue(5, Func);
    query.bindValue(6, Mode);
    query.bindValue(7, servoV);
    query.bindValue(8, servoAng);
    query.bindValue(9, robotv);
    query.bindValue(10, wieldType);
    query.bindValue(11, wieldLevel);
    query.bindValue(12, result);
    query.bindValue(13, wieldLine);
    if(!query.exec()){
        LOGDEBUG<<query.lastError().text();
        //throw query.lastError().text();
        QMessageBox::critical(this, "修改失败", query.lastError().text());
        return ;
    }
    ui->le_result->clear();
    /*刷新*/
    check_items();
}

void MainWindow::on_pb_save_clicked()
{
    /*获取用户输入数据*/
    int id = ui->le_id->text().toInt();
    int inputA = ui->le_inputA->text().toInt();
    int SSV = ui->le_SSV->text().toInt();
    int inputV = ui->le_inputV->text().toInt();
    if(ui->rb_ACunify->isChecked() || ui->rb_Ipsunify->isChecked()){
        inputV = 0;
    }else{
        if((inputV<10) || (inputV >50)){
            QMessageBox::critical(this, "参数错误", "电压在10～50V之间！");
            return;
        }}
    int corrV = ui->le_corrV->text().toInt();
    if((corrV<-30) || (corrV >30)){
        QMessageBox::critical(this, "参数错误", "电压修正在-30～30之间！");
        return;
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
    LOGDEBUG<<"func number:"<<func;

    int mode = 0;
    if(ui->rb_ACunify->isChecked())
        mode = 0;
    else if(ui->rb_Ipsunify->isChecked())
        mode = 1;
    else if(ui->rb_JOB->isChecked())
        mode = 2;
    else if(ui->rb_Nearctrl->isChecked())
        mode = 3;
    else if(ui->rb_Sepctrl->isChecked())
        mode = 4;
    else{
        QMessageBox::warning(this, "警告", "选择工作模式！");
        return;
    }

    float servov = ui->le_servov->text().toFloat();
    servov = std::round(servov * 10.0f) / 10.0f;
    int servoang = ui->le_servoang->text().toInt();
    int robotv = ui->sld_robotV->value();

    int wieldtype = 3;
    if(ui->cb_V->isChecked()) wieldtype = 0;
    if(ui->cb_Ll->isChecked()) wieldtype = 1;
    if(ui->cb_Lr->isChecked()) wieldtype = 2;

    int wieldLevel = 5;
    if(ui->cb_bottom->isChecked()) wieldLevel = 0;
    if(ui->cb_sbottom->isChecked()) wieldLevel = 1;
    if(ui->cb_premid->isChecked()) wieldLevel = 2;
    if(ui->cb_mid->isChecked()) wieldLevel = 3;
    if(ui->cb_cover->isChecked()) wieldLevel = 4;


    int wieldLine = 3;
    if(ui->cb_midline->isChecked()) wieldLine = 0;
    if(ui->cb_lftline->isChecked()) wieldLine = 1;
    if(ui->cb_rgtline->isChecked()) wieldLine = 2;

    QString result = ui->le_result->text();

    QSqlQuery query;
    query.prepare("INSERT INTO Data "
                  "VALUES (:id,:inputA,:SSV,:inputV,:corrV,:func,"
                  ":mode,:servo_v,:servo_ang,:robotv,:wieldtype,:wieldlevel,:wieldresult,:wieldline)");
    query.bindValue(0, id);
    query.bindValue(1, inputA);
    query.bindValue(2, SSV);
    query.bindValue(3, inputV);
    query.bindValue(4, corrV);
    query.bindValue(5, func);
    query.bindValue(6, mode);
    query.bindValue(7, servov);
    query.bindValue(8, servoang);
    query.bindValue(9, robotv);
    query.bindValue(10, wieldtype);
    query.bindValue(11, wieldLevel);
    query.bindValue(12, result);
    query.bindValue(13, wieldLine);
    if(!query.exec()){
        LOGDEBUG<<query.lastError().text();
        //throw query.lastError().text();
        QMessageBox::critical(this, "保存失败", query.lastError().text());
        return ;
    }
    ui->le_result->clear();
    /*刷新，根据checkBox选择显示*/
    check_items();
}

//参数设置页面 一元化模式禁止输入送丝和电压
void MainWindow::set_line()
{
    if(ui->rb_ACunify->isChecked() || ui->rb_Ipsunify->isChecked())
    {
        ui->le_inputV->clear();
        ui->le_SSV->clear();
        ui->le_inputV->setReadOnly(true);
        ui->le_SSV->setReadOnly(true);
    }
    else
    {
        ui->le_inputV->setReadOnly(false);
        ui->le_SSV->setReadOnly(false);
    }
}

void MainWindow::on_rb_ACunify_clicked()
{
    set_line();
}

void MainWindow::on_rb_Ipsunify_clicked()
{
    set_line();
}

void MainWindow::on_rb_JOB_clicked()
{
    set_line();
}

void MainWindow::on_rb_Nearctrl_clicked()
{
    set_line();
}

void MainWindow::on_rb_Sepctrl_clicked()
{
    set_line();
}




/**
 * 二、数据库设置模块
**/
void MainWindow::initSqlModule()
{
    db = QSqlDatabase::addDatabase("QSQLITE");
    if(!db.isValid()){
        QMessageBox::critical(this, "严重错误", "driver not loaded");
        throw "加载数据库驱动失败";
    }
    /*设置要使用的数据库*/
    db.setDatabaseName("./WieldData.db");
    /*连接数据库*/
    bool ok = db.open();
    if(!ok){
        QMessageBox::critical(this, "严重错误", db.lastError().text());
        throw "连接数据库失败";
    }

    /*执行sql语句*/
    items = QString("id,inputA,SSV,inputV,corrV,func,mode,servo_v,servo_ang,robot_v,wield_type,wield_level,wield_result,wield_line");
    model.setQuery(QString("SELECT %1 FROM Data order by id ASC;").arg(items));
    if(model.lastError().isValid()){
        LOGDEBUG<<model.lastError();
    }
    /*显示查询结果*/
    ui->tableView->setModel(&model);

    ui->cb_id->setChecked(true);
    ui->cb_inputA->setChecked(true);
    ui->cb_SSV->setChecked(true);
    ui->cb_inputV->setChecked(true);
    ui->cb_corrV->setChecked(true);
    ui->cb_func->setChecked(true);
    ui->cb_mode->setChecked(true);
    ui->cb_servov->setChecked(true);
    ui->cb_servoang->setChecked(true);
    ui->cb_robotV->setChecked(true);
    ui->cb_wieldtype->setChecked(true);
    ui->cb_wieldlevel->setChecked(true);
    ui->cb_wieldline->setChecked(true);
    ui->cb_result->setChecked(true);

    ui->le_ssV->installEventFilter(this);
    ui->le_v->installEventFilter(this);

    connect(ui->cb_bottom_2, &QCheckBox::stateChanged, this, &MainWindow::onCheckBoxStateChanged2);
    connect(ui->cb_sbottom_2, &QCheckBox::stateChanged, this, &MainWindow::onCheckBoxStateChanged2);
    connect(ui->cb_premid_2, &QCheckBox::stateChanged, this, &MainWindow::onCheckBoxStateChanged2);
    connect(ui->cb_mid_2, &QCheckBox::stateChanged, this, &MainWindow::onCheckBoxStateChanged2);
    connect(ui->cb_cover_2, &QCheckBox::stateChanged, this, &MainWindow::onCheckBoxStateChanged2);

    connect(ui->cb_lftline_2, &QCheckBox::stateChanged, this, &MainWindow::onCheckBoxStateChanged8);
    connect(ui->cb_rgtline_2, &QCheckBox::stateChanged, this, &MainWindow::onCheckBoxStateChanged8);
    connect(ui->cb_midline_2, &QCheckBox::stateChanged, this, &MainWindow::onCheckBoxStateChanged8);

    connect(ui->cb_typeV, &QCheckBox::stateChanged, this, &MainWindow::onCheckBoxStateChanged3);
    connect(ui->cb_typeLl, &QCheckBox::stateChanged, this, &MainWindow::onCheckBoxStateChanged3);
    connect(ui->cb_typeLr, &QCheckBox::stateChanged, this, &MainWindow::onCheckBoxStateChanged3);

    connect(ui->cb_sine, &QCheckBox::stateChanged, this, &MainWindow::onCheckBoxStateChanged5);
    connect(ui->cb_zigzag, &QCheckBox::stateChanged, this, &MainWindow::onCheckBoxStateChanged5);

    connect(ui->cb_lftstrait, &QCheckBox::stateChanged, this, &MainWindow::onCheckBoxStateChanged6);
    connect(ui->cb_rgtstrait, &QCheckBox::stateChanged, this, &MainWindow::onCheckBoxStateChanged6);
    connect(ui->cb_midstrait, &QCheckBox::stateChanged, this, &MainWindow::onCheckBoxStateChanged6);
    connect(ui->cb_round, &QCheckBox::stateChanged, this, &MainWindow::onCheckBoxStateChanged6);


}

//表格标题栏选择
void MainWindow::on_cb_id_stateChanged(int arg1)
{
    Q_UNUSED(arg1);
    check_items();
}

void MainWindow::on_cb_inputA_stateChanged(int arg1)
{
    Q_UNUSED(arg1);
    check_items();
}

void MainWindow::on_cb_SSV_stateChanged(int arg1)
{
    Q_UNUSED(arg1);
    check_items();
}

void MainWindow::on_cb_inputV_stateChanged(int arg1)
{
    Q_UNUSED(arg1);
    check_items();
}

void MainWindow::on_cb_corrV_stateChanged(int arg1)
{
    Q_UNUSED(arg1);
    check_items();
}

void MainWindow::on_cb_func_stateChanged(int arg1)
{
    Q_UNUSED(arg1);
    check_items();
}

void MainWindow::on_cb_mode_stateChanged(int arg1)
{
    Q_UNUSED(arg1);
    check_items();
}


void MainWindow::on_cb_servov_stateChanged(int arg1)
{
    Q_UNUSED(arg1);
    check_items();
}

void MainWindow::on_cb_servoang_stateChanged(int arg1)
{
    Q_UNUSED(arg1);
    check_items();
}

void MainWindow::on_cb_robotV_stateChanged(int arg1)
{
    Q_UNUSED(arg1);
    check_items();
}

void MainWindow::on_cb_wieldtype_stateChanged(int arg1)
{
    Q_UNUSED(arg1);
    check_items();
}

void MainWindow::on_cb_wieldlevel_stateChanged(int arg1)
{
    Q_UNUSED(arg1);
    check_items();
}


void MainWindow::on_cb_wieldline_stateChanged(int arg1)
{
    Q_UNUSED(arg1);
    check_items();
}

void MainWindow::on_cb_result_stateChanged(int arg1)
{
    Q_UNUSED(arg1);
    check_items();
}

void MainWindow::check_items()
{
    items.clear();

    if(ui->cb_id->isChecked())
        items += QString("id") + ",";
    if(ui->cb_inputA->isChecked())
        items += QString("inputA") + ",";
    if(ui->cb_SSV->isChecked())
        items += QString("SSV") + ",";
    if(ui->cb_inputV->isChecked())
        items += QString("inputV") + ",";
    if(ui->cb_corrV->isChecked())
        items += QString("corrV") + ",";
    if(ui->cb_func->isChecked())
        items += QString("func") + ",";
    if(ui->cb_mode->isChecked())
        items += QString("mode") + ",";
    if(ui->cb_servov->isChecked())
        items += QString("servo_v") + ",";
    if(ui->cb_servoang->isChecked())
        items += QString("servo_ang") + ",";
    if(ui->cb_robotV->isChecked())
        items += QString("robot_v") + ",";
    if(ui->cb_wieldtype->isChecked())
        items += QString("wield_type") + ",";
    if(ui->cb_wieldlevel->isChecked())
        items += QString("wield_level") + ",";
    if(ui->cb_wieldline->isChecked())
        items += QString("wield_line") + ",";
    if(ui->cb_result->isChecked())
        items += QString("wield_result") + ",";

    if(items.endsWith(',')){
        items[items.size()-1] = ' ';
    }
    LOGDEBUG<<items;

    model.setQuery(QString("select %1 from Data;").arg(items));
    if(model.lastError().isValid()){
        LOGDEBUG<<model.lastError();
    }
    /*显示查询结果*/
    ui->tableView->setModel(&model);

}

void MainWindow::on_pb_insert_clicked()
{
    /*获取用户输入数据*/
    int id = ui->le_ID->text().toInt();
    int inputA = ui->le_a->text().toInt();
    int SSV = ui->le_ssV->text().toInt();
    int inputV = ui->le_v->text().toInt();

    int corrV = ui->le_corrv->text().toInt();
    if((corrV<-30) || (corrV >30))
    {
        QMessageBox::critical(this, "参数错误", "电压修正在-30～30之间！");
        return;
    }
    int func = 0;
    if(ui->cb_xw->isChecked())
        func |= 1<<3;
    if(ui->cb_fc->isChecked())
        func |= 1<<2;
    if(ui->cb_dd->isChecked())
        func |= 1<<1;
    if(ui->cb_gas->isChecked())
        func |= 1;
    LOGDEBUG<<"func number:"<<func;

    int mode = 0;
    if(ui->rb_uniAC->isChecked())
        mode = 0;
    else if(ui->rb_uniIPS->isChecked())
        mode = 1;
    else if(ui->rb_job->isChecked()){
        mode = 2;
        if((inputV<10) || (inputV >50)){
            QMessageBox::critical(this, "参数错误", "电压在10～50V之间！");
            return;
        }}
    else if(ui->rb_nctrl->isChecked())
        mode = 3;
    else if(ui->rb_sctrl->isChecked()){
        mode = 4;
        if((inputV<10) || (inputV >50)){
            QMessageBox::critical(this, "参数错误", "电压在10～50V之间！");
            return;
        }}
    else{
        QMessageBox::warning(this, "警告", "选择工作模式！");
        return;
    }

    float servoV = ui->le_servoV->text().toFloat();
    servoV = std::round(servoV * 10.0f) / 10.0f;
    int servoAng = ui->le_servoAng->text().toInt();
    int robotv = ui->le_robotv->text().toInt();
    int wieldType = 3;
    if(ui->cb_typeV->isChecked()) wieldType = 0;
    if(ui->cb_typeLl->isChecked()) wieldType = 1;
    if(ui->cb_typeLr->isChecked()) wieldType = 2;

    int wieldLevel = 5;
    if(ui->cb_bottom_2->isChecked()) wieldLevel = 0;
    if(ui->cb_sbottom_2->isChecked()) wieldLevel = 1;
    if(ui->cb_premid_2->isChecked()) wieldLevel = 2;
    if(ui->cb_mid_2->isChecked()) wieldLevel = 3;
    if(ui->cb_cover_2->isChecked()) wieldLevel = 4;

    int wieldLine = 3;
    if(ui->cb_midline_2->isChecked()) wieldLine = 0;
    if(ui->cb_lftline_2->isChecked()) wieldLine = 1;
    if(ui->cb_rgtline_2->isChecked()) wieldLine = 2;

    QString result = ui->le_result_2->text();
    QSqlQuery query;
    query.prepare("INSERT INTO Data "
                  "VALUES (:id,:inputA,:SSV,:inputV,:corrV,:func,"
                  ":mode,:servo_v,:servo_ang,:robot_v,:wield_type,:wield_level,:wield_result,:wield_line)");
    query.bindValue(0, id);
    query.bindValue(1, inputA);
    query.bindValue(2, SSV);
    query.bindValue(3, inputV);
    query.bindValue(4, corrV);
    query.bindValue(5, func);
    query.bindValue(6, mode);
    query.bindValue(7, servoV);
    query.bindValue(8, servoAng);
    query.bindValue(9, robotv);
    query.bindValue(10, wieldType);
    query.bindValue(11, wieldLevel);
    query.bindValue(12, result);
    query.bindValue(13, wieldLine);
    if(!query.exec()){
        LOGDEBUG<<query.lastError().text();
        //throw query.lastError().text();
        QMessageBox::critical(this, "插入失败", query.lastError().text());
        return ;
    }
    ui->le_result_2->clear();
    /*刷新，根据checkBox选择显示*/
    check_items();

}

void MainWindow::on_tableView_pressed(const QModelIndex &index)
{
    if (!index.isValid()) {
        return; // 如果索引无效，直接返回
    }
    int row = index.row();
    QSqlRecord rec = model.record(row);
    ui->le_ID->setText(rec.value(0).toString());
    ui->le_a->setText(rec.value(1).toString());
    ui->le_ssV->setText(rec.value(2).toString());
    ui->le_v->setText(rec.value(3).toString());
    ui->le_corrv->setText(rec.value(4).toString());

    QString func = QString::number(rec.value(5).toInt(), 2)
                       .rightJustified(4, '0');
    ui->cb_xw->setChecked(func[0] == '1');
    ui->cb_fc->setChecked(func[1] == '1');
    ui->cb_dd->setChecked(func[2] == '1');
    ui->cb_gas->setChecked(func[3] == '1');

    int mode = rec.value(6).toInt();
    if(mode == 0)
        ui->rb_uniAC->setChecked(true);
    else if(mode ==1)
        ui->rb_uniIPS->setChecked(true);
    else if(mode == 2)
        ui->rb_job->setChecked(true);
    else if(mode ==3)
        ui->rb_nctrl->setChecked(true);
    else if(mode ==4)
        ui->rb_sctrl->setChecked(true);
    else
    {
        ui->rb_uniAC->setChecked(false);
        ui->rb_uniIPS->setChecked(false);
        ui->rb_job->setChecked(false);
        ui->rb_nctrl->setChecked(false);
        ui->rb_sctrl->setChecked(false);
    }
    float servoV = rec.value(7).toFloat();
    servoV = std::round(servoV * 10.0f) / 10.0f;
    ui->le_servoV->setText(QString::number(servoV));
    ui->le_servoAng->setText(rec.value(8).toString());
    ui->le_robotv->setText(rec.value(9).toString());
    int wield_type = rec.value(10).toInt();
    ui->cb_typeV->setChecked(wield_type == 0);
    ui->cb_typeLl->setChecked(wield_type == 1);
    ui->cb_typeLr->setChecked(wield_type == 2);

    int wield_level = rec.value(11).toInt();
    ui->cb_bottom_2->setChecked(wield_level == 0);
    ui->cb_sbottom_2->setChecked(wield_level == 1);
    ui->cb_premid_2->setChecked(wield_level == 2);
    ui->cb_mid_2->setChecked(wield_level == 3);
    ui->cb_cover_2->setChecked(wield_level == 4);

    int wield_line = rec.value(12).toInt();
    ui->cb_midline_2->setChecked(wield_line == 0);
    ui->cb_lftline_2->setChecked(wield_line == 1);
    ui->cb_rgtline_2->setChecked(wield_line == 2);

    QString result = rec.value(13).toString();
    ui->le_result_2->setText(result);


}

void MainWindow::on_pb_delete_clicked()
{
    bool ok;
    /*获取用户输入数据*/
    int id = ui->le_ID->text().toInt(&ok);
    if(!ok){
        QMessageBox::warning(this, "警告", "ID 字段不合法");
        return;
    }
    QSqlQuery query;
    //query.prepare("delete from employee where id=:id");
    //query.bindValue(":id", id);
    QString del = QString("delete from Data where id=%1").arg(id);
    if(!query.exec(del)){
        QMessageBox::critical(this, "删除失败", query.lastError().text());
        return;
    }
    /*刷新*/
    check_items();
}

void MainWindow::on_pb_update_clicked()
{
    bool ok;
    /*获取用户输入数据*/
    int id = ui->le_ID->text().toInt(&ok);
    if(!ok){
        QMessageBox::warning(this, "警告", "ID 字段不合法");
        return;
    }
    QSqlQuery query;
    QString del = QString("delete from Data where id=%1").arg(id);
    if(!query.exec(del)){
        QMessageBox::critical(this, "修改失败", query.lastError().text());
        return;
    }
    /*插入数据库*/
    /*获取用户输入数据*/
    int A = ui->le_a->text().toInt();
    int ssV = ui->le_ssV->text().toInt();
    int V = ui->le_v->text().toInt();
    int corrv = ui->le_corrv->text().toInt();
    if((corrv<-30) || (corrv >30)){
        QMessageBox::critical(this, "参数错误", "电压修正在-30～30之间！");
        return;
    }
    int Func = 0;
    if(ui->cb_xw->isChecked())
        Func |= (1<<3);
    if(ui->cb_fc->isChecked())
        Func |= (1<<2);
    if(ui->cb_dd->isChecked())
        Func |= (1<<1);
    if(ui->cb_gas->isChecked())
        Func |= 1;
    LOGDEBUG<<"func number:"<<Func;

    int Mode = 0;
    if(ui->rb_uniAC->isChecked())
        Mode = 0;
    else if(ui->rb_uniIPS->isChecked())
        Mode = 1;
    else if(ui->rb_job->isChecked()){
        Mode = 2;
        if((V<10) || (V >50)){
            QMessageBox::critical(this, "参数错误", "电压在10～50V之间！");
            return;
        }}
    else if(ui->rb_nctrl->isChecked())
        Mode = 3;
    else if(ui->rb_sctrl->isChecked()){
        Mode = 4;
        if((V<10) || (V >50)){
            QMessageBox::critical(this, "参数错误", "电压在10～50V之间！");
            return;
        }}
    else{
        QMessageBox::warning(this, "警告", "选择工作模式！");
        return;
    }
    float servoV = ui->le_servoV->text().toFloat();
    servoV = std::round(servoV * 10.0f) / 10.0f;
    int servoAng = ui->le_servoAng->text().toInt();
    int robotv = ui->le_robotv->text().toInt();
    int wieldType = 3;
    if(ui->cb_typeV->isChecked()) wieldType = 0;
    if(ui->cb_typeLl->isChecked()) wieldType = 1;
    if(ui->cb_typeLr->isChecked()) wieldType = 2;

    int wieldLevel = 5;
    if(ui->cb_bottom_2->isChecked()) wieldLevel = 0;
    if(ui->cb_sbottom_2->isChecked()) wieldLevel = 1;
    if(ui->cb_premid_2->isChecked()) wieldLevel = 2;
    if(ui->cb_mid_2->isChecked()) wieldLevel = 3;
    if(ui->cb_cover_2->isChecked()) wieldLevel = 4;

    int wieldLine = 3;
    if(ui->cb_midline_2->isChecked()) wieldLine = 0;
    if(ui->cb_lftline_2->isChecked()) wieldLine = 1;
    if(ui->cb_rgtline_2->isChecked()) wieldLine = 2;

    QString result = ui->le_result_2->text();

    /*插入数据库*/
    query.prepare("INSERT INTO Data "
                  "VALUES (:id,:inputA,:SSV,:inputV,:corrV,:func,"
                  ":mode,:servo_v,:servo_ang,:robotv,:wieldType,:wieldLevel,:wieldresult,:wieldline)");
    query.bindValue(0, id);
    query.bindValue(1, A);
    query.bindValue(2, ssV);
    query.bindValue(3, V);
    query.bindValue(4, corrv);
    query.bindValue(5, Func);
    query.bindValue(6, Mode);
    query.bindValue(7, servoV);
    query.bindValue(8, servoAng);
    query.bindValue(9, robotv);
    query.bindValue(10, wieldType);
    query.bindValue(11, wieldLevel);
    query.bindValue(12, result);
    query.bindValue(13, wieldLine);
    if(!query.exec()){
        LOGDEBUG<<query.lastError().text();
        //throw query.lastError().text();
        QMessageBox::critical(this, "修改失败", query.lastError().text());
        return ;
    }
    ui->le_result_2->clear();
    /*刷新*/
    check_items();
}

void MainWindow::on_pb_select_clicked()
{
    bool ok;
    int id = ui->le_ID->text().toInt(&ok);
    if(!ok){
        QMessageBox::warning(this, "警告", "ID 字段不合法");
        return;
    }

    model.setQuery(QString("select * from Data where id=%1").arg(id));
}
//数据管理页面 一元化模式下禁止输入送丝速度和电压
void MainWindow::on_rb_uniAC_clicked()
{
    set_le();
}

void MainWindow::on_rb_uniIPS_clicked()
{
    set_le();
}

void MainWindow::on_rb_job_clicked()
{
    set_le();
}

void MainWindow::on_rb_nctrl_clicked()
{
    set_le();
}

void MainWindow::on_rb_sctrl_clicked()
{
    set_le();
}

void MainWindow::set_le()
{
    if(ui->rb_uniAC->isChecked() || ui->rb_uniIPS->isChecked())
    {
        ui->le_v->clear();
        ui->le_ssV->clear();
        ui->le_v->setReadOnly(true);
        ui->le_ssV->setReadOnly(true);
    }
    else
    {
        ui->le_v->setReadOnly(false);
        ui->le_ssV->setReadOnly(false);
    }
}


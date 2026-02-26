/****************************************************************************
** Meta object code from reading C++ file 'mainwindow.h'
**
** Created by: The Qt Meta Object Compiler version 68 (Qt 6.2.4)
**
** WARNING! All changes made in this file will be lost!
*****************************************************************************/

#include <memory>
#include "../mainwindow.h"
#include <QtCore/qbytearray.h>
#include <QtCore/qmetatype.h>
#include <QtCore/QList>
#if !defined(Q_MOC_OUTPUT_REVISION)
#error "The header file 'mainwindow.h' doesn't include <QObject>."
#elif Q_MOC_OUTPUT_REVISION != 68
#error "This file was generated using the moc from 6.2.4. It"
#error "cannot be used with the include files from this version of Qt."
#error "(The moc has changed too much.)"
#endif

QT_BEGIN_MOC_NAMESPACE
QT_WARNING_PUSH
QT_WARNING_DISABLE_DEPRECATED
struct qt_meta_stringdata_MainWindow_t {
    const uint offsetsAndSize[372];
    char stringdata0[3688];
};
#define QT_MOC_LITERAL(ofs, len) \
    uint(offsetof(qt_meta_stringdata_MainWindow_t, stringdata0) + ofs), len 
static const qt_meta_stringdata_MainWindow_t qt_meta_stringdata_MainWindow = {
    {
QT_MOC_LITERAL(0, 10), // "MainWindow"
QT_MOC_LITERAL(11, 12), // "signal_write"
QT_MOC_LITERAL(24, 0), // ""
QT_MOC_LITERAL(25, 10), // "QList<int>"
QT_MOC_LITERAL(36, 12), // "signal_trans"
QT_MOC_LITERAL(49, 19), // "sendBotDataToClient"
QT_MOC_LITERAL(69, 9), // "rm_pose_t"
QT_MOC_LITERAL(79, 7), // "botData"
QT_MOC_LITERAL(87, 12), // "connectRobot"
QT_MOC_LITERAL(100, 15), // "disconnectRobot"
QT_MOC_LITERAL(116, 11), // "sendTimeron"
QT_MOC_LITERAL(128, 12), // "sendTimeroff"
QT_MOC_LITERAL(141, 9), // "setVolumn"
QT_MOC_LITERAL(151, 10), // "setMergeRa"
QT_MOC_LITERAL(162, 7), // "setLoop"
QT_MOC_LITERAL(170, 17), // "accumulated_Angle"
QT_MOC_LITERAL(188, 6), // "float&"
QT_MOC_LITERAL(195, 25), // "imageRecognitionSucceeded"
QT_MOC_LITERAL(221, 16), // "stopBatchProcess"
QT_MOC_LITERAL(238, 16), // "jsonFileExecuted"
QT_MOC_LITERAL(255, 8), // "filePath"
QT_MOC_LITERAL(264, 6), // "bkRate"
QT_MOC_LITERAL(271, 10), // "totalFiles"
QT_MOC_LITERAL(282, 10), // "stepToMove"
QT_MOC_LITERAL(293, 11), // "currentStep"
QT_MOC_LITERAL(305, 10), // "totalAngle"
QT_MOC_LITERAL(316, 12), // "initialAngle"
QT_MOC_LITERAL(329, 21), // "poseBatchSentComplete"
QT_MOC_LITERAL(351, 15), // "showCameraImage"
QT_MOC_LITERAL(367, 7), // "cv::Mat"
QT_MOC_LITERAL(375, 3), // "mat"
QT_MOC_LITERAL(379, 13), // "onPoseChecked"
QT_MOC_LITERAL(393, 17), // "batchRunJsonFiles"
QT_MOC_LITERAL(411, 18), // "batchRunJsonFiles2"
QT_MOC_LITERAL(430, 15), // "executeJsonFile"
QT_MOC_LITERAL(446, 9), // "currangle"
QT_MOC_LITERAL(456, 17), // "slot_stateChanged"
QT_MOC_LITERAL(474, 4), // "flag"
QT_MOC_LITERAL(479, 19), // "slot_bkstateChanged"
QT_MOC_LITERAL(499, 14), // "slot_readCoils"
QT_MOC_LITERAL(514, 14), // "QList<quint16>"
QT_MOC_LITERAL(529, 8), // "vAllData"
QT_MOC_LITERAL(538, 18), // "slot_readRegisters"
QT_MOC_LITERAL(557, 9), // "valueList"
QT_MOC_LITERAL(567, 15), // "slot_writeCoils"
QT_MOC_LITERAL(583, 14), // "slot_execTrans"
QT_MOC_LITERAL(598, 14), // "onTimerTimeout"
QT_MOC_LITERAL(613, 15), // "onTimerTimeout2"
QT_MOC_LITERAL(629, 19), // "on_pb_clear_clicked"
QT_MOC_LITERAL(649, 21), // "on_pb_connect_clicked"
QT_MOC_LITERAL(671, 22), // "on_pb_readCoil_clicked"
QT_MOC_LITERAL(694, 23), // "on_pb_writeCoil_clicked"
QT_MOC_LITERAL(718, 26), // "on_pb_readRegister_clicked"
QT_MOC_LITERAL(745, 27), // "on_pb_writeRegister_clicked"
QT_MOC_LITERAL(773, 21), // "on_cb_id_stateChanged"
QT_MOC_LITERAL(795, 4), // "arg1"
QT_MOC_LITERAL(800, 25), // "on_cb_inputA_stateChanged"
QT_MOC_LITERAL(826, 22), // "on_cb_SSV_stateChanged"
QT_MOC_LITERAL(849, 25), // "on_cb_inputV_stateChanged"
QT_MOC_LITERAL(875, 24), // "on_cb_corrV_stateChanged"
QT_MOC_LITERAL(900, 23), // "on_cb_func_stateChanged"
QT_MOC_LITERAL(924, 23), // "on_cb_mode_stateChanged"
QT_MOC_LITERAL(948, 20), // "on_pb_insert_clicked"
QT_MOC_LITERAL(969, 20), // "on_tableView_pressed"
QT_MOC_LITERAL(990, 11), // "QModelIndex"
QT_MOC_LITERAL(1002, 5), // "index"
QT_MOC_LITERAL(1008, 20), // "on_pb_delete_clicked"
QT_MOC_LITERAL(1029, 20), // "on_pb_update_clicked"
QT_MOC_LITERAL(1050, 20), // "on_pb_select_clicked"
QT_MOC_LITERAL(1071, 19), // "on_rb_uniAC_clicked"
QT_MOC_LITERAL(1091, 20), // "on_rb_uniIPS_clicked"
QT_MOC_LITERAL(1112, 17), // "on_rb_job_clicked"
QT_MOC_LITERAL(1130, 19), // "on_rb_nctrl_clicked"
QT_MOC_LITERAL(1150, 19), // "on_rb_sctrl_clicked"
QT_MOC_LITERAL(1170, 18), // "on_pb_Call_clicked"
QT_MOC_LITERAL(1189, 18), // "on_pb_save_clicked"
QT_MOC_LITERAL(1208, 21), // "on_rb_ACunify_clicked"
QT_MOC_LITERAL(1230, 22), // "on_rb_Ipsunify_clicked"
QT_MOC_LITERAL(1253, 17), // "on_rb_JOB_clicked"
QT_MOC_LITERAL(1271, 22), // "on_rb_Nearctrl_clicked"
QT_MOC_LITERAL(1294, 21), // "on_rb_Sepctrl_clicked"
QT_MOC_LITERAL(1316, 21), // "on_pb_execute_clicked"
QT_MOC_LITERAL(1338, 19), // "on_pb_reset_clicked"
QT_MOC_LITERAL(1358, 18), // "on_pb_stop_clicked"
QT_MOC_LITERAL(1377, 23), // "on_pb_unconnect_clicked"
QT_MOC_LITERAL(1401, 26), // "on_pb_bkdisconnect_clicked"
QT_MOC_LITERAL(1428, 23), // "on_pb_bkconnect_clicked"
QT_MOC_LITERAL(1452, 21), // "on_pb_bkstart_clicked"
QT_MOC_LITERAL(1474, 20), // "on_pb_bkstop_clicked"
QT_MOC_LITERAL(1495, 25), // "on_cb_servov_stateChanged"
QT_MOC_LITERAL(1521, 27), // "on_cb_servoang_stateChanged"
QT_MOC_LITERAL(1549, 19), // "on_seamDataReceived"
QT_MOC_LITERAL(1569, 25), // "on_stopSendButton_clicked"
QT_MOC_LITERAL(1595, 25), // "on_pb_co_armlaser_clicked"
QT_MOC_LITERAL(1621, 26), // "on_pb_dis_armlaser_clicked"
QT_MOC_LITERAL(1648, 24), // "on_pb_laseronoff_clicked"
QT_MOC_LITERAL(1673, 19), // "on_pb_laser_clicked"
QT_MOC_LITERAL(1693, 26), // "on_pb_clrRobotsend_clicked"
QT_MOC_LITERAL(1720, 26), // "on_pb_clearlstrans_clicked"
QT_MOC_LITERAL(1747, 23), // "on_pb_clearFlag_clicked"
QT_MOC_LITERAL(1771, 23), // "on_pb_saveRoute_clicked"
QT_MOC_LITERAL(1795, 17), // "on_pb_run_clicked"
QT_MOC_LITERAL(1813, 21), // "on_pb_runCtrl_clicked"
QT_MOC_LITERAL(1835, 21), // "on_pb_getwave_clicked"
QT_MOC_LITERAL(1857, 28), // "on_btn_start_get_img_clicked"
QT_MOC_LITERAL(1886, 21), // "on_pb_stoprun_clicked"
QT_MOC_LITERAL(1908, 22), // "on_sb_job_valueChanged"
QT_MOC_LITERAL(1931, 24), // "on_sb_jobId_valueChanged"
QT_MOC_LITERAL(1956, 19), // "on_pb_RShow_clicked"
QT_MOC_LITERAL(1976, 21), // "on_pushButton_clicked"
QT_MOC_LITERAL(1998, 18), // "on_pb_back_clicked"
QT_MOC_LITERAL(2017, 21), // "on_pb_cycle50_clicked"
QT_MOC_LITERAL(2039, 29), // "on_pb_saveCurrentPose_clicked"
QT_MOC_LITERAL(2069, 18), // "on_pb_seek_clicked"
QT_MOC_LITERAL(2088, 21), // "on_pb_ptworld_clicked"
QT_MOC_LITERAL(2110, 13), // "straightImage"
QT_MOC_LITERAL(2124, 10), // "roundImage"
QT_MOC_LITERAL(2135, 20), // "on_pb_FROSAC_clicked"
QT_MOC_LITERAL(2156, 20), // "on_pb_reCall_clicked"
QT_MOC_LITERAL(2177, 27), // "on_pb_getcurrentpos_clicked"
QT_MOC_LITERAL(2205, 21), // "on_pb_loadpix_clicked"
QT_MOC_LITERAL(2227, 22), // "on_pb_deletpix_clicked"
QT_MOC_LITERAL(2250, 21), // "on_pb_prevpix_clicked"
QT_MOC_LITERAL(2272, 21), // "on_pb_nextpix_clicked"
QT_MOC_LITERAL(2294, 22), // "onCheckBoxStateChanged"
QT_MOC_LITERAL(2317, 5), // "state"
QT_MOC_LITERAL(2323, 19), // "on_pb_erase_clicked"
QT_MOC_LITERAL(2343, 27), // "on_cb_Gascheck_stateChanged"
QT_MOC_LITERAL(2371, 23), // "onCheckBoxStateChanged2"
QT_MOC_LITERAL(2395, 23), // "onCheckBoxStateChanged3"
QT_MOC_LITERAL(2419, 25), // "on_cb_robotV_stateChanged"
QT_MOC_LITERAL(2445, 28), // "on_cb_wieldtype_stateChanged"
QT_MOC_LITERAL(2474, 29), // "on_cb_wieldlevel_stateChanged"
QT_MOC_LITERAL(2504, 23), // "onCheckBoxStateChanged4"
QT_MOC_LITERAL(2528, 23), // "onCheckBoxStateChanged5"
QT_MOC_LITERAL(2552, 23), // "onCheckBoxStateChanged6"
QT_MOC_LITERAL(2576, 23), // "onCheckBoxStateChanged7"
QT_MOC_LITERAL(2600, 23), // "onCheckBoxStateChanged8"
QT_MOC_LITERAL(2624, 23), // "onCheckBoxStateChanged9"
QT_MOC_LITERAL(2648, 24), // "onCheckBoxStateChanged10"
QT_MOC_LITERAL(2673, 25), // "on_cb_result_stateChanged"
QT_MOC_LITERAL(2699, 23), // "on_pb_execute_2_clicked"
QT_MOC_LITERAL(2723, 20), // "on_pb_stop_2_clicked"
QT_MOC_LITERAL(2744, 25), // "on_pb_setInsAngle_clicked"
QT_MOC_LITERAL(2770, 28), // "on_cb_wieldline_stateChanged"
QT_MOC_LITERAL(2799, 22), // "on_pb_update_2_clicked"
QT_MOC_LITERAL(2822, 22), // "on_pb_FROSAC_2_clicked"
QT_MOC_LITERAL(2845, 24), // "on_pb_clearRoute_clicked"
QT_MOC_LITERAL(2870, 21), // "on_pb_clearBk_clicked"
QT_MOC_LITERAL(2892, 21), // "on_pb_armstop_clicked"
QT_MOC_LITERAL(2914, 25), // "on_pb_reverseJson_clicked"
QT_MOC_LITERAL(2940, 27), // "on_sb_routeNum_valueChanged"
QT_MOC_LITERAL(2968, 24), // "on_pb_selectfile_clicked"
QT_MOC_LITERAL(2993, 26), // "on_pb_servoReverse_clicked"
QT_MOC_LITERAL(3020, 11), // "updateAngle"
QT_MOC_LITERAL(3032, 24), // "on_pb_changeWeld_clicked"
QT_MOC_LITERAL(3057, 22), // "on_pb_armpause_clicked"
QT_MOC_LITERAL(3080, 25), // "on_pb_armcontinue_clicked"
QT_MOC_LITERAL(3106, 26), // "on_cb_Revdraw_stateChanged"
QT_MOC_LITERAL(3133, 26), // "on_cb_Jogfeed_stateChanged"
QT_MOC_LITERAL(3160, 22), // "on_pb_runRound_clicked"
QT_MOC_LITERAL(3183, 25), // "on_cb_adjustangle_clicked"
QT_MOC_LITERAL(3209, 17), // "on_pb_adj_clicked"
QT_MOC_LITERAL(3227, 23), // "on_cb_step_stateChanged"
QT_MOC_LITERAL(3251, 18), // "on_pb_test_clicked"
QT_MOC_LITERAL(3270, 20), // "on_pb_leftup_clicked"
QT_MOC_LITERAL(3291, 16), // "on_pb_up_clicked"
QT_MOC_LITERAL(3308, 19), // "on_pb_rgtup_clicked"
QT_MOC_LITERAL(3328, 18), // "on_pb_left_clicked"
QT_MOC_LITERAL(3347, 19), // "on_pb_pause_clicked"
QT_MOC_LITERAL(3367, 19), // "on_pb_right_clicked"
QT_MOC_LITERAL(3387, 22), // "on_pb_leftdown_clicked"
QT_MOC_LITERAL(3410, 18), // "on_pb_down_clicked"
QT_MOC_LITERAL(3429, 21), // "on_pb_rgtdown_clicked"
QT_MOC_LITERAL(3451, 15), // "checkRobotSpeed"
QT_MOC_LITERAL(3467, 15), // "readVoltageData"
QT_MOC_LITERAL(3483, 15), // "readCurrentData"
QT_MOC_LITERAL(3499, 21), // "readFeederCurrentData"
QT_MOC_LITERAL(3521, 19), // "readFeederSpeedData"
QT_MOC_LITERAL(3541, 23), // "saveWeldingParamsToJson"
QT_MOC_LITERAL(3565, 25), // "on_pb_savelastImg_clicked"
QT_MOC_LITERAL(3591, 20), // "on_pb_roundV_clicked"
QT_MOC_LITERAL(3612, 22), // "on_pb_adjFDiff_clicked"
QT_MOC_LITERAL(3635, 21), // "on_pb_EHInput_clicked"
QT_MOC_LITERAL(3657, 20), // "on_pb_EHRead_clicked"
QT_MOC_LITERAL(3678, 9) // "stopServo"

    },
    "MainWindow\0signal_write\0\0QList<int>\0"
    "signal_trans\0sendBotDataToClient\0"
    "rm_pose_t\0botData\0connectRobot\0"
    "disconnectRobot\0sendTimeron\0sendTimeroff\0"
    "setVolumn\0setMergeRa\0setLoop\0"
    "accumulated_Angle\0float&\0"
    "imageRecognitionSucceeded\0stopBatchProcess\0"
    "jsonFileExecuted\0filePath\0bkRate\0"
    "totalFiles\0stepToMove\0currentStep\0"
    "totalAngle\0initialAngle\0poseBatchSentComplete\0"
    "showCameraImage\0cv::Mat\0mat\0onPoseChecked\0"
    "batchRunJsonFiles\0batchRunJsonFiles2\0"
    "executeJsonFile\0currangle\0slot_stateChanged\0"
    "flag\0slot_bkstateChanged\0slot_readCoils\0"
    "QList<quint16>\0vAllData\0slot_readRegisters\0"
    "valueList\0slot_writeCoils\0slot_execTrans\0"
    "onTimerTimeout\0onTimerTimeout2\0"
    "on_pb_clear_clicked\0on_pb_connect_clicked\0"
    "on_pb_readCoil_clicked\0on_pb_writeCoil_clicked\0"
    "on_pb_readRegister_clicked\0"
    "on_pb_writeRegister_clicked\0"
    "on_cb_id_stateChanged\0arg1\0"
    "on_cb_inputA_stateChanged\0"
    "on_cb_SSV_stateChanged\0on_cb_inputV_stateChanged\0"
    "on_cb_corrV_stateChanged\0"
    "on_cb_func_stateChanged\0on_cb_mode_stateChanged\0"
    "on_pb_insert_clicked\0on_tableView_pressed\0"
    "QModelIndex\0index\0on_pb_delete_clicked\0"
    "on_pb_update_clicked\0on_pb_select_clicked\0"
    "on_rb_uniAC_clicked\0on_rb_uniIPS_clicked\0"
    "on_rb_job_clicked\0on_rb_nctrl_clicked\0"
    "on_rb_sctrl_clicked\0on_pb_Call_clicked\0"
    "on_pb_save_clicked\0on_rb_ACunify_clicked\0"
    "on_rb_Ipsunify_clicked\0on_rb_JOB_clicked\0"
    "on_rb_Nearctrl_clicked\0on_rb_Sepctrl_clicked\0"
    "on_pb_execute_clicked\0on_pb_reset_clicked\0"
    "on_pb_stop_clicked\0on_pb_unconnect_clicked\0"
    "on_pb_bkdisconnect_clicked\0"
    "on_pb_bkconnect_clicked\0on_pb_bkstart_clicked\0"
    "on_pb_bkstop_clicked\0on_cb_servov_stateChanged\0"
    "on_cb_servoang_stateChanged\0"
    "on_seamDataReceived\0on_stopSendButton_clicked\0"
    "on_pb_co_armlaser_clicked\0"
    "on_pb_dis_armlaser_clicked\0"
    "on_pb_laseronoff_clicked\0on_pb_laser_clicked\0"
    "on_pb_clrRobotsend_clicked\0"
    "on_pb_clearlstrans_clicked\0"
    "on_pb_clearFlag_clicked\0on_pb_saveRoute_clicked\0"
    "on_pb_run_clicked\0on_pb_runCtrl_clicked\0"
    "on_pb_getwave_clicked\0"
    "on_btn_start_get_img_clicked\0"
    "on_pb_stoprun_clicked\0on_sb_job_valueChanged\0"
    "on_sb_jobId_valueChanged\0on_pb_RShow_clicked\0"
    "on_pushButton_clicked\0on_pb_back_clicked\0"
    "on_pb_cycle50_clicked\0"
    "on_pb_saveCurrentPose_clicked\0"
    "on_pb_seek_clicked\0on_pb_ptworld_clicked\0"
    "straightImage\0roundImage\0on_pb_FROSAC_clicked\0"
    "on_pb_reCall_clicked\0on_pb_getcurrentpos_clicked\0"
    "on_pb_loadpix_clicked\0on_pb_deletpix_clicked\0"
    "on_pb_prevpix_clicked\0on_pb_nextpix_clicked\0"
    "onCheckBoxStateChanged\0state\0"
    "on_pb_erase_clicked\0on_cb_Gascheck_stateChanged\0"
    "onCheckBoxStateChanged2\0onCheckBoxStateChanged3\0"
    "on_cb_robotV_stateChanged\0"
    "on_cb_wieldtype_stateChanged\0"
    "on_cb_wieldlevel_stateChanged\0"
    "onCheckBoxStateChanged4\0onCheckBoxStateChanged5\0"
    "onCheckBoxStateChanged6\0onCheckBoxStateChanged7\0"
    "onCheckBoxStateChanged8\0onCheckBoxStateChanged9\0"
    "onCheckBoxStateChanged10\0"
    "on_cb_result_stateChanged\0"
    "on_pb_execute_2_clicked\0on_pb_stop_2_clicked\0"
    "on_pb_setInsAngle_clicked\0"
    "on_cb_wieldline_stateChanged\0"
    "on_pb_update_2_clicked\0on_pb_FROSAC_2_clicked\0"
    "on_pb_clearRoute_clicked\0on_pb_clearBk_clicked\0"
    "on_pb_armstop_clicked\0on_pb_reverseJson_clicked\0"
    "on_sb_routeNum_valueChanged\0"
    "on_pb_selectfile_clicked\0"
    "on_pb_servoReverse_clicked\0updateAngle\0"
    "on_pb_changeWeld_clicked\0"
    "on_pb_armpause_clicked\0on_pb_armcontinue_clicked\0"
    "on_cb_Revdraw_stateChanged\0"
    "on_cb_Jogfeed_stateChanged\0"
    "on_pb_runRound_clicked\0on_cb_adjustangle_clicked\0"
    "on_pb_adj_clicked\0on_cb_step_stateChanged\0"
    "on_pb_test_clicked\0on_pb_leftup_clicked\0"
    "on_pb_up_clicked\0on_pb_rgtup_clicked\0"
    "on_pb_left_clicked\0on_pb_pause_clicked\0"
    "on_pb_right_clicked\0on_pb_leftdown_clicked\0"
    "on_pb_down_clicked\0on_pb_rgtdown_clicked\0"
    "checkRobotSpeed\0readVoltageData\0"
    "readCurrentData\0readFeederCurrentData\0"
    "readFeederSpeedData\0saveWeldingParamsToJson\0"
    "on_pb_savelastImg_clicked\0"
    "on_pb_roundV_clicked\0on_pb_adjFDiff_clicked\0"
    "on_pb_EHInput_clicked\0on_pb_EHRead_clicked\0"
    "stopServo"
};
#undef QT_MOC_LITERAL

static const uint qt_meta_data_MainWindow[] = {

 // content:
      10,       // revision
       0,       // classname
       0,    0, // classinfo
     162,   14, // methods
       0,    0, // properties
       0,    0, // enums/sets
       0,    0, // constructors
       0,       // flags
      15,       // signalCount

 // signals: name, argc, parameters, tag, flags, initial metatype offsets
       1,    1,  986,    2, 0x06,    1 /* Public */,
       4,    1,  989,    2, 0x06,    3 /* Public */,
       5,    1,  992,    2, 0x06,    5 /* Public */,
       8,    2,  995,    2, 0x06,    7 /* Public */,
       9,    0, 1000,    2, 0x06,   10 /* Public */,
      10,    0, 1001,    2, 0x06,   11 /* Public */,
      11,    0, 1002,    2, 0x06,   12 /* Public */,
      12,    1, 1003,    2, 0x06,   13 /* Public */,
      13,    1, 1006,    2, 0x06,   15 /* Public */,
      14,    1, 1009,    2, 0x06,   17 /* Public */,
      15,    1, 1012,    2, 0x06,   19 /* Public */,
      17,    0, 1015,    2, 0x06,   21 /* Public */,
      18,    0, 1016,    2, 0x06,   22 /* Public */,
      19,    7, 1017,    2, 0x06,   23 /* Public */,
      27,    1, 1032,    2, 0x06,   31 /* Public */,

 // slots: name, argc, parameters, tag, flags, initial metatype offsets
      28,    1, 1035,    2, 0x0a,   33 /* Public */,
      31,    0, 1038,    2, 0x0a,   35 /* Public */,
      32,    0, 1039,    2, 0x08,   36 /* Private */,
      33,    0, 1040,    2, 0x08,   37 /* Private */,
      34,    4, 1041,    2, 0x08,   38 /* Private */,
      36,    1, 1050,    2, 0x08,   43 /* Private */,
      38,    1, 1053,    2, 0x08,   45 /* Private */,
      39,    1, 1056,    2, 0x08,   47 /* Private */,
      42,    1, 1059,    2, 0x08,   49 /* Private */,
      44,    1, 1062,    2, 0x08,   51 /* Private */,
      45,    1, 1065,    2, 0x08,   53 /* Private */,
      46,    0, 1068,    2, 0x08,   55 /* Private */,
      47,    0, 1069,    2, 0x08,   56 /* Private */,
      48,    0, 1070,    2, 0x08,   57 /* Private */,
      49,    0, 1071,    2, 0x08,   58 /* Private */,
      50,    0, 1072,    2, 0x08,   59 /* Private */,
      51,    0, 1073,    2, 0x08,   60 /* Private */,
      52,    0, 1074,    2, 0x08,   61 /* Private */,
      53,    0, 1075,    2, 0x08,   62 /* Private */,
      54,    1, 1076,    2, 0x08,   63 /* Private */,
      56,    1, 1079,    2, 0x08,   65 /* Private */,
      57,    1, 1082,    2, 0x08,   67 /* Private */,
      58,    1, 1085,    2, 0x08,   69 /* Private */,
      59,    1, 1088,    2, 0x08,   71 /* Private */,
      60,    1, 1091,    2, 0x08,   73 /* Private */,
      61,    1, 1094,    2, 0x08,   75 /* Private */,
      62,    0, 1097,    2, 0x08,   77 /* Private */,
      63,    1, 1098,    2, 0x08,   78 /* Private */,
      66,    0, 1101,    2, 0x08,   80 /* Private */,
      67,    0, 1102,    2, 0x08,   81 /* Private */,
      68,    0, 1103,    2, 0x08,   82 /* Private */,
      69,    0, 1104,    2, 0x08,   83 /* Private */,
      70,    0, 1105,    2, 0x08,   84 /* Private */,
      71,    0, 1106,    2, 0x08,   85 /* Private */,
      72,    0, 1107,    2, 0x08,   86 /* Private */,
      73,    0, 1108,    2, 0x08,   87 /* Private */,
      74,    0, 1109,    2, 0x08,   88 /* Private */,
      75,    0, 1110,    2, 0x08,   89 /* Private */,
      76,    0, 1111,    2, 0x08,   90 /* Private */,
      77,    0, 1112,    2, 0x08,   91 /* Private */,
      78,    0, 1113,    2, 0x08,   92 /* Private */,
      79,    0, 1114,    2, 0x08,   93 /* Private */,
      80,    0, 1115,    2, 0x08,   94 /* Private */,
      81,    0, 1116,    2, 0x08,   95 /* Private */,
      82,    0, 1117,    2, 0x08,   96 /* Private */,
      83,    0, 1118,    2, 0x08,   97 /* Private */,
      84,    0, 1119,    2, 0x08,   98 /* Private */,
      85,    0, 1120,    2, 0x08,   99 /* Private */,
      86,    0, 1121,    2, 0x08,  100 /* Private */,
      87,    0, 1122,    2, 0x08,  101 /* Private */,
      88,    0, 1123,    2, 0x08,  102 /* Private */,
      89,    1, 1124,    2, 0x08,  103 /* Private */,
      90,    1, 1127,    2, 0x08,  105 /* Private */,
      91,    1, 1130,    2, 0x08,  107 /* Private */,
      92,    0, 1133,    2, 0x08,  109 /* Private */,
      93,    0, 1134,    2, 0x08,  110 /* Private */,
      94,    0, 1135,    2, 0x08,  111 /* Private */,
      95,    0, 1136,    2, 0x08,  112 /* Private */,
      96,    0, 1137,    2, 0x08,  113 /* Private */,
      97,    0, 1138,    2, 0x08,  114 /* Private */,
      98,    0, 1139,    2, 0x08,  115 /* Private */,
      99,    0, 1140,    2, 0x08,  116 /* Private */,
     100,    0, 1141,    2, 0x08,  117 /* Private */,
     101,    0, 1142,    2, 0x08,  118 /* Private */,
     102,    0, 1143,    2, 0x08,  119 /* Private */,
     103,    0, 1144,    2, 0x08,  120 /* Private */,
     104,    0, 1145,    2, 0x08,  121 /* Private */,
     105,    0, 1146,    2, 0x08,  122 /* Private */,
     106,    1, 1147,    2, 0x08,  123 /* Private */,
     107,    1, 1150,    2, 0x08,  125 /* Private */,
     108,    0, 1153,    2, 0x08,  127 /* Private */,
     109,    0, 1154,    2, 0x08,  128 /* Private */,
     110,    0, 1155,    2, 0x08,  129 /* Private */,
     111,    0, 1156,    2, 0x08,  130 /* Private */,
     112,    0, 1157,    2, 0x08,  131 /* Private */,
     113,    0, 1158,    2, 0x08,  132 /* Private */,
     114,    0, 1159,    2, 0x08,  133 /* Private */,
     115,    0, 1160,    2, 0x08,  134 /* Private */,
     116,    0, 1161,    2, 0x08,  135 /* Private */,
     117,    0, 1162,    2, 0x08,  136 /* Private */,
     118,    0, 1163,    2, 0x08,  137 /* Private */,
     119,    0, 1164,    2, 0x08,  138 /* Private */,
     120,    0, 1165,    2, 0x08,  139 /* Private */,
     121,    0, 1166,    2, 0x08,  140 /* Private */,
     122,    0, 1167,    2, 0x08,  141 /* Private */,
     123,    0, 1168,    2, 0x08,  142 /* Private */,
     124,    1, 1169,    2, 0x08,  143 /* Private */,
     126,    0, 1172,    2, 0x08,  145 /* Private */,
     127,    1, 1173,    2, 0x08,  146 /* Private */,
     128,    1, 1176,    2, 0x08,  148 /* Private */,
     129,    1, 1179,    2, 0x08,  150 /* Private */,
     130,    1, 1182,    2, 0x08,  152 /* Private */,
     131,    1, 1185,    2, 0x08,  154 /* Private */,
     132,    1, 1188,    2, 0x08,  156 /* Private */,
     133,    1, 1191,    2, 0x08,  158 /* Private */,
     134,    1, 1194,    2, 0x08,  160 /* Private */,
     135,    1, 1197,    2, 0x08,  162 /* Private */,
     136,    1, 1200,    2, 0x08,  164 /* Private */,
     137,    1, 1203,    2, 0x08,  166 /* Private */,
     138,    1, 1206,    2, 0x08,  168 /* Private */,
     139,    1, 1209,    2, 0x08,  170 /* Private */,
     140,    1, 1212,    2, 0x08,  172 /* Private */,
     141,    0, 1215,    2, 0x08,  174 /* Private */,
     142,    0, 1216,    2, 0x08,  175 /* Private */,
     143,    0, 1217,    2, 0x08,  176 /* Private */,
     144,    1, 1218,    2, 0x08,  177 /* Private */,
     145,    0, 1221,    2, 0x08,  179 /* Private */,
     146,    0, 1222,    2, 0x08,  180 /* Private */,
     147,    0, 1223,    2, 0x08,  181 /* Private */,
     148,    0, 1224,    2, 0x08,  182 /* Private */,
     149,    0, 1225,    2, 0x08,  183 /* Private */,
     150,    0, 1226,    2, 0x08,  184 /* Private */,
     151,    1, 1227,    2, 0x08,  185 /* Private */,
     152,    0, 1230,    2, 0x08,  187 /* Private */,
     153,    0, 1231,    2, 0x08,  188 /* Private */,
     154,    0, 1232,    2, 0x08,  189 /* Private */,
     155,    0, 1233,    2, 0x08,  190 /* Private */,
     156,    0, 1234,    2, 0x08,  191 /* Private */,
     157,    0, 1235,    2, 0x08,  192 /* Private */,
     158,    1, 1236,    2, 0x08,  193 /* Private */,
     159,    1, 1239,    2, 0x08,  195 /* Private */,
     160,    0, 1242,    2, 0x08,  197 /* Private */,
     161,    0, 1243,    2, 0x08,  198 /* Private */,
     162,    0, 1244,    2, 0x08,  199 /* Private */,
     163,    1, 1245,    2, 0x08,  200 /* Private */,
     164,    0, 1248,    2, 0x08,  202 /* Private */,
     165,    0, 1249,    2, 0x08,  203 /* Private */,
     166,    0, 1250,    2, 0x08,  204 /* Private */,
     167,    0, 1251,    2, 0x08,  205 /* Private */,
     168,    0, 1252,    2, 0x08,  206 /* Private */,
     169,    0, 1253,    2, 0x08,  207 /* Private */,
     170,    0, 1254,    2, 0x08,  208 /* Private */,
     171,    0, 1255,    2, 0x08,  209 /* Private */,
     172,    0, 1256,    2, 0x08,  210 /* Private */,
     173,    0, 1257,    2, 0x08,  211 /* Private */,
     174,    0, 1258,    2, 0x08,  212 /* Private */,
     175,    0, 1259,    2, 0x08,  213 /* Private */,
     176,    0, 1260,    2, 0x08,  214 /* Private */,
     177,    0, 1261,    2, 0x08,  215 /* Private */,
     178,    0, 1262,    2, 0x08,  216 /* Private */,
     179,    0, 1263,    2, 0x08,  217 /* Private */,
     180,    0, 1264,    2, 0x08,  218 /* Private */,
     181,    0, 1265,    2, 0x08,  219 /* Private */,
     182,    0, 1266,    2, 0x08,  220 /* Private */,
     183,    0, 1267,    2, 0x08,  221 /* Private */,
     184,    0, 1268,    2, 0x08,  222 /* Private */,

 // methods: name, argc, parameters, tag, flags, initial metatype offsets
     185,    0, 1269,    2, 0x00,  223 /* Private */,

 // signals: parameters
    QMetaType::Void, 0x80000000 | 3,    2,
    QMetaType::Void, 0x80000000 | 3,    2,
    QMetaType::Void, 0x80000000 | 6,    7,
    QMetaType::Void, QMetaType::QString, QMetaType::UShort,    2,    2,
    QMetaType::Void,
    QMetaType::Void,
    QMetaType::Void,
    QMetaType::Void, QMetaType::Int,    2,
    QMetaType::Void, QMetaType::Int,    2,
    QMetaType::Void, QMetaType::Int,    2,
    QMetaType::Void, 0x80000000 | 16,    2,
    QMetaType::Void,
    QMetaType::Void,
    QMetaType::Void, QMetaType::QString, QMetaType::Float, QMetaType::Int, QMetaType::Float, 0x80000000 | 16, QMetaType::Float, QMetaType::Float,   20,   21,   22,   23,   24,   25,   26,
    QMetaType::Void, QMetaType::QString,   20,

 // slots: parameters
    QMetaType::Void, 0x80000000 | 29,   30,
    QMetaType::Void,
    QMetaType::Void,
    QMetaType::Void,
    QMetaType::Void, QMetaType::QString, QMetaType::Float, QMetaType::Float, QMetaType::Float,   20,   21,   23,   35,
    QMetaType::Void, QMetaType::Bool,   37,
    QMetaType::Void, QMetaType::Bool,   37,
    QMetaType::Void, 0x80000000 | 40,   41,
    QMetaType::Void, 0x80000000 | 40,   43,
    QMetaType::Void, 0x80000000 | 40,    2,
    QMetaType::Void, 0x80000000 | 40,    2,
    QMetaType::Void,
    QMetaType::Void,
    QMetaType::Void,
    QMetaType::Bool,
    QMetaType::Void,
    QMetaType::Void,
    QMetaType::Void,
    QMetaType::Void,
    QMetaType::Void, QMetaType::Int,   55,
    QMetaType::Void, QMetaType::Int,   55,
    QMetaType::Void, QMetaType::Int,   55,
    QMetaType::Void, QMetaType::Int,   55,
    QMetaType::Void, QMetaType::Int,   55,
    QMetaType::Void, QMetaType::Int,   55,
    QMetaType::Void, QMetaType::Int,   55,
    QMetaType::Void,
    QMetaType::Void, 0x80000000 | 64,   65,
    QMetaType::Void,
    QMetaType::Void,
    QMetaType::Void,
    QMetaType::Void,
    QMetaType::Void,
    QMetaType::Void,
    QMetaType::Void,
    QMetaType::Void,
    QMetaType::Void,
    QMetaType::Void,
    QMetaType::Void,
    QMetaType::Void,
    QMetaType::Void,
    QMetaType::Void,
    QMetaType::Void,
    QMetaType::Void,
    QMetaType::Void,
    QMetaType::Void,
    QMetaType::Void,
    QMetaType::Void,
    QMetaType::Bool,
    QMetaType::Void,
    QMetaType::Void,
    QMetaType::Void, QMetaType::Int,   55,
    QMetaType::Void, QMetaType::Int,   55,
    QMetaType::Void, QMetaType::QByteArray,    2,
    QMetaType::Void,
    QMetaType::Void,
    QMetaType::Void,
    QMetaType::Void,
    QMetaType::Void,
    QMetaType::Void,
    QMetaType::Void,
    QMetaType::Void,
    QMetaType::Void,
    QMetaType::Void,
    QMetaType::Void,
    QMetaType::Void,
    QMetaType::Void,
    QMetaType::Void,
    QMetaType::Void, QMetaType::Int,   55,
    QMetaType::Void, QMetaType::Int,   55,
    QMetaType::Void,
    QMetaType::Void,
    QMetaType::Void,
    QMetaType::Void,
    QMetaType::Void,
    QMetaType::Void,
    QMetaType::Void,
    QMetaType::Void,
    QMetaType::Void,
    QMetaType::Void,
    QMetaType::Void,
    QMetaType::Void,
    QMetaType::Void,
    QMetaType::Void,
    QMetaType::Void,
    QMetaType::Void,
    QMetaType::Void, QMetaType::Int,  125,
    QMetaType::Void,
    QMetaType::Void, QMetaType::Int,   55,
    QMetaType::Void, QMetaType::Int,  125,
    QMetaType::Void, QMetaType::Int,  125,
    QMetaType::Void, QMetaType::Int,   55,
    QMetaType::Void, QMetaType::Int,   55,
    QMetaType::Void, QMetaType::Int,   55,
    QMetaType::Void, QMetaType::Int,  125,
    QMetaType::Void, QMetaType::Int,  125,
    QMetaType::Void, QMetaType::Int,  125,
    QMetaType::Void, QMetaType::Int,  125,
    QMetaType::Void, QMetaType::Int,  125,
    QMetaType::Void, QMetaType::Int,  125,
    QMetaType::Void, QMetaType::Int,  125,
    QMetaType::Void, QMetaType::Int,   55,
    QMetaType::Void,
    QMetaType::Void,
    QMetaType::Void,
    QMetaType::Void, QMetaType::Int,   55,
    QMetaType::Void,
    QMetaType::Void,
    QMetaType::Void,
    QMetaType::Void,
    QMetaType::Void,
    QMetaType::Void,
    QMetaType::Void, QMetaType::Int,   55,
    QMetaType::Void,
    QMetaType::Void,
    QMetaType::Void,
    QMetaType::Void,
    QMetaType::Void,
    QMetaType::Void,
    QMetaType::Void, QMetaType::Int,   55,
    QMetaType::Void, QMetaType::Int,   55,
    QMetaType::Void,
    QMetaType::Void,
    QMetaType::Void,
    QMetaType::Void, QMetaType::Int,   55,
    QMetaType::Void,
    QMetaType::Void,
    QMetaType::Void,
    QMetaType::Void,
    QMetaType::Void,
    QMetaType::Void,
    QMetaType::Void,
    QMetaType::Void,
    QMetaType::Void,
    QMetaType::Void,
    QMetaType::Void,
    QMetaType::Void,
    QMetaType::Void,
    QMetaType::Void,
    QMetaType::Void,
    QMetaType::Void,
    QMetaType::Void,
    QMetaType::Void,
    QMetaType::Void,
    QMetaType::Void,
    QMetaType::Void,

 // methods: parameters
    QMetaType::Void,

       0        // eod
};

void MainWindow::qt_static_metacall(QObject *_o, QMetaObject::Call _c, int _id, void **_a)
{
    if (_c == QMetaObject::InvokeMetaMethod) {
        auto *_t = static_cast<MainWindow *>(_o);
        (void)_t;
        switch (_id) {
        case 0: _t->signal_write((*reinterpret_cast< std::add_pointer_t<QList<int>>>(_a[1]))); break;
        case 1: _t->signal_trans((*reinterpret_cast< std::add_pointer_t<QList<int>>>(_a[1]))); break;
        case 2: _t->sendBotDataToClient((*reinterpret_cast< std::add_pointer_t<rm_pose_t>>(_a[1]))); break;
        case 3: _t->connectRobot((*reinterpret_cast< std::add_pointer_t<QString>>(_a[1])),(*reinterpret_cast< std::add_pointer_t<quint16>>(_a[2]))); break;
        case 4: _t->disconnectRobot(); break;
        case 5: _t->sendTimeron(); break;
        case 6: _t->sendTimeroff(); break;
        case 7: _t->setVolumn((*reinterpret_cast< std::add_pointer_t<int>>(_a[1]))); break;
        case 8: _t->setMergeRa((*reinterpret_cast< std::add_pointer_t<int>>(_a[1]))); break;
        case 9: _t->setLoop((*reinterpret_cast< std::add_pointer_t<int>>(_a[1]))); break;
        case 10: _t->accumulated_Angle((*reinterpret_cast< std::add_pointer_t<float&>>(_a[1]))); break;
        case 11: _t->imageRecognitionSucceeded(); break;
        case 12: _t->stopBatchProcess(); break;
        case 13: _t->jsonFileExecuted((*reinterpret_cast< std::add_pointer_t<QString>>(_a[1])),(*reinterpret_cast< std::add_pointer_t<float>>(_a[2])),(*reinterpret_cast< std::add_pointer_t<int>>(_a[3])),(*reinterpret_cast< std::add_pointer_t<float>>(_a[4])),(*reinterpret_cast< std::add_pointer_t<float&>>(_a[5])),(*reinterpret_cast< std::add_pointer_t<float>>(_a[6])),(*reinterpret_cast< std::add_pointer_t<float>>(_a[7]))); break;
        case 14: _t->poseBatchSentComplete((*reinterpret_cast< std::add_pointer_t<QString>>(_a[1]))); break;
        case 15: _t->showCameraImage((*reinterpret_cast< std::add_pointer_t<cv::Mat>>(_a[1]))); break;
        case 16: _t->onPoseChecked(); break;
        case 17: _t->batchRunJsonFiles(); break;
        case 18: _t->batchRunJsonFiles2(); break;
        case 19: _t->executeJsonFile((*reinterpret_cast< std::add_pointer_t<QString>>(_a[1])),(*reinterpret_cast< std::add_pointer_t<float>>(_a[2])),(*reinterpret_cast< std::add_pointer_t<float>>(_a[3])),(*reinterpret_cast< std::add_pointer_t<float>>(_a[4]))); break;
        case 20: _t->slot_stateChanged((*reinterpret_cast< std::add_pointer_t<bool>>(_a[1]))); break;
        case 21: _t->slot_bkstateChanged((*reinterpret_cast< std::add_pointer_t<bool>>(_a[1]))); break;
        case 22: _t->slot_readCoils((*reinterpret_cast< std::add_pointer_t<QList<quint16>>>(_a[1]))); break;
        case 23: _t->slot_readRegisters((*reinterpret_cast< std::add_pointer_t<QList<quint16>>>(_a[1]))); break;
        case 24: _t->slot_writeCoils((*reinterpret_cast< std::add_pointer_t<QList<quint16>>>(_a[1]))); break;
        case 25: _t->slot_execTrans((*reinterpret_cast< std::add_pointer_t<QList<quint16>>>(_a[1]))); break;
        case 26: _t->onTimerTimeout(); break;
        case 27: _t->onTimerTimeout2(); break;
        case 28: _t->on_pb_clear_clicked(); break;
        case 29: { bool _r = _t->on_pb_connect_clicked();
            if (_a[0]) *reinterpret_cast< bool*>(_a[0]) = std::move(_r); }  break;
        case 30: _t->on_pb_readCoil_clicked(); break;
        case 31: _t->on_pb_writeCoil_clicked(); break;
        case 32: _t->on_pb_readRegister_clicked(); break;
        case 33: _t->on_pb_writeRegister_clicked(); break;
        case 34: _t->on_cb_id_stateChanged((*reinterpret_cast< std::add_pointer_t<int>>(_a[1]))); break;
        case 35: _t->on_cb_inputA_stateChanged((*reinterpret_cast< std::add_pointer_t<int>>(_a[1]))); break;
        case 36: _t->on_cb_SSV_stateChanged((*reinterpret_cast< std::add_pointer_t<int>>(_a[1]))); break;
        case 37: _t->on_cb_inputV_stateChanged((*reinterpret_cast< std::add_pointer_t<int>>(_a[1]))); break;
        case 38: _t->on_cb_corrV_stateChanged((*reinterpret_cast< std::add_pointer_t<int>>(_a[1]))); break;
        case 39: _t->on_cb_func_stateChanged((*reinterpret_cast< std::add_pointer_t<int>>(_a[1]))); break;
        case 40: _t->on_cb_mode_stateChanged((*reinterpret_cast< std::add_pointer_t<int>>(_a[1]))); break;
        case 41: _t->on_pb_insert_clicked(); break;
        case 42: _t->on_tableView_pressed((*reinterpret_cast< std::add_pointer_t<QModelIndex>>(_a[1]))); break;
        case 43: _t->on_pb_delete_clicked(); break;
        case 44: _t->on_pb_update_clicked(); break;
        case 45: _t->on_pb_select_clicked(); break;
        case 46: _t->on_rb_uniAC_clicked(); break;
        case 47: _t->on_rb_uniIPS_clicked(); break;
        case 48: _t->on_rb_job_clicked(); break;
        case 49: _t->on_rb_nctrl_clicked(); break;
        case 50: _t->on_rb_sctrl_clicked(); break;
        case 51: _t->on_pb_Call_clicked(); break;
        case 52: _t->on_pb_save_clicked(); break;
        case 53: _t->on_rb_ACunify_clicked(); break;
        case 54: _t->on_rb_Ipsunify_clicked(); break;
        case 55: _t->on_rb_JOB_clicked(); break;
        case 56: _t->on_rb_Nearctrl_clicked(); break;
        case 57: _t->on_rb_Sepctrl_clicked(); break;
        case 58: _t->on_pb_execute_clicked(); break;
        case 59: _t->on_pb_reset_clicked(); break;
        case 60: _t->on_pb_stop_clicked(); break;
        case 61: _t->on_pb_unconnect_clicked(); break;
        case 62: _t->on_pb_bkdisconnect_clicked(); break;
        case 63: { bool _r = _t->on_pb_bkconnect_clicked();
            if (_a[0]) *reinterpret_cast< bool*>(_a[0]) = std::move(_r); }  break;
        case 64: _t->on_pb_bkstart_clicked(); break;
        case 65: _t->on_pb_bkstop_clicked(); break;
        case 66: _t->on_cb_servov_stateChanged((*reinterpret_cast< std::add_pointer_t<int>>(_a[1]))); break;
        case 67: _t->on_cb_servoang_stateChanged((*reinterpret_cast< std::add_pointer_t<int>>(_a[1]))); break;
        case 68: _t->on_seamDataReceived((*reinterpret_cast< std::add_pointer_t<QByteArray>>(_a[1]))); break;
        case 69: _t->on_stopSendButton_clicked(); break;
        case 70: _t->on_pb_co_armlaser_clicked(); break;
        case 71: _t->on_pb_dis_armlaser_clicked(); break;
        case 72: _t->on_pb_laseronoff_clicked(); break;
        case 73: _t->on_pb_laser_clicked(); break;
        case 74: _t->on_pb_clrRobotsend_clicked(); break;
        case 75: _t->on_pb_clearlstrans_clicked(); break;
        case 76: _t->on_pb_clearFlag_clicked(); break;
        case 77: _t->on_pb_saveRoute_clicked(); break;
        case 78: _t->on_pb_run_clicked(); break;
        case 79: _t->on_pb_runCtrl_clicked(); break;
        case 80: _t->on_pb_getwave_clicked(); break;
        case 81: _t->on_btn_start_get_img_clicked(); break;
        case 82: _t->on_pb_stoprun_clicked(); break;
        case 83: _t->on_sb_job_valueChanged((*reinterpret_cast< std::add_pointer_t<int>>(_a[1]))); break;
        case 84: _t->on_sb_jobId_valueChanged((*reinterpret_cast< std::add_pointer_t<int>>(_a[1]))); break;
        case 85: _t->on_pb_RShow_clicked(); break;
        case 86: _t->on_pushButton_clicked(); break;
        case 87: _t->on_pb_back_clicked(); break;
        case 88: _t->on_pb_cycle50_clicked(); break;
        case 89: _t->on_pb_saveCurrentPose_clicked(); break;
        case 90: _t->on_pb_seek_clicked(); break;
        case 91: _t->on_pb_ptworld_clicked(); break;
        case 92: _t->straightImage(); break;
        case 93: _t->roundImage(); break;
        case 94: _t->on_pb_FROSAC_clicked(); break;
        case 95: _t->on_pb_reCall_clicked(); break;
        case 96: _t->on_pb_getcurrentpos_clicked(); break;
        case 97: _t->on_pb_loadpix_clicked(); break;
        case 98: _t->on_pb_deletpix_clicked(); break;
        case 99: _t->on_pb_prevpix_clicked(); break;
        case 100: _t->on_pb_nextpix_clicked(); break;
        case 101: _t->onCheckBoxStateChanged((*reinterpret_cast< std::add_pointer_t<int>>(_a[1]))); break;
        case 102: _t->on_pb_erase_clicked(); break;
        case 103: _t->on_cb_Gascheck_stateChanged((*reinterpret_cast< std::add_pointer_t<int>>(_a[1]))); break;
        case 104: _t->onCheckBoxStateChanged2((*reinterpret_cast< std::add_pointer_t<int>>(_a[1]))); break;
        case 105: _t->onCheckBoxStateChanged3((*reinterpret_cast< std::add_pointer_t<int>>(_a[1]))); break;
        case 106: _t->on_cb_robotV_stateChanged((*reinterpret_cast< std::add_pointer_t<int>>(_a[1]))); break;
        case 107: _t->on_cb_wieldtype_stateChanged((*reinterpret_cast< std::add_pointer_t<int>>(_a[1]))); break;
        case 108: _t->on_cb_wieldlevel_stateChanged((*reinterpret_cast< std::add_pointer_t<int>>(_a[1]))); break;
        case 109: _t->onCheckBoxStateChanged4((*reinterpret_cast< std::add_pointer_t<int>>(_a[1]))); break;
        case 110: _t->onCheckBoxStateChanged5((*reinterpret_cast< std::add_pointer_t<int>>(_a[1]))); break;
        case 111: _t->onCheckBoxStateChanged6((*reinterpret_cast< std::add_pointer_t<int>>(_a[1]))); break;
        case 112: _t->onCheckBoxStateChanged7((*reinterpret_cast< std::add_pointer_t<int>>(_a[1]))); break;
        case 113: _t->onCheckBoxStateChanged8((*reinterpret_cast< std::add_pointer_t<int>>(_a[1]))); break;
        case 114: _t->onCheckBoxStateChanged9((*reinterpret_cast< std::add_pointer_t<int>>(_a[1]))); break;
        case 115: _t->onCheckBoxStateChanged10((*reinterpret_cast< std::add_pointer_t<int>>(_a[1]))); break;
        case 116: _t->on_cb_result_stateChanged((*reinterpret_cast< std::add_pointer_t<int>>(_a[1]))); break;
        case 117: _t->on_pb_execute_2_clicked(); break;
        case 118: _t->on_pb_stop_2_clicked(); break;
        case 119: _t->on_pb_setInsAngle_clicked(); break;
        case 120: _t->on_cb_wieldline_stateChanged((*reinterpret_cast< std::add_pointer_t<int>>(_a[1]))); break;
        case 121: _t->on_pb_update_2_clicked(); break;
        case 122: _t->on_pb_FROSAC_2_clicked(); break;
        case 123: _t->on_pb_clearRoute_clicked(); break;
        case 124: _t->on_pb_clearBk_clicked(); break;
        case 125: _t->on_pb_armstop_clicked(); break;
        case 126: _t->on_pb_reverseJson_clicked(); break;
        case 127: _t->on_sb_routeNum_valueChanged((*reinterpret_cast< std::add_pointer_t<int>>(_a[1]))); break;
        case 128: _t->on_pb_selectfile_clicked(); break;
        case 129: _t->on_pb_servoReverse_clicked(); break;
        case 130: _t->updateAngle(); break;
        case 131: _t->on_pb_changeWeld_clicked(); break;
        case 132: _t->on_pb_armpause_clicked(); break;
        case 133: _t->on_pb_armcontinue_clicked(); break;
        case 134: _t->on_cb_Revdraw_stateChanged((*reinterpret_cast< std::add_pointer_t<int>>(_a[1]))); break;
        case 135: _t->on_cb_Jogfeed_stateChanged((*reinterpret_cast< std::add_pointer_t<int>>(_a[1]))); break;
        case 136: _t->on_pb_runRound_clicked(); break;
        case 137: _t->on_cb_adjustangle_clicked(); break;
        case 138: _t->on_pb_adj_clicked(); break;
        case 139: _t->on_cb_step_stateChanged((*reinterpret_cast< std::add_pointer_t<int>>(_a[1]))); break;
        case 140: _t->on_pb_test_clicked(); break;
        case 141: _t->on_pb_leftup_clicked(); break;
        case 142: _t->on_pb_up_clicked(); break;
        case 143: _t->on_pb_rgtup_clicked(); break;
        case 144: _t->on_pb_left_clicked(); break;
        case 145: _t->on_pb_pause_clicked(); break;
        case 146: _t->on_pb_right_clicked(); break;
        case 147: _t->on_pb_leftdown_clicked(); break;
        case 148: _t->on_pb_down_clicked(); break;
        case 149: _t->on_pb_rgtdown_clicked(); break;
        case 150: _t->checkRobotSpeed(); break;
        case 151: _t->readVoltageData(); break;
        case 152: _t->readCurrentData(); break;
        case 153: _t->readFeederCurrentData(); break;
        case 154: _t->readFeederSpeedData(); break;
        case 155: _t->saveWeldingParamsToJson(); break;
        case 156: _t->on_pb_savelastImg_clicked(); break;
        case 157: _t->on_pb_roundV_clicked(); break;
        case 158: _t->on_pb_adjFDiff_clicked(); break;
        case 159: _t->on_pb_EHInput_clicked(); break;
        case 160: _t->on_pb_EHRead_clicked(); break;
        case 161: _t->stopServo(); break;
        default: ;
        }
    } else if (_c == QMetaObject::RegisterMethodArgumentMetaType) {
        switch (_id) {
        default: *reinterpret_cast<QMetaType *>(_a[0]) = QMetaType(); break;
        case 0:
            switch (*reinterpret_cast<int*>(_a[1])) {
            default: *reinterpret_cast<QMetaType *>(_a[0]) = QMetaType(); break;
            case 0:
                *reinterpret_cast<QMetaType *>(_a[0]) = QMetaType::fromType< QList<int> >(); break;
            }
            break;
        case 1:
            switch (*reinterpret_cast<int*>(_a[1])) {
            default: *reinterpret_cast<QMetaType *>(_a[0]) = QMetaType(); break;
            case 0:
                *reinterpret_cast<QMetaType *>(_a[0]) = QMetaType::fromType< QList<int> >(); break;
            }
            break;
        case 22:
            switch (*reinterpret_cast<int*>(_a[1])) {
            default: *reinterpret_cast<QMetaType *>(_a[0]) = QMetaType(); break;
            case 0:
                *reinterpret_cast<QMetaType *>(_a[0]) = QMetaType::fromType< QList<quint16> >(); break;
            }
            break;
        case 23:
            switch (*reinterpret_cast<int*>(_a[1])) {
            default: *reinterpret_cast<QMetaType *>(_a[0]) = QMetaType(); break;
            case 0:
                *reinterpret_cast<QMetaType *>(_a[0]) = QMetaType::fromType< QList<quint16> >(); break;
            }
            break;
        case 24:
            switch (*reinterpret_cast<int*>(_a[1])) {
            default: *reinterpret_cast<QMetaType *>(_a[0]) = QMetaType(); break;
            case 0:
                *reinterpret_cast<QMetaType *>(_a[0]) = QMetaType::fromType< QList<quint16> >(); break;
            }
            break;
        case 25:
            switch (*reinterpret_cast<int*>(_a[1])) {
            default: *reinterpret_cast<QMetaType *>(_a[0]) = QMetaType(); break;
            case 0:
                *reinterpret_cast<QMetaType *>(_a[0]) = QMetaType::fromType< QList<quint16> >(); break;
            }
            break;
        }
    } else if (_c == QMetaObject::IndexOfMethod) {
        int *result = reinterpret_cast<int *>(_a[0]);
        {
            using _t = void (MainWindow::*)(const QVector<int> & );
            if (*reinterpret_cast<_t *>(_a[1]) == static_cast<_t>(&MainWindow::signal_write)) {
                *result = 0;
                return;
            }
        }
        {
            using _t = void (MainWindow::*)(const QVector<int> & );
            if (*reinterpret_cast<_t *>(_a[1]) == static_cast<_t>(&MainWindow::signal_trans)) {
                *result = 1;
                return;
            }
        }
        {
            using _t = void (MainWindow::*)(const rm_pose_t & );
            if (*reinterpret_cast<_t *>(_a[1]) == static_cast<_t>(&MainWindow::sendBotDataToClient)) {
                *result = 2;
                return;
            }
        }
        {
            using _t = void (MainWindow::*)(QString , quint16 );
            if (*reinterpret_cast<_t *>(_a[1]) == static_cast<_t>(&MainWindow::connectRobot)) {
                *result = 3;
                return;
            }
        }
        {
            using _t = void (MainWindow::*)();
            if (*reinterpret_cast<_t *>(_a[1]) == static_cast<_t>(&MainWindow::disconnectRobot)) {
                *result = 4;
                return;
            }
        }
        {
            using _t = void (MainWindow::*)();
            if (*reinterpret_cast<_t *>(_a[1]) == static_cast<_t>(&MainWindow::sendTimeron)) {
                *result = 5;
                return;
            }
        }
        {
            using _t = void (MainWindow::*)();
            if (*reinterpret_cast<_t *>(_a[1]) == static_cast<_t>(&MainWindow::sendTimeroff)) {
                *result = 6;
                return;
            }
        }
        {
            using _t = void (MainWindow::*)(int );
            if (*reinterpret_cast<_t *>(_a[1]) == static_cast<_t>(&MainWindow::setVolumn)) {
                *result = 7;
                return;
            }
        }
        {
            using _t = void (MainWindow::*)(int );
            if (*reinterpret_cast<_t *>(_a[1]) == static_cast<_t>(&MainWindow::setMergeRa)) {
                *result = 8;
                return;
            }
        }
        {
            using _t = void (MainWindow::*)(int );
            if (*reinterpret_cast<_t *>(_a[1]) == static_cast<_t>(&MainWindow::setLoop)) {
                *result = 9;
                return;
            }
        }
        {
            using _t = void (MainWindow::*)(float & );
            if (*reinterpret_cast<_t *>(_a[1]) == static_cast<_t>(&MainWindow::accumulated_Angle)) {
                *result = 10;
                return;
            }
        }
        {
            using _t = void (MainWindow::*)();
            if (*reinterpret_cast<_t *>(_a[1]) == static_cast<_t>(&MainWindow::imageRecognitionSucceeded)) {
                *result = 11;
                return;
            }
        }
        {
            using _t = void (MainWindow::*)();
            if (*reinterpret_cast<_t *>(_a[1]) == static_cast<_t>(&MainWindow::stopBatchProcess)) {
                *result = 12;
                return;
            }
        }
        {
            using _t = void (MainWindow::*)(const QString & , float , int , float , float & , float , float );
            if (*reinterpret_cast<_t *>(_a[1]) == static_cast<_t>(&MainWindow::jsonFileExecuted)) {
                *result = 13;
                return;
            }
        }
        {
            using _t = void (MainWindow::*)(const QString & );
            if (*reinterpret_cast<_t *>(_a[1]) == static_cast<_t>(&MainWindow::poseBatchSentComplete)) {
                *result = 14;
                return;
            }
        }
    }
}

const QMetaObject MainWindow::staticMetaObject = { {
    QMetaObject::SuperData::link<QMainWindow::staticMetaObject>(),
    qt_meta_stringdata_MainWindow.offsetsAndSize,
    qt_meta_data_MainWindow,
    qt_static_metacall,
    nullptr,
qt_incomplete_metaTypeArray<qt_meta_stringdata_MainWindow_t
, QtPrivate::TypeAndForceComplete<MainWindow, std::true_type>, QtPrivate::TypeAndForceComplete<void, std::false_type>, QtPrivate::TypeAndForceComplete<const QVector<int> &, std::false_type>, QtPrivate::TypeAndForceComplete<void, std::false_type>, QtPrivate::TypeAndForceComplete<const QVector<int> &, std::false_type>, QtPrivate::TypeAndForceComplete<void, std::false_type>, QtPrivate::TypeAndForceComplete<const rm_pose_t &, std::false_type>, QtPrivate::TypeAndForceComplete<void, std::false_type>, QtPrivate::TypeAndForceComplete<QString, std::false_type>, QtPrivate::TypeAndForceComplete<quint16, std::false_type>, QtPrivate::TypeAndForceComplete<void, std::false_type>, QtPrivate::TypeAndForceComplete<void, std::false_type>, QtPrivate::TypeAndForceComplete<void, std::false_type>, QtPrivate::TypeAndForceComplete<void, std::false_type>, QtPrivate::TypeAndForceComplete<int, std::false_type>, QtPrivate::TypeAndForceComplete<void, std::false_type>, QtPrivate::TypeAndForceComplete<int, std::false_type>, QtPrivate::TypeAndForceComplete<void, std::false_type>, QtPrivate::TypeAndForceComplete<int, std::false_type>, QtPrivate::TypeAndForceComplete<void, std::false_type>, QtPrivate::TypeAndForceComplete<float &, std::false_type>, QtPrivate::TypeAndForceComplete<void, std::false_type>, QtPrivate::TypeAndForceComplete<void, std::false_type>, QtPrivate::TypeAndForceComplete<void, std::false_type>, QtPrivate::TypeAndForceComplete<const QString &, std::false_type>, QtPrivate::TypeAndForceComplete<float, std::false_type>, QtPrivate::TypeAndForceComplete<int, std::false_type>, QtPrivate::TypeAndForceComplete<float, std::false_type>, QtPrivate::TypeAndForceComplete<float &, std::false_type>, QtPrivate::TypeAndForceComplete<float, std::false_type>, QtPrivate::TypeAndForceComplete<float, std::false_type>, QtPrivate::TypeAndForceComplete<void, std::false_type>, QtPrivate::TypeAndForceComplete<const QString &, std::false_type>
, QtPrivate::TypeAndForceComplete<void, std::false_type>, QtPrivate::TypeAndForceComplete<cv::Mat, std::false_type>, QtPrivate::TypeAndForceComplete<void, std::false_type>, QtPrivate::TypeAndForceComplete<void, std::false_type>, QtPrivate::TypeAndForceComplete<void, std::false_type>, QtPrivate::TypeAndForceComplete<void, std::false_type>, QtPrivate::TypeAndForceComplete<const QString &, std::false_type>, QtPrivate::TypeAndForceComplete<float, std::false_type>, QtPrivate::TypeAndForceComplete<float, std::false_type>, QtPrivate::TypeAndForceComplete<float, std::false_type>, QtPrivate::TypeAndForceComplete<void, std::false_type>, QtPrivate::TypeAndForceComplete<bool, std::false_type>, QtPrivate::TypeAndForceComplete<void, std::false_type>, QtPrivate::TypeAndForceComplete<bool, std::false_type>, QtPrivate::TypeAndForceComplete<void, std::false_type>, QtPrivate::TypeAndForceComplete<QVector<quint16>, std::false_type>, QtPrivate::TypeAndForceComplete<void, std::false_type>, QtPrivate::TypeAndForceComplete<QVector<quint16>, std::false_type>, QtPrivate::TypeAndForceComplete<void, std::false_type>, QtPrivate::TypeAndForceComplete<QVector<quint16>, std::false_type>, QtPrivate::TypeAndForceComplete<void, std::false_type>, QtPrivate::TypeAndForceComplete<QVector<quint16>, std::false_type>, QtPrivate::TypeAndForceComplete<void, std::false_type>, QtPrivate::TypeAndForceComplete<void, std::false_type>, QtPrivate::TypeAndForceComplete<void, std::false_type>, QtPrivate::TypeAndForceComplete<bool, std::false_type>, QtPrivate::TypeAndForceComplete<void, std::false_type>, QtPrivate::TypeAndForceComplete<void, std::false_type>, QtPrivate::TypeAndForceComplete<void, std::false_type>, QtPrivate::TypeAndForceComplete<void, std::false_type>, QtPrivate::TypeAndForceComplete<void, std::false_type>, QtPrivate::TypeAndForceComplete<int, std::false_type>, QtPrivate::TypeAndForceComplete<void, std::false_type>, QtPrivate::TypeAndForceComplete<int, std::false_type>, QtPrivate::TypeAndForceComplete<void, std::false_type>, QtPrivate::TypeAndForceComplete<int, std::false_type>, QtPrivate::TypeAndForceComplete<void, std::false_type>, QtPrivate::TypeAndForceComplete<int, std::false_type>, QtPrivate::TypeAndForceComplete<void, std::false_type>, QtPrivate::TypeAndForceComplete<int, std::false_type>, QtPrivate::TypeAndForceComplete<void, std::false_type>, QtPrivate::TypeAndForceComplete<int, std::false_type>, QtPrivate::TypeAndForceComplete<void, std::false_type>, QtPrivate::TypeAndForceComplete<int, std::false_type>, QtPrivate::TypeAndForceComplete<void, std::false_type>, QtPrivate::TypeAndForceComplete<void, std::false_type>, QtPrivate::TypeAndForceComplete<const QModelIndex &, std::false_type>, QtPrivate::TypeAndForceComplete<void, std::false_type>, QtPrivate::TypeAndForceComplete<void, std::false_type>, QtPrivate::TypeAndForceComplete<void, std::false_type>, QtPrivate::TypeAndForceComplete<void, std::false_type>, QtPrivate::TypeAndForceComplete<void, std::false_type>, QtPrivate::TypeAndForceComplete<void, std::false_type>, QtPrivate::TypeAndForceComplete<void, std::false_type>, QtPrivate::TypeAndForceComplete<void, std::false_type>, QtPrivate::TypeAndForceComplete<void, std::false_type>, QtPrivate::TypeAndForceComplete<void, std::false_type>, QtPrivate::TypeAndForceComplete<void, std::false_type>, QtPrivate::TypeAndForceComplete<void, std::false_type>, QtPrivate::TypeAndForceComplete<void, std::false_type>, QtPrivate::TypeAndForceComplete<void, std::false_type>, QtPrivate::TypeAndForceComplete<void, std::false_type>, QtPrivate::TypeAndForceComplete<void, std::false_type>, QtPrivate::TypeAndForceComplete<void, std::false_type>, QtPrivate::TypeAndForceComplete<void, std::false_type>, QtPrivate::TypeAndForceComplete<void, std::false_type>, QtPrivate::TypeAndForceComplete<void, std::false_type>, QtPrivate::TypeAndForceComplete<bool, std::false_type>, QtPrivate::TypeAndForceComplete<void, std::false_type>, QtPrivate::TypeAndForceComplete<void, std::false_type>, QtPrivate::TypeAndForceComplete<void, std::false_type>, QtPrivate::TypeAndForceComplete<int, std::false_type>, QtPrivate::TypeAndForceComplete<void, std::false_type>, QtPrivate::TypeAndForceComplete<int, std::false_type>, QtPrivate::TypeAndForceComplete<void, std::false_type>, QtPrivate::TypeAndForceComplete<const QByteArray &, std::false_type>, QtPrivate::TypeAndForceComplete<void, std::false_type>, QtPrivate::TypeAndForceComplete<void, std::false_type>, QtPrivate::TypeAndForceComplete<void, std::false_type>, QtPrivate::TypeAndForceComplete<void, std::false_type>, QtPrivate::TypeAndForceComplete<void, std::false_type>, QtPrivate::TypeAndForceComplete<void, std::false_type>, QtPrivate::TypeAndForceComplete<void, std::false_type>, QtPrivate::TypeAndForceComplete<void, std::false_type>, QtPrivate::TypeAndForceComplete<void, std::false_type>, QtPrivate::TypeAndForceComplete<void, std::false_type>, QtPrivate::TypeAndForceComplete<void, std::false_type>, QtPrivate::TypeAndForceComplete<void, std::false_type>, QtPrivate::TypeAndForceComplete<void, std::false_type>, QtPrivate::TypeAndForceComplete<void, std::false_type>, QtPrivate::TypeAndForceComplete<void, std::false_type>, QtPrivate::TypeAndForceComplete<int, std::false_type>, QtPrivate::TypeAndForceComplete<void, std::false_type>, QtPrivate::TypeAndForceComplete<int, std::false_type>, QtPrivate::TypeAndForceComplete<void, std::false_type>, QtPrivate::TypeAndForceComplete<void, std::false_type>, QtPrivate::TypeAndForceComplete<void, std::false_type>, QtPrivate::TypeAndForceComplete<void, std::false_type>, QtPrivate::TypeAndForceComplete<void, std::false_type>, QtPrivate::TypeAndForceComplete<void, std::false_type>, QtPrivate::TypeAndForceComplete<void, std::false_type>, QtPrivate::TypeAndForceComplete<void, std::false_type>, QtPrivate::TypeAndForceComplete<void, std::false_type>, QtPrivate::TypeAndForceComplete<void, std::false_type>, QtPrivate::TypeAndForceComplete<void, std::false_type>, QtPrivate::TypeAndForceComplete<void, std::false_type>, QtPrivate::TypeAndForceComplete<void, std::false_type>, QtPrivate::TypeAndForceComplete<void, std::false_type>, QtPrivate::TypeAndForceComplete<void, std::false_type>, QtPrivate::TypeAndForceComplete<void, std::false_type>, QtPrivate::TypeAndForceComplete<void, std::false_type>, QtPrivate::TypeAndForceComplete<int, std::false_type>, QtPrivate::TypeAndForceComplete<void, std::false_type>, QtPrivate::TypeAndForceComplete<void, std::false_type>, QtPrivate::TypeAndForceComplete<int, std::false_type>, QtPrivate::TypeAndForceComplete<void, std::false_type>, QtPrivate::TypeAndForceComplete<int, std::false_type>, QtPrivate::TypeAndForceComplete<void, std::false_type>, QtPrivate::TypeAndForceComplete<int, std::false_type>, QtPrivate::TypeAndForceComplete<void, std::false_type>, QtPrivate::TypeAndForceComplete<int, std::false_type>, QtPrivate::TypeAndForceComplete<void, std::false_type>, QtPrivate::TypeAndForceComplete<int, std::false_type>, QtPrivate::TypeAndForceComplete<void, std::false_type>, QtPrivate::TypeAndForceComplete<int, std::false_type>, QtPrivate::TypeAndForceComplete<void, std::false_type>, QtPrivate::TypeAndForceComplete<int, std::false_type>, QtPrivate::TypeAndForceComplete<void, std::false_type>, QtPrivate::TypeAndForceComplete<int, std::false_type>, QtPrivate::TypeAndForceComplete<void, std::false_type>, QtPrivate::TypeAndForceComplete<int, std::false_type>, QtPrivate::TypeAndForceComplete<void, std::false_type>, QtPrivate::TypeAndForceComplete<int, std::false_type>, QtPrivate::TypeAndForceComplete<void, std::false_type>, QtPrivate::TypeAndForceComplete<int, std::false_type>, QtPrivate::TypeAndForceComplete<void, std::false_type>, QtPrivate::TypeAndForceComplete<int, std::false_type>, QtPrivate::TypeAndForceComplete<void, std::false_type>, QtPrivate::TypeAndForceComplete<int, std::false_type>, QtPrivate::TypeAndForceComplete<void, std::false_type>, QtPrivate::TypeAndForceComplete<int, std::false_type>, QtPrivate::TypeAndForceComplete<void, std::false_type>, QtPrivate::TypeAndForceComplete<void, std::false_type>, QtPrivate::TypeAndForceComplete<void, std::false_type>, QtPrivate::TypeAndForceComplete<void, std::false_type>, QtPrivate::TypeAndForceComplete<int, std::false_type>, QtPrivate::TypeAndForceComplete<void, std::false_type>, QtPrivate::TypeAndForceComplete<void, std::false_type>, QtPrivate::TypeAndForceComplete<void, std::false_type>, QtPrivate::TypeAndForceComplete<void, std::false_type>, QtPrivate::TypeAndForceComplete<void, std::false_type>, QtPrivate::TypeAndForceComplete<void, std::false_type>, QtPrivate::TypeAndForceComplete<void, std::false_type>, QtPrivate::TypeAndForceComplete<int, std::false_type>, QtPrivate::TypeAndForceComplete<void, std::false_type>, QtPrivate::TypeAndForceComplete<void, std::false_type>, QtPrivate::TypeAndForceComplete<void, std::false_type>, QtPrivate::TypeAndForceComplete<void, std::false_type>, QtPrivate::TypeAndForceComplete<void, std::false_type>, QtPrivate::TypeAndForceComplete<void, std::false_type>, QtPrivate::TypeAndForceComplete<void, std::false_type>, QtPrivate::TypeAndForceComplete<int, std::false_type>, QtPrivate::TypeAndForceComplete<void, std::false_type>, QtPrivate::TypeAndForceComplete<int, std::false_type>, QtPrivate::TypeAndForceComplete<void, std::false_type>, QtPrivate::TypeAndForceComplete<void, std::false_type>, QtPrivate::TypeAndForceComplete<void, std::false_type>, QtPrivate::TypeAndForceComplete<void, std::false_type>, QtPrivate::TypeAndForceComplete<int, std::false_type>, QtPrivate::TypeAndForceComplete<void, std::false_type>, QtPrivate::TypeAndForceComplete<void, std::false_type>, QtPrivate::TypeAndForceComplete<void, std::false_type>, QtPrivate::TypeAndForceComplete<void, std::false_type>, QtPrivate::TypeAndForceComplete<void, std::false_type>, QtPrivate::TypeAndForceComplete<void, std::false_type>, QtPrivate::TypeAndForceComplete<void, std::false_type>, QtPrivate::TypeAndForceComplete<void, std::false_type>, QtPrivate::TypeAndForceComplete<void, std::false_type>, QtPrivate::TypeAndForceComplete<void, std::false_type>, QtPrivate::TypeAndForceComplete<void, std::false_type>, QtPrivate::TypeAndForceComplete<void, std::false_type>, QtPrivate::TypeAndForceComplete<void, std::false_type>, QtPrivate::TypeAndForceComplete<void, std::false_type>, QtPrivate::TypeAndForceComplete<void, std::false_type>, QtPrivate::TypeAndForceComplete<void, std::false_type>, QtPrivate::TypeAndForceComplete<void, std::false_type>, QtPrivate::TypeAndForceComplete<void, std::false_type>, QtPrivate::TypeAndForceComplete<void, std::false_type>, QtPrivate::TypeAndForceComplete<void, std::false_type>, QtPrivate::TypeAndForceComplete<void, std::false_type>
, QtPrivate::TypeAndForceComplete<void, std::false_type>

>,
    nullptr
} };


const QMetaObject *MainWindow::metaObject() const
{
    return QObject::d_ptr->metaObject ? QObject::d_ptr->dynamicMetaObject() : &staticMetaObject;
}

void *MainWindow::qt_metacast(const char *_clname)
{
    if (!_clname) return nullptr;
    if (!strcmp(_clname, qt_meta_stringdata_MainWindow.stringdata0))
        return static_cast<void*>(this);
    return QMainWindow::qt_metacast(_clname);
}

int MainWindow::qt_metacall(QMetaObject::Call _c, int _id, void **_a)
{
    _id = QMainWindow::qt_metacall(_c, _id, _a);
    if (_id < 0)
        return _id;
    if (_c == QMetaObject::InvokeMetaMethod) {
        if (_id < 162)
            qt_static_metacall(this, _c, _id, _a);
        _id -= 162;
    } else if (_c == QMetaObject::RegisterMethodArgumentMetaType) {
        if (_id < 162)
            qt_static_metacall(this, _c, _id, _a);
        _id -= 162;
    }
    return _id;
}

// SIGNAL 0
void MainWindow::signal_write(const QVector<int> & _t1)
{
    void *_a[] = { nullptr, const_cast<void*>(reinterpret_cast<const void*>(std::addressof(_t1))) };
    QMetaObject::activate(this, &staticMetaObject, 0, _a);
}

// SIGNAL 1
void MainWindow::signal_trans(const QVector<int> & _t1)
{
    void *_a[] = { nullptr, const_cast<void*>(reinterpret_cast<const void*>(std::addressof(_t1))) };
    QMetaObject::activate(this, &staticMetaObject, 1, _a);
}

// SIGNAL 2
void MainWindow::sendBotDataToClient(const rm_pose_t & _t1)
{
    void *_a[] = { nullptr, const_cast<void*>(reinterpret_cast<const void*>(std::addressof(_t1))) };
    QMetaObject::activate(this, &staticMetaObject, 2, _a);
}

// SIGNAL 3
void MainWindow::connectRobot(QString _t1, quint16 _t2)
{
    void *_a[] = { nullptr, const_cast<void*>(reinterpret_cast<const void*>(std::addressof(_t1))), const_cast<void*>(reinterpret_cast<const void*>(std::addressof(_t2))) };
    QMetaObject::activate(this, &staticMetaObject, 3, _a);
}

// SIGNAL 4
void MainWindow::disconnectRobot()
{
    QMetaObject::activate(this, &staticMetaObject, 4, nullptr);
}

// SIGNAL 5
void MainWindow::sendTimeron()
{
    QMetaObject::activate(this, &staticMetaObject, 5, nullptr);
}

// SIGNAL 6
void MainWindow::sendTimeroff()
{
    QMetaObject::activate(this, &staticMetaObject, 6, nullptr);
}

// SIGNAL 7
void MainWindow::setVolumn(int _t1)
{
    void *_a[] = { nullptr, const_cast<void*>(reinterpret_cast<const void*>(std::addressof(_t1))) };
    QMetaObject::activate(this, &staticMetaObject, 7, _a);
}

// SIGNAL 8
void MainWindow::setMergeRa(int _t1)
{
    void *_a[] = { nullptr, const_cast<void*>(reinterpret_cast<const void*>(std::addressof(_t1))) };
    QMetaObject::activate(this, &staticMetaObject, 8, _a);
}

// SIGNAL 9
void MainWindow::setLoop(int _t1)
{
    void *_a[] = { nullptr, const_cast<void*>(reinterpret_cast<const void*>(std::addressof(_t1))) };
    QMetaObject::activate(this, &staticMetaObject, 9, _a);
}

// SIGNAL 10
void MainWindow::accumulated_Angle(float & _t1)
{
    void *_a[] = { nullptr, const_cast<void*>(reinterpret_cast<const void*>(std::addressof(_t1))) };
    QMetaObject::activate(this, &staticMetaObject, 10, _a);
}

// SIGNAL 11
void MainWindow::imageRecognitionSucceeded()
{
    QMetaObject::activate(this, &staticMetaObject, 11, nullptr);
}

// SIGNAL 12
void MainWindow::stopBatchProcess()
{
    QMetaObject::activate(this, &staticMetaObject, 12, nullptr);
}

// SIGNAL 13
void MainWindow::jsonFileExecuted(const QString & _t1, float _t2, int _t3, float _t4, float & _t5, float _t6, float _t7)
{
    void *_a[] = { nullptr, const_cast<void*>(reinterpret_cast<const void*>(std::addressof(_t1))), const_cast<void*>(reinterpret_cast<const void*>(std::addressof(_t2))), const_cast<void*>(reinterpret_cast<const void*>(std::addressof(_t3))), const_cast<void*>(reinterpret_cast<const void*>(std::addressof(_t4))), const_cast<void*>(reinterpret_cast<const void*>(std::addressof(_t5))), const_cast<void*>(reinterpret_cast<const void*>(std::addressof(_t6))), const_cast<void*>(reinterpret_cast<const void*>(std::addressof(_t7))) };
    QMetaObject::activate(this, &staticMetaObject, 13, _a);
}

// SIGNAL 14
void MainWindow::poseBatchSentComplete(const QString & _t1)
{
    void *_a[] = { nullptr, const_cast<void*>(reinterpret_cast<const void*>(std::addressof(_t1))) };
    QMetaObject::activate(this, &staticMetaObject, 14, _a);
}
QT_WARNING_POP
QT_END_MOC_NAMESPACE

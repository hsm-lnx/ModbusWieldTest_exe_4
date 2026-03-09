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
    const uint offsetsAndSize[392];
    char stringdata0[3887];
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
QT_MOC_LITERAL(393, 29), // "slot_connectionQualityChanged"
QT_MOC_LITERAL(423, 17), // "ConnectionQuality"
QT_MOC_LITERAL(441, 7), // "quality"
QT_MOC_LITERAL(449, 21), // "slot_heartbeatTimeout"
QT_MOC_LITERAL(471, 21), // "slot_reconnectAttempt"
QT_MOC_LITERAL(493, 7), // "attempt"
QT_MOC_LITERAL(501, 11), // "maxAttempts"
QT_MOC_LITERAL(513, 21), // "slot_reconnectSuccess"
QT_MOC_LITERAL(535, 20), // "slot_reconnectFailed"
QT_MOC_LITERAL(556, 17), // "slot_stateChanged"
QT_MOC_LITERAL(574, 4), // "flag"
QT_MOC_LITERAL(579, 19), // "slot_bkstateChanged"
QT_MOC_LITERAL(599, 14), // "slot_readCoils"
QT_MOC_LITERAL(614, 14), // "QList<quint16>"
QT_MOC_LITERAL(629, 8), // "vAllData"
QT_MOC_LITERAL(638, 18), // "slot_readRegisters"
QT_MOC_LITERAL(657, 9), // "valueList"
QT_MOC_LITERAL(667, 15), // "slot_writeCoils"
QT_MOC_LITERAL(683, 14), // "slot_execTrans"
QT_MOC_LITERAL(698, 14), // "onTimerTimeout"
QT_MOC_LITERAL(713, 15), // "onTimerTimeout2"
QT_MOC_LITERAL(729, 21), // "on_pb_connect_clicked"
QT_MOC_LITERAL(751, 23), // "on_pb_unconnect_clicked"
QT_MOC_LITERAL(775, 23), // "on_pb_bkconnect_clicked"
QT_MOC_LITERAL(799, 26), // "on_pb_bkdisconnect_clicked"
QT_MOC_LITERAL(826, 22), // "on_pb_readCoil_clicked"
QT_MOC_LITERAL(849, 23), // "on_pb_writeCoil_clicked"
QT_MOC_LITERAL(873, 27), // "on_pb_writeRegister_clicked"
QT_MOC_LITERAL(901, 26), // "on_pb_readRegister_clicked"
QT_MOC_LITERAL(928, 19), // "on_pb_clear_clicked"
QT_MOC_LITERAL(948, 24), // "on_pb_clearRoute_clicked"
QT_MOC_LITERAL(973, 25), // "on_pb_reverseJson_clicked"
QT_MOC_LITERAL(999, 27), // "on_sb_routeNum_valueChanged"
QT_MOC_LITERAL(1027, 4), // "arg1"
QT_MOC_LITERAL(1032, 24), // "on_pb_selectfile_clicked"
QT_MOC_LITERAL(1057, 21), // "on_cb_id_stateChanged"
QT_MOC_LITERAL(1079, 25), // "on_cb_inputA_stateChanged"
QT_MOC_LITERAL(1105, 22), // "on_cb_SSV_stateChanged"
QT_MOC_LITERAL(1128, 25), // "on_cb_inputV_stateChanged"
QT_MOC_LITERAL(1154, 24), // "on_cb_corrV_stateChanged"
QT_MOC_LITERAL(1179, 23), // "on_cb_func_stateChanged"
QT_MOC_LITERAL(1203, 23), // "on_cb_mode_stateChanged"
QT_MOC_LITERAL(1227, 20), // "on_pb_insert_clicked"
QT_MOC_LITERAL(1248, 20), // "on_tableView_pressed"
QT_MOC_LITERAL(1269, 11), // "QModelIndex"
QT_MOC_LITERAL(1281, 5), // "index"
QT_MOC_LITERAL(1287, 20), // "on_pb_delete_clicked"
QT_MOC_LITERAL(1308, 20), // "on_pb_update_clicked"
QT_MOC_LITERAL(1329, 20), // "on_pb_select_clicked"
QT_MOC_LITERAL(1350, 19), // "on_seamDataReceived"
QT_MOC_LITERAL(1370, 25), // "on_stopSendButton_clicked"
QT_MOC_LITERAL(1396, 25), // "on_pb_co_armlaser_clicked"
QT_MOC_LITERAL(1422, 26), // "on_pb_dis_armlaser_clicked"
QT_MOC_LITERAL(1449, 24), // "on_pb_laseronoff_clicked"
QT_MOC_LITERAL(1474, 19), // "on_pb_laser_clicked"
QT_MOC_LITERAL(1494, 26), // "on_pb_clrRobotsend_clicked"
QT_MOC_LITERAL(1521, 26), // "on_pb_clearlstrans_clicked"
QT_MOC_LITERAL(1548, 23), // "on_pb_clearFlag_clicked"
QT_MOC_LITERAL(1572, 21), // "on_pb_armstop_clicked"
QT_MOC_LITERAL(1594, 22), // "on_pb_armpause_clicked"
QT_MOC_LITERAL(1617, 25), // "on_pb_armcontinue_clicked"
QT_MOC_LITERAL(1643, 22), // "on_sb_job_valueChanged"
QT_MOC_LITERAL(1666, 15), // "checkRobotSpeed"
QT_MOC_LITERAL(1682, 30), // "slot_armHeartbeatStatusChanged"
QT_MOC_LITERAL(1713, 6), // "status"
QT_MOC_LITERAL(1720, 32), // "slot_armConnectionQualityChanged"
QT_MOC_LITERAL(1753, 24), // "slot_armHeartbeatTimeout"
QT_MOC_LITERAL(1778, 24), // "slot_armReconnectAttempt"
QT_MOC_LITERAL(1803, 24), // "slot_armReconnectSuccess"
QT_MOC_LITERAL(1828, 23), // "slot_armReconnectFailed"
QT_MOC_LITERAL(1852, 17), // "batchRunJsonFiles"
QT_MOC_LITERAL(1870, 18), // "batchRunJsonFiles2"
QT_MOC_LITERAL(1889, 15), // "executeJsonFile"
QT_MOC_LITERAL(1905, 9), // "currangle"
QT_MOC_LITERAL(1915, 23), // "on_pb_saveRoute_clicked"
QT_MOC_LITERAL(1939, 17), // "on_pb_run_clicked"
QT_MOC_LITERAL(1957, 21), // "on_pb_runCtrl_clicked"
QT_MOC_LITERAL(1979, 21), // "on_pb_getwave_clicked"
QT_MOC_LITERAL(2001, 21), // "on_pb_stoprun_clicked"
QT_MOC_LITERAL(2023, 20), // "on_pb_reCall_clicked"
QT_MOC_LITERAL(2044, 27), // "on_pb_getcurrentpos_clicked"
QT_MOC_LITERAL(2072, 22), // "on_pb_runRound_clicked"
QT_MOC_LITERAL(2095, 28), // "on_pb_delCurrentPose_clicked"
QT_MOC_LITERAL(2124, 18), // "on_pb_seek_clicked"
QT_MOC_LITERAL(2143, 25), // "on_cb_adjustangle_clicked"
QT_MOC_LITERAL(2169, 17), // "on_pb_adj_clicked"
QT_MOC_LITERAL(2187, 23), // "on_cb_step_stateChanged"
QT_MOC_LITERAL(2211, 18), // "on_pb_test_clicked"
QT_MOC_LITERAL(2230, 20), // "on_pb_leftup_clicked"
QT_MOC_LITERAL(2251, 16), // "on_pb_up_clicked"
QT_MOC_LITERAL(2268, 19), // "on_pb_rgtup_clicked"
QT_MOC_LITERAL(2288, 18), // "on_pb_left_clicked"
QT_MOC_LITERAL(2307, 19), // "on_pb_pause_clicked"
QT_MOC_LITERAL(2327, 19), // "on_pb_right_clicked"
QT_MOC_LITERAL(2347, 22), // "on_pb_leftdown_clicked"
QT_MOC_LITERAL(2370, 18), // "on_pb_down_clicked"
QT_MOC_LITERAL(2389, 21), // "on_pb_rgtdown_clicked"
QT_MOC_LITERAL(2411, 28), // "on_btn_start_get_img_clicked"
QT_MOC_LITERAL(2440, 21), // "on_pb_ptworld_clicked"
QT_MOC_LITERAL(2462, 13), // "straightImage"
QT_MOC_LITERAL(2476, 10), // "roundImage"
QT_MOC_LITERAL(2487, 20), // "on_pb_FROSAC_clicked"
QT_MOC_LITERAL(2508, 21), // "on_pb_loadpix_clicked"
QT_MOC_LITERAL(2530, 22), // "on_pb_deletpix_clicked"
QT_MOC_LITERAL(2553, 21), // "on_pb_prevpix_clicked"
QT_MOC_LITERAL(2575, 21), // "on_pb_nextpix_clicked"
QT_MOC_LITERAL(2597, 19), // "on_pb_erase_clicked"
QT_MOC_LITERAL(2617, 25), // "on_pb_savelastImg_clicked"
QT_MOC_LITERAL(2643, 22), // "on_pb_update_2_clicked"
QT_MOC_LITERAL(2666, 22), // "on_pb_FROSAC_2_clicked"
QT_MOC_LITERAL(2689, 19), // "on_rb_uniAC_clicked"
QT_MOC_LITERAL(2709, 20), // "on_rb_uniIPS_clicked"
QT_MOC_LITERAL(2730, 17), // "on_rb_job_clicked"
QT_MOC_LITERAL(2748, 19), // "on_rb_nctrl_clicked"
QT_MOC_LITERAL(2768, 19), // "on_rb_sctrl_clicked"
QT_MOC_LITERAL(2788, 18), // "on_pb_Call_clicked"
QT_MOC_LITERAL(2807, 18), // "on_pb_save_clicked"
QT_MOC_LITERAL(2826, 21), // "on_rb_ACunify_clicked"
QT_MOC_LITERAL(2848, 22), // "on_rb_Ipsunify_clicked"
QT_MOC_LITERAL(2871, 17), // "on_rb_JOB_clicked"
QT_MOC_LITERAL(2889, 22), // "on_rb_Nearctrl_clicked"
QT_MOC_LITERAL(2912, 21), // "on_rb_Sepctrl_clicked"
QT_MOC_LITERAL(2934, 21), // "on_pb_execute_clicked"
QT_MOC_LITERAL(2956, 19), // "on_pb_reset_clicked"
QT_MOC_LITERAL(2976, 18), // "on_pb_stop_clicked"
QT_MOC_LITERAL(2995, 25), // "on_cb_servov_stateChanged"
QT_MOC_LITERAL(3021, 27), // "on_cb_servoang_stateChanged"
QT_MOC_LITERAL(3049, 27), // "on_cb_Gascheck_stateChanged"
QT_MOC_LITERAL(3077, 26), // "on_cb_Revdraw_stateChanged"
QT_MOC_LITERAL(3104, 26), // "on_cb_Jogfeed_stateChanged"
QT_MOC_LITERAL(3131, 23), // "on_pb_execute_2_clicked"
QT_MOC_LITERAL(3155, 20), // "on_pb_stop_2_clicked"
QT_MOC_LITERAL(3176, 25), // "on_cb_robotV_stateChanged"
QT_MOC_LITERAL(3202, 28), // "on_cb_wieldtype_stateChanged"
QT_MOC_LITERAL(3231, 29), // "on_cb_wieldlevel_stateChanged"
QT_MOC_LITERAL(3261, 28), // "on_cb_wieldline_stateChanged"
QT_MOC_LITERAL(3290, 25), // "on_cb_result_stateChanged"
QT_MOC_LITERAL(3316, 20), // "on_pb_roundV_clicked"
QT_MOC_LITERAL(3337, 22), // "on_pb_adjFDiff_clicked"
QT_MOC_LITERAL(3360, 21), // "on_pb_EHInput_clicked"
QT_MOC_LITERAL(3382, 20), // "on_pb_EHRead_clicked"
QT_MOC_LITERAL(3403, 15), // "readVoltageData"
QT_MOC_LITERAL(3419, 15), // "readCurrentData"
QT_MOC_LITERAL(3435, 21), // "readFeederCurrentData"
QT_MOC_LITERAL(3457, 19), // "readFeederSpeedData"
QT_MOC_LITERAL(3477, 23), // "saveWeldingParamsToJson"
QT_MOC_LITERAL(3501, 22), // "onCheckBoxStateChanged"
QT_MOC_LITERAL(3524, 5), // "state"
QT_MOC_LITERAL(3530, 23), // "onCheckBoxStateChanged2"
QT_MOC_LITERAL(3554, 23), // "onCheckBoxStateChanged3"
QT_MOC_LITERAL(3578, 23), // "onCheckBoxStateChanged4"
QT_MOC_LITERAL(3602, 23), // "onCheckBoxStateChanged5"
QT_MOC_LITERAL(3626, 23), // "onCheckBoxStateChanged6"
QT_MOC_LITERAL(3650, 23), // "onCheckBoxStateChanged7"
QT_MOC_LITERAL(3674, 23), // "onCheckBoxStateChanged8"
QT_MOC_LITERAL(3698, 23), // "onCheckBoxStateChanged9"
QT_MOC_LITERAL(3722, 24), // "onCheckBoxStateChanged10"
QT_MOC_LITERAL(3747, 21), // "on_pb_bkstart_clicked"
QT_MOC_LITERAL(3769, 20), // "on_pb_bkstop_clicked"
QT_MOC_LITERAL(3790, 26), // "on_pb_servoReverse_clicked"
QT_MOC_LITERAL(3817, 11), // "updateAngle"
QT_MOC_LITERAL(3829, 25), // "on_pb_setInsAngle_clicked"
QT_MOC_LITERAL(3855, 21), // "on_pb_clearBk_clicked"
QT_MOC_LITERAL(3877, 9) // "stopServo"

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
    "slot_connectionQualityChanged\0"
    "ConnectionQuality\0quality\0"
    "slot_heartbeatTimeout\0slot_reconnectAttempt\0"
    "attempt\0maxAttempts\0slot_reconnectSuccess\0"
    "slot_reconnectFailed\0slot_stateChanged\0"
    "flag\0slot_bkstateChanged\0slot_readCoils\0"
    "QList<quint16>\0vAllData\0slot_readRegisters\0"
    "valueList\0slot_writeCoils\0slot_execTrans\0"
    "onTimerTimeout\0onTimerTimeout2\0"
    "on_pb_connect_clicked\0on_pb_unconnect_clicked\0"
    "on_pb_bkconnect_clicked\0"
    "on_pb_bkdisconnect_clicked\0"
    "on_pb_readCoil_clicked\0on_pb_writeCoil_clicked\0"
    "on_pb_writeRegister_clicked\0"
    "on_pb_readRegister_clicked\0"
    "on_pb_clear_clicked\0on_pb_clearRoute_clicked\0"
    "on_pb_reverseJson_clicked\0"
    "on_sb_routeNum_valueChanged\0arg1\0"
    "on_pb_selectfile_clicked\0on_cb_id_stateChanged\0"
    "on_cb_inputA_stateChanged\0"
    "on_cb_SSV_stateChanged\0on_cb_inputV_stateChanged\0"
    "on_cb_corrV_stateChanged\0"
    "on_cb_func_stateChanged\0on_cb_mode_stateChanged\0"
    "on_pb_insert_clicked\0on_tableView_pressed\0"
    "QModelIndex\0index\0on_pb_delete_clicked\0"
    "on_pb_update_clicked\0on_pb_select_clicked\0"
    "on_seamDataReceived\0on_stopSendButton_clicked\0"
    "on_pb_co_armlaser_clicked\0"
    "on_pb_dis_armlaser_clicked\0"
    "on_pb_laseronoff_clicked\0on_pb_laser_clicked\0"
    "on_pb_clrRobotsend_clicked\0"
    "on_pb_clearlstrans_clicked\0"
    "on_pb_clearFlag_clicked\0on_pb_armstop_clicked\0"
    "on_pb_armpause_clicked\0on_pb_armcontinue_clicked\0"
    "on_sb_job_valueChanged\0checkRobotSpeed\0"
    "slot_armHeartbeatStatusChanged\0status\0"
    "slot_armConnectionQualityChanged\0"
    "slot_armHeartbeatTimeout\0"
    "slot_armReconnectAttempt\0"
    "slot_armReconnectSuccess\0"
    "slot_armReconnectFailed\0batchRunJsonFiles\0"
    "batchRunJsonFiles2\0executeJsonFile\0"
    "currangle\0on_pb_saveRoute_clicked\0"
    "on_pb_run_clicked\0on_pb_runCtrl_clicked\0"
    "on_pb_getwave_clicked\0on_pb_stoprun_clicked\0"
    "on_pb_reCall_clicked\0on_pb_getcurrentpos_clicked\0"
    "on_pb_runRound_clicked\0"
    "on_pb_delCurrentPose_clicked\0"
    "on_pb_seek_clicked\0on_cb_adjustangle_clicked\0"
    "on_pb_adj_clicked\0on_cb_step_stateChanged\0"
    "on_pb_test_clicked\0on_pb_leftup_clicked\0"
    "on_pb_up_clicked\0on_pb_rgtup_clicked\0"
    "on_pb_left_clicked\0on_pb_pause_clicked\0"
    "on_pb_right_clicked\0on_pb_leftdown_clicked\0"
    "on_pb_down_clicked\0on_pb_rgtdown_clicked\0"
    "on_btn_start_get_img_clicked\0"
    "on_pb_ptworld_clicked\0straightImage\0"
    "roundImage\0on_pb_FROSAC_clicked\0"
    "on_pb_loadpix_clicked\0on_pb_deletpix_clicked\0"
    "on_pb_prevpix_clicked\0on_pb_nextpix_clicked\0"
    "on_pb_erase_clicked\0on_pb_savelastImg_clicked\0"
    "on_pb_update_2_clicked\0on_pb_FROSAC_2_clicked\0"
    "on_rb_uniAC_clicked\0on_rb_uniIPS_clicked\0"
    "on_rb_job_clicked\0on_rb_nctrl_clicked\0"
    "on_rb_sctrl_clicked\0on_pb_Call_clicked\0"
    "on_pb_save_clicked\0on_rb_ACunify_clicked\0"
    "on_rb_Ipsunify_clicked\0on_rb_JOB_clicked\0"
    "on_rb_Nearctrl_clicked\0on_rb_Sepctrl_clicked\0"
    "on_pb_execute_clicked\0on_pb_reset_clicked\0"
    "on_pb_stop_clicked\0on_cb_servov_stateChanged\0"
    "on_cb_servoang_stateChanged\0"
    "on_cb_Gascheck_stateChanged\0"
    "on_cb_Revdraw_stateChanged\0"
    "on_cb_Jogfeed_stateChanged\0"
    "on_pb_execute_2_clicked\0on_pb_stop_2_clicked\0"
    "on_cb_robotV_stateChanged\0"
    "on_cb_wieldtype_stateChanged\0"
    "on_cb_wieldlevel_stateChanged\0"
    "on_cb_wieldline_stateChanged\0"
    "on_cb_result_stateChanged\0"
    "on_pb_roundV_clicked\0on_pb_adjFDiff_clicked\0"
    "on_pb_EHInput_clicked\0on_pb_EHRead_clicked\0"
    "readVoltageData\0readCurrentData\0"
    "readFeederCurrentData\0readFeederSpeedData\0"
    "saveWeldingParamsToJson\0onCheckBoxStateChanged\0"
    "state\0onCheckBoxStateChanged2\0"
    "onCheckBoxStateChanged3\0onCheckBoxStateChanged4\0"
    "onCheckBoxStateChanged5\0onCheckBoxStateChanged6\0"
    "onCheckBoxStateChanged7\0onCheckBoxStateChanged8\0"
    "onCheckBoxStateChanged9\0"
    "onCheckBoxStateChanged10\0on_pb_bkstart_clicked\0"
    "on_pb_bkstop_clicked\0on_pb_servoReverse_clicked\0"
    "updateAngle\0on_pb_setInsAngle_clicked\0"
    "on_pb_clearBk_clicked\0stopServo"
};
#undef QT_MOC_LITERAL

static const uint qt_meta_data_MainWindow[] = {

 // content:
      10,       // revision
       0,       // classname
       0,    0, // classinfo
     167,   14, // methods
       0,    0, // properties
       0,    0, // enums/sets
       0,    0, // constructors
       0,       // flags
      15,       // signalCount

 // signals: name, argc, parameters, tag, flags, initial metatype offsets
       1,    1, 1016,    2, 0x06,    1 /* Public */,
       4,    1, 1019,    2, 0x06,    3 /* Public */,
       5,    1, 1022,    2, 0x06,    5 /* Public */,
       8,    2, 1025,    2, 0x06,    7 /* Public */,
       9,    0, 1030,    2, 0x06,   10 /* Public */,
      10,    0, 1031,    2, 0x06,   11 /* Public */,
      11,    0, 1032,    2, 0x06,   12 /* Public */,
      12,    1, 1033,    2, 0x06,   13 /* Public */,
      13,    1, 1036,    2, 0x06,   15 /* Public */,
      14,    1, 1039,    2, 0x06,   17 /* Public */,
      15,    1, 1042,    2, 0x06,   19 /* Public */,
      17,    0, 1045,    2, 0x06,   21 /* Public */,
      18,    0, 1046,    2, 0x06,   22 /* Public */,
      19,    7, 1047,    2, 0x06,   23 /* Public */,
      27,    1, 1062,    2, 0x06,   31 /* Public */,

 // slots: name, argc, parameters, tag, flags, initial metatype offsets
      28,    1, 1065,    2, 0x0a,   33 /* Public */,
      31,    0, 1068,    2, 0x0a,   35 /* Public */,
      32,    1, 1069,    2, 0x08,   36 /* Private */,
      35,    0, 1072,    2, 0x08,   38 /* Private */,
      36,    2, 1073,    2, 0x08,   39 /* Private */,
      39,    0, 1078,    2, 0x08,   42 /* Private */,
      40,    0, 1079,    2, 0x08,   43 /* Private */,
      41,    1, 1080,    2, 0x08,   44 /* Private */,
      43,    1, 1083,    2, 0x08,   46 /* Private */,
      44,    1, 1086,    2, 0x08,   48 /* Private */,
      47,    1, 1089,    2, 0x08,   50 /* Private */,
      49,    1, 1092,    2, 0x08,   52 /* Private */,
      50,    1, 1095,    2, 0x08,   54 /* Private */,
      51,    0, 1098,    2, 0x08,   56 /* Private */,
      52,    0, 1099,    2, 0x08,   57 /* Private */,
      53,    0, 1100,    2, 0x08,   58 /* Private */,
      54,    0, 1101,    2, 0x08,   59 /* Private */,
      55,    0, 1102,    2, 0x08,   60 /* Private */,
      56,    0, 1103,    2, 0x08,   61 /* Private */,
      57,    0, 1104,    2, 0x08,   62 /* Private */,
      58,    0, 1105,    2, 0x08,   63 /* Private */,
      59,    0, 1106,    2, 0x08,   64 /* Private */,
      60,    0, 1107,    2, 0x08,   65 /* Private */,
      61,    0, 1108,    2, 0x08,   66 /* Private */,
      62,    0, 1109,    2, 0x08,   67 /* Private */,
      63,    0, 1110,    2, 0x08,   68 /* Private */,
      64,    1, 1111,    2, 0x08,   69 /* Private */,
      66,    0, 1114,    2, 0x08,   71 /* Private */,
      67,    1, 1115,    2, 0x08,   72 /* Private */,
      68,    1, 1118,    2, 0x08,   74 /* Private */,
      69,    1, 1121,    2, 0x08,   76 /* Private */,
      70,    1, 1124,    2, 0x08,   78 /* Private */,
      71,    1, 1127,    2, 0x08,   80 /* Private */,
      72,    1, 1130,    2, 0x08,   82 /* Private */,
      73,    1, 1133,    2, 0x08,   84 /* Private */,
      74,    0, 1136,    2, 0x08,   86 /* Private */,
      75,    1, 1137,    2, 0x08,   87 /* Private */,
      78,    0, 1140,    2, 0x08,   89 /* Private */,
      79,    0, 1141,    2, 0x08,   90 /* Private */,
      80,    0, 1142,    2, 0x08,   91 /* Private */,
      81,    1, 1143,    2, 0x08,   92 /* Private */,
      82,    0, 1146,    2, 0x08,   94 /* Private */,
      83,    0, 1147,    2, 0x08,   95 /* Private */,
      84,    0, 1148,    2, 0x08,   96 /* Private */,
      85,    0, 1149,    2, 0x08,   97 /* Private */,
      86,    0, 1150,    2, 0x08,   98 /* Private */,
      87,    0, 1151,    2, 0x08,   99 /* Private */,
      88,    0, 1152,    2, 0x08,  100 /* Private */,
      89,    0, 1153,    2, 0x08,  101 /* Private */,
      90,    0, 1154,    2, 0x08,  102 /* Private */,
      91,    0, 1155,    2, 0x08,  103 /* Private */,
      92,    0, 1156,    2, 0x08,  104 /* Private */,
      93,    1, 1157,    2, 0x08,  105 /* Private */,
      94,    0, 1160,    2, 0x08,  107 /* Private */,
      95,    1, 1161,    2, 0x08,  108 /* Private */,
      97,    1, 1164,    2, 0x08,  110 /* Private */,
      98,    0, 1167,    2, 0x08,  112 /* Private */,
      99,    2, 1168,    2, 0x08,  113 /* Private */,
     100,    0, 1173,    2, 0x08,  116 /* Private */,
     101,    0, 1174,    2, 0x08,  117 /* Private */,
     102,    0, 1175,    2, 0x08,  118 /* Private */,
     103,    0, 1176,    2, 0x08,  119 /* Private */,
     104,    4, 1177,    2, 0x08,  120 /* Private */,
     106,    0, 1186,    2, 0x08,  125 /* Private */,
     107,    0, 1187,    2, 0x08,  126 /* Private */,
     108,    0, 1188,    2, 0x08,  127 /* Private */,
     109,    0, 1189,    2, 0x08,  128 /* Private */,
     110,    0, 1190,    2, 0x08,  129 /* Private */,
     111,    0, 1191,    2, 0x08,  130 /* Private */,
     112,    0, 1192,    2, 0x08,  131 /* Private */,
     113,    0, 1193,    2, 0x08,  132 /* Private */,
     114,    0, 1194,    2, 0x08,  133 /* Private */,
     115,    0, 1195,    2, 0x08,  134 /* Private */,
     116,    0, 1196,    2, 0x08,  135 /* Private */,
     117,    0, 1197,    2, 0x08,  136 /* Private */,
     118,    1, 1198,    2, 0x08,  137 /* Private */,
     119,    0, 1201,    2, 0x08,  139 /* Private */,
     120,    0, 1202,    2, 0x08,  140 /* Private */,
     121,    0, 1203,    2, 0x08,  141 /* Private */,
     122,    0, 1204,    2, 0x08,  142 /* Private */,
     123,    0, 1205,    2, 0x08,  143 /* Private */,
     124,    0, 1206,    2, 0x08,  144 /* Private */,
     125,    0, 1207,    2, 0x08,  145 /* Private */,
     126,    0, 1208,    2, 0x08,  146 /* Private */,
     127,    0, 1209,    2, 0x08,  147 /* Private */,
     128,    0, 1210,    2, 0x08,  148 /* Private */,
     129,    0, 1211,    2, 0x08,  149 /* Private */,
     130,    0, 1212,    2, 0x08,  150 /* Private */,
     131,    0, 1213,    2, 0x08,  151 /* Private */,
     132,    0, 1214,    2, 0x08,  152 /* Private */,
     133,    0, 1215,    2, 0x08,  153 /* Private */,
     134,    0, 1216,    2, 0x08,  154 /* Private */,
     135,    0, 1217,    2, 0x08,  155 /* Private */,
     136,    0, 1218,    2, 0x08,  156 /* Private */,
     137,    0, 1219,    2, 0x08,  157 /* Private */,
     138,    0, 1220,    2, 0x08,  158 /* Private */,
     139,    0, 1221,    2, 0x08,  159 /* Private */,
     140,    0, 1222,    2, 0x08,  160 /* Private */,
     141,    0, 1223,    2, 0x08,  161 /* Private */,
     142,    0, 1224,    2, 0x08,  162 /* Private */,
     143,    0, 1225,    2, 0x08,  163 /* Private */,
     144,    0, 1226,    2, 0x08,  164 /* Private */,
     145,    0, 1227,    2, 0x08,  165 /* Private */,
     146,    0, 1228,    2, 0x08,  166 /* Private */,
     147,    0, 1229,    2, 0x08,  167 /* Private */,
     148,    0, 1230,    2, 0x08,  168 /* Private */,
     149,    0, 1231,    2, 0x08,  169 /* Private */,
     150,    0, 1232,    2, 0x08,  170 /* Private */,
     151,    0, 1233,    2, 0x08,  171 /* Private */,
     152,    0, 1234,    2, 0x08,  172 /* Private */,
     153,    0, 1235,    2, 0x08,  173 /* Private */,
     154,    0, 1236,    2, 0x08,  174 /* Private */,
     155,    0, 1237,    2, 0x08,  175 /* Private */,
     156,    0, 1238,    2, 0x08,  176 /* Private */,
     157,    1, 1239,    2, 0x08,  177 /* Private */,
     158,    1, 1242,    2, 0x08,  179 /* Private */,
     159,    1, 1245,    2, 0x08,  181 /* Private */,
     160,    1, 1248,    2, 0x08,  183 /* Private */,
     161,    1, 1251,    2, 0x08,  185 /* Private */,
     162,    0, 1254,    2, 0x08,  187 /* Private */,
     163,    0, 1255,    2, 0x08,  188 /* Private */,
     164,    1, 1256,    2, 0x08,  189 /* Private */,
     165,    1, 1259,    2, 0x08,  191 /* Private */,
     166,    1, 1262,    2, 0x08,  193 /* Private */,
     167,    1, 1265,    2, 0x08,  195 /* Private */,
     168,    1, 1268,    2, 0x08,  197 /* Private */,
     169,    0, 1271,    2, 0x08,  199 /* Private */,
     170,    0, 1272,    2, 0x08,  200 /* Private */,
     171,    0, 1273,    2, 0x08,  201 /* Private */,
     172,    0, 1274,    2, 0x08,  202 /* Private */,
     173,    0, 1275,    2, 0x08,  203 /* Private */,
     174,    0, 1276,    2, 0x08,  204 /* Private */,
     175,    0, 1277,    2, 0x08,  205 /* Private */,
     176,    0, 1278,    2, 0x08,  206 /* Private */,
     177,    0, 1279,    2, 0x08,  207 /* Private */,
     178,    1, 1280,    2, 0x08,  208 /* Private */,
     180,    1, 1283,    2, 0x08,  210 /* Private */,
     181,    1, 1286,    2, 0x08,  212 /* Private */,
     182,    1, 1289,    2, 0x08,  214 /* Private */,
     183,    1, 1292,    2, 0x08,  216 /* Private */,
     184,    1, 1295,    2, 0x08,  218 /* Private */,
     185,    1, 1298,    2, 0x08,  220 /* Private */,
     186,    1, 1301,    2, 0x08,  222 /* Private */,
     187,    1, 1304,    2, 0x08,  224 /* Private */,
     188,    1, 1307,    2, 0x08,  226 /* Private */,
     189,    0, 1310,    2, 0x08,  228 /* Private */,
     190,    0, 1311,    2, 0x08,  229 /* Private */,
     191,    0, 1312,    2, 0x08,  230 /* Private */,
     192,    0, 1313,    2, 0x08,  231 /* Private */,
     193,    0, 1314,    2, 0x08,  232 /* Private */,
     194,    0, 1315,    2, 0x08,  233 /* Private */,

 // methods: name, argc, parameters, tag, flags, initial metatype offsets
     195,    0, 1316,    2, 0x00,  234 /* Private */,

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
    QMetaType::Void, 0x80000000 | 33,   34,
    QMetaType::Void,
    QMetaType::Void, QMetaType::Int, QMetaType::Int,   37,   38,
    QMetaType::Void,
    QMetaType::Void,
    QMetaType::Void, QMetaType::Bool,   42,
    QMetaType::Void, QMetaType::Bool,   42,
    QMetaType::Void, 0x80000000 | 45,   46,
    QMetaType::Void, 0x80000000 | 45,   48,
    QMetaType::Void, 0x80000000 | 45,    2,
    QMetaType::Void, 0x80000000 | 45,    2,
    QMetaType::Void,
    QMetaType::Void,
    QMetaType::Bool,
    QMetaType::Void,
    QMetaType::Bool,
    QMetaType::Void,
    QMetaType::Void,
    QMetaType::Void,
    QMetaType::Void,
    QMetaType::Void,
    QMetaType::Void,
    QMetaType::Void,
    QMetaType::Void,
    QMetaType::Void, QMetaType::Int,   65,
    QMetaType::Void,
    QMetaType::Void, QMetaType::Int,   65,
    QMetaType::Void, QMetaType::Int,   65,
    QMetaType::Void, QMetaType::Int,   65,
    QMetaType::Void, QMetaType::Int,   65,
    QMetaType::Void, QMetaType::Int,   65,
    QMetaType::Void, QMetaType::Int,   65,
    QMetaType::Void, QMetaType::Int,   65,
    QMetaType::Void,
    QMetaType::Void, 0x80000000 | 76,   77,
    QMetaType::Void,
    QMetaType::Void,
    QMetaType::Void,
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
    QMetaType::Void, QMetaType::Int,   65,
    QMetaType::Void,
    QMetaType::Void, QMetaType::Bool,   96,
    QMetaType::Void, QMetaType::Int,   34,
    QMetaType::Void,
    QMetaType::Void, QMetaType::Int, QMetaType::Int,   37,   38,
    QMetaType::Void,
    QMetaType::Void,
    QMetaType::Void,
    QMetaType::Void,
    QMetaType::Void, QMetaType::QString, QMetaType::Float, QMetaType::Float, QMetaType::Float,   20,   21,   23,  105,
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
    QMetaType::Void, QMetaType::Int,   65,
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
    QMetaType::Void, QMetaType::Int,   65,
    QMetaType::Void, QMetaType::Int,   65,
    QMetaType::Void, QMetaType::Int,   65,
    QMetaType::Void, QMetaType::Int,   65,
    QMetaType::Void, QMetaType::Int,   65,
    QMetaType::Void,
    QMetaType::Void,
    QMetaType::Void, QMetaType::Int,   65,
    QMetaType::Void, QMetaType::Int,   65,
    QMetaType::Void, QMetaType::Int,   65,
    QMetaType::Void, QMetaType::Int,   65,
    QMetaType::Void, QMetaType::Int,   65,
    QMetaType::Void,
    QMetaType::Void,
    QMetaType::Void,
    QMetaType::Void,
    QMetaType::Void,
    QMetaType::Void,
    QMetaType::Void,
    QMetaType::Void,
    QMetaType::Void,
    QMetaType::Void, QMetaType::Int,  179,
    QMetaType::Void, QMetaType::Int,  179,
    QMetaType::Void, QMetaType::Int,  179,
    QMetaType::Void, QMetaType::Int,  179,
    QMetaType::Void, QMetaType::Int,  179,
    QMetaType::Void, QMetaType::Int,  179,
    QMetaType::Void, QMetaType::Int,  179,
    QMetaType::Void, QMetaType::Int,  179,
    QMetaType::Void, QMetaType::Int,  179,
    QMetaType::Void, QMetaType::Int,  179,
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
        case 17: _t->slot_connectionQualityChanged((*reinterpret_cast< std::add_pointer_t<ConnectionQuality>>(_a[1]))); break;
        case 18: _t->slot_heartbeatTimeout(); break;
        case 19: _t->slot_reconnectAttempt((*reinterpret_cast< std::add_pointer_t<int>>(_a[1])),(*reinterpret_cast< std::add_pointer_t<int>>(_a[2]))); break;
        case 20: _t->slot_reconnectSuccess(); break;
        case 21: _t->slot_reconnectFailed(); break;
        case 22: _t->slot_stateChanged((*reinterpret_cast< std::add_pointer_t<bool>>(_a[1]))); break;
        case 23: _t->slot_bkstateChanged((*reinterpret_cast< std::add_pointer_t<bool>>(_a[1]))); break;
        case 24: _t->slot_readCoils((*reinterpret_cast< std::add_pointer_t<QList<quint16>>>(_a[1]))); break;
        case 25: _t->slot_readRegisters((*reinterpret_cast< std::add_pointer_t<QList<quint16>>>(_a[1]))); break;
        case 26: _t->slot_writeCoils((*reinterpret_cast< std::add_pointer_t<QList<quint16>>>(_a[1]))); break;
        case 27: _t->slot_execTrans((*reinterpret_cast< std::add_pointer_t<QList<quint16>>>(_a[1]))); break;
        case 28: _t->onTimerTimeout(); break;
        case 29: _t->onTimerTimeout2(); break;
        case 30: { bool _r = _t->on_pb_connect_clicked();
            if (_a[0]) *reinterpret_cast< bool*>(_a[0]) = std::move(_r); }  break;
        case 31: _t->on_pb_unconnect_clicked(); break;
        case 32: { bool _r = _t->on_pb_bkconnect_clicked();
            if (_a[0]) *reinterpret_cast< bool*>(_a[0]) = std::move(_r); }  break;
        case 33: _t->on_pb_bkdisconnect_clicked(); break;
        case 34: _t->on_pb_readCoil_clicked(); break;
        case 35: _t->on_pb_writeCoil_clicked(); break;
        case 36: _t->on_pb_writeRegister_clicked(); break;
        case 37: _t->on_pb_readRegister_clicked(); break;
        case 38: _t->on_pb_clear_clicked(); break;
        case 39: _t->on_pb_clearRoute_clicked(); break;
        case 40: _t->on_pb_reverseJson_clicked(); break;
        case 41: _t->on_sb_routeNum_valueChanged((*reinterpret_cast< std::add_pointer_t<int>>(_a[1]))); break;
        case 42: _t->on_pb_selectfile_clicked(); break;
        case 43: _t->on_cb_id_stateChanged((*reinterpret_cast< std::add_pointer_t<int>>(_a[1]))); break;
        case 44: _t->on_cb_inputA_stateChanged((*reinterpret_cast< std::add_pointer_t<int>>(_a[1]))); break;
        case 45: _t->on_cb_SSV_stateChanged((*reinterpret_cast< std::add_pointer_t<int>>(_a[1]))); break;
        case 46: _t->on_cb_inputV_stateChanged((*reinterpret_cast< std::add_pointer_t<int>>(_a[1]))); break;
        case 47: _t->on_cb_corrV_stateChanged((*reinterpret_cast< std::add_pointer_t<int>>(_a[1]))); break;
        case 48: _t->on_cb_func_stateChanged((*reinterpret_cast< std::add_pointer_t<int>>(_a[1]))); break;
        case 49: _t->on_cb_mode_stateChanged((*reinterpret_cast< std::add_pointer_t<int>>(_a[1]))); break;
        case 50: _t->on_pb_insert_clicked(); break;
        case 51: _t->on_tableView_pressed((*reinterpret_cast< std::add_pointer_t<QModelIndex>>(_a[1]))); break;
        case 52: _t->on_pb_delete_clicked(); break;
        case 53: _t->on_pb_update_clicked(); break;
        case 54: _t->on_pb_select_clicked(); break;
        case 55: _t->on_seamDataReceived((*reinterpret_cast< std::add_pointer_t<QByteArray>>(_a[1]))); break;
        case 56: _t->on_stopSendButton_clicked(); break;
        case 57: _t->on_pb_co_armlaser_clicked(); break;
        case 58: _t->on_pb_dis_armlaser_clicked(); break;
        case 59: _t->on_pb_laseronoff_clicked(); break;
        case 60: _t->on_pb_laser_clicked(); break;
        case 61: _t->on_pb_clrRobotsend_clicked(); break;
        case 62: _t->on_pb_clearlstrans_clicked(); break;
        case 63: _t->on_pb_clearFlag_clicked(); break;
        case 64: _t->on_pb_armstop_clicked(); break;
        case 65: _t->on_pb_armpause_clicked(); break;
        case 66: _t->on_pb_armcontinue_clicked(); break;
        case 67: _t->on_sb_job_valueChanged((*reinterpret_cast< std::add_pointer_t<int>>(_a[1]))); break;
        case 68: _t->checkRobotSpeed(); break;
        case 69: _t->slot_armHeartbeatStatusChanged((*reinterpret_cast< std::add_pointer_t<bool>>(_a[1]))); break;
        case 70: _t->slot_armConnectionQualityChanged((*reinterpret_cast< std::add_pointer_t<int>>(_a[1]))); break;
        case 71: _t->slot_armHeartbeatTimeout(); break;
        case 72: _t->slot_armReconnectAttempt((*reinterpret_cast< std::add_pointer_t<int>>(_a[1])),(*reinterpret_cast< std::add_pointer_t<int>>(_a[2]))); break;
        case 73: _t->slot_armReconnectSuccess(); break;
        case 74: _t->slot_armReconnectFailed(); break;
        case 75: _t->batchRunJsonFiles(); break;
        case 76: _t->batchRunJsonFiles2(); break;
        case 77: _t->executeJsonFile((*reinterpret_cast< std::add_pointer_t<QString>>(_a[1])),(*reinterpret_cast< std::add_pointer_t<float>>(_a[2])),(*reinterpret_cast< std::add_pointer_t<float>>(_a[3])),(*reinterpret_cast< std::add_pointer_t<float>>(_a[4]))); break;
        case 78: _t->on_pb_saveRoute_clicked(); break;
        case 79: _t->on_pb_run_clicked(); break;
        case 80: _t->on_pb_runCtrl_clicked(); break;
        case 81: _t->on_pb_getwave_clicked(); break;
        case 82: _t->on_pb_stoprun_clicked(); break;
        case 83: _t->on_pb_reCall_clicked(); break;
        case 84: _t->on_pb_getcurrentpos_clicked(); break;
        case 85: _t->on_pb_runRound_clicked(); break;
        case 86: _t->on_pb_delCurrentPose_clicked(); break;
        case 87: _t->on_pb_seek_clicked(); break;
        case 88: _t->on_cb_adjustangle_clicked(); break;
        case 89: _t->on_pb_adj_clicked(); break;
        case 90: _t->on_cb_step_stateChanged((*reinterpret_cast< std::add_pointer_t<int>>(_a[1]))); break;
        case 91: _t->on_pb_test_clicked(); break;
        case 92: _t->on_pb_leftup_clicked(); break;
        case 93: _t->on_pb_up_clicked(); break;
        case 94: _t->on_pb_rgtup_clicked(); break;
        case 95: _t->on_pb_left_clicked(); break;
        case 96: _t->on_pb_pause_clicked(); break;
        case 97: _t->on_pb_right_clicked(); break;
        case 98: _t->on_pb_leftdown_clicked(); break;
        case 99: _t->on_pb_down_clicked(); break;
        case 100: _t->on_pb_rgtdown_clicked(); break;
        case 101: _t->on_btn_start_get_img_clicked(); break;
        case 102: _t->on_pb_ptworld_clicked(); break;
        case 103: _t->straightImage(); break;
        case 104: _t->roundImage(); break;
        case 105: _t->on_pb_FROSAC_clicked(); break;
        case 106: _t->on_pb_loadpix_clicked(); break;
        case 107: _t->on_pb_deletpix_clicked(); break;
        case 108: _t->on_pb_prevpix_clicked(); break;
        case 109: _t->on_pb_nextpix_clicked(); break;
        case 110: _t->on_pb_erase_clicked(); break;
        case 111: _t->on_pb_savelastImg_clicked(); break;
        case 112: _t->on_pb_update_2_clicked(); break;
        case 113: _t->on_pb_FROSAC_2_clicked(); break;
        case 114: _t->on_rb_uniAC_clicked(); break;
        case 115: _t->on_rb_uniIPS_clicked(); break;
        case 116: _t->on_rb_job_clicked(); break;
        case 117: _t->on_rb_nctrl_clicked(); break;
        case 118: _t->on_rb_sctrl_clicked(); break;
        case 119: _t->on_pb_Call_clicked(); break;
        case 120: _t->on_pb_save_clicked(); break;
        case 121: _t->on_rb_ACunify_clicked(); break;
        case 122: _t->on_rb_Ipsunify_clicked(); break;
        case 123: _t->on_rb_JOB_clicked(); break;
        case 124: _t->on_rb_Nearctrl_clicked(); break;
        case 125: _t->on_rb_Sepctrl_clicked(); break;
        case 126: _t->on_pb_execute_clicked(); break;
        case 127: _t->on_pb_reset_clicked(); break;
        case 128: _t->on_pb_stop_clicked(); break;
        case 129: _t->on_cb_servov_stateChanged((*reinterpret_cast< std::add_pointer_t<int>>(_a[1]))); break;
        case 130: _t->on_cb_servoang_stateChanged((*reinterpret_cast< std::add_pointer_t<int>>(_a[1]))); break;
        case 131: _t->on_cb_Gascheck_stateChanged((*reinterpret_cast< std::add_pointer_t<int>>(_a[1]))); break;
        case 132: _t->on_cb_Revdraw_stateChanged((*reinterpret_cast< std::add_pointer_t<int>>(_a[1]))); break;
        case 133: _t->on_cb_Jogfeed_stateChanged((*reinterpret_cast< std::add_pointer_t<int>>(_a[1]))); break;
        case 134: _t->on_pb_execute_2_clicked(); break;
        case 135: _t->on_pb_stop_2_clicked(); break;
        case 136: _t->on_cb_robotV_stateChanged((*reinterpret_cast< std::add_pointer_t<int>>(_a[1]))); break;
        case 137: _t->on_cb_wieldtype_stateChanged((*reinterpret_cast< std::add_pointer_t<int>>(_a[1]))); break;
        case 138: _t->on_cb_wieldlevel_stateChanged((*reinterpret_cast< std::add_pointer_t<int>>(_a[1]))); break;
        case 139: _t->on_cb_wieldline_stateChanged((*reinterpret_cast< std::add_pointer_t<int>>(_a[1]))); break;
        case 140: _t->on_cb_result_stateChanged((*reinterpret_cast< std::add_pointer_t<int>>(_a[1]))); break;
        case 141: _t->on_pb_roundV_clicked(); break;
        case 142: _t->on_pb_adjFDiff_clicked(); break;
        case 143: _t->on_pb_EHInput_clicked(); break;
        case 144: _t->on_pb_EHRead_clicked(); break;
        case 145: _t->readVoltageData(); break;
        case 146: _t->readCurrentData(); break;
        case 147: _t->readFeederCurrentData(); break;
        case 148: _t->readFeederSpeedData(); break;
        case 149: _t->saveWeldingParamsToJson(); break;
        case 150: _t->onCheckBoxStateChanged((*reinterpret_cast< std::add_pointer_t<int>>(_a[1]))); break;
        case 151: _t->onCheckBoxStateChanged2((*reinterpret_cast< std::add_pointer_t<int>>(_a[1]))); break;
        case 152: _t->onCheckBoxStateChanged3((*reinterpret_cast< std::add_pointer_t<int>>(_a[1]))); break;
        case 153: _t->onCheckBoxStateChanged4((*reinterpret_cast< std::add_pointer_t<int>>(_a[1]))); break;
        case 154: _t->onCheckBoxStateChanged5((*reinterpret_cast< std::add_pointer_t<int>>(_a[1]))); break;
        case 155: _t->onCheckBoxStateChanged6((*reinterpret_cast< std::add_pointer_t<int>>(_a[1]))); break;
        case 156: _t->onCheckBoxStateChanged7((*reinterpret_cast< std::add_pointer_t<int>>(_a[1]))); break;
        case 157: _t->onCheckBoxStateChanged8((*reinterpret_cast< std::add_pointer_t<int>>(_a[1]))); break;
        case 158: _t->onCheckBoxStateChanged9((*reinterpret_cast< std::add_pointer_t<int>>(_a[1]))); break;
        case 159: _t->onCheckBoxStateChanged10((*reinterpret_cast< std::add_pointer_t<int>>(_a[1]))); break;
        case 160: _t->on_pb_bkstart_clicked(); break;
        case 161: _t->on_pb_bkstop_clicked(); break;
        case 162: _t->on_pb_servoReverse_clicked(); break;
        case 163: _t->updateAngle(); break;
        case 164: _t->on_pb_setInsAngle_clicked(); break;
        case 165: _t->on_pb_clearBk_clicked(); break;
        case 166: _t->stopServo(); break;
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
        case 26:
            switch (*reinterpret_cast<int*>(_a[1])) {
            default: *reinterpret_cast<QMetaType *>(_a[0]) = QMetaType(); break;
            case 0:
                *reinterpret_cast<QMetaType *>(_a[0]) = QMetaType::fromType< QList<quint16> >(); break;
            }
            break;
        case 27:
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
, QtPrivate::TypeAndForceComplete<void, std::false_type>, QtPrivate::TypeAndForceComplete<cv::Mat, std::false_type>, QtPrivate::TypeAndForceComplete<void, std::false_type>, QtPrivate::TypeAndForceComplete<void, std::false_type>, QtPrivate::TypeAndForceComplete<const ConnectionQuality &, std::false_type>, QtPrivate::TypeAndForceComplete<void, std::false_type>, QtPrivate::TypeAndForceComplete<void, std::false_type>, QtPrivate::TypeAndForceComplete<int, std::false_type>, QtPrivate::TypeAndForceComplete<int, std::false_type>, QtPrivate::TypeAndForceComplete<void, std::false_type>, QtPrivate::TypeAndForceComplete<void, std::false_type>, QtPrivate::TypeAndForceComplete<void, std::false_type>, QtPrivate::TypeAndForceComplete<bool, std::false_type>, QtPrivate::TypeAndForceComplete<void, std::false_type>, QtPrivate::TypeAndForceComplete<bool, std::false_type>, QtPrivate::TypeAndForceComplete<void, std::false_type>, QtPrivate::TypeAndForceComplete<QVector<quint16>, std::false_type>, QtPrivate::TypeAndForceComplete<void, std::false_type>, QtPrivate::TypeAndForceComplete<QVector<quint16>, std::false_type>, QtPrivate::TypeAndForceComplete<void, std::false_type>, QtPrivate::TypeAndForceComplete<QVector<quint16>, std::false_type>, QtPrivate::TypeAndForceComplete<void, std::false_type>, QtPrivate::TypeAndForceComplete<QVector<quint16>, std::false_type>, QtPrivate::TypeAndForceComplete<void, std::false_type>, QtPrivate::TypeAndForceComplete<void, std::false_type>, QtPrivate::TypeAndForceComplete<bool, std::false_type>, QtPrivate::TypeAndForceComplete<void, std::false_type>, QtPrivate::TypeAndForceComplete<bool, std::false_type>, QtPrivate::TypeAndForceComplete<void, std::false_type>, QtPrivate::TypeAndForceComplete<void, std::false_type>, QtPrivate::TypeAndForceComplete<void, std::false_type>, QtPrivate::TypeAndForceComplete<void, std::false_type>, QtPrivate::TypeAndForceComplete<void, std::false_type>, QtPrivate::TypeAndForceComplete<void, std::false_type>, QtPrivate::TypeAndForceComplete<void, std::false_type>, QtPrivate::TypeAndForceComplete<void, std::false_type>, QtPrivate::TypeAndForceComplete<void, std::false_type>, QtPrivate::TypeAndForceComplete<int, std::false_type>, QtPrivate::TypeAndForceComplete<void, std::false_type>, QtPrivate::TypeAndForceComplete<void, std::false_type>, QtPrivate::TypeAndForceComplete<int, std::false_type>, QtPrivate::TypeAndForceComplete<void, std::false_type>, QtPrivate::TypeAndForceComplete<int, std::false_type>, QtPrivate::TypeAndForceComplete<void, std::false_type>, QtPrivate::TypeAndForceComplete<int, std::false_type>, QtPrivate::TypeAndForceComplete<void, std::false_type>, QtPrivate::TypeAndForceComplete<int, std::false_type>, QtPrivate::TypeAndForceComplete<void, std::false_type>, QtPrivate::TypeAndForceComplete<int, std::false_type>, QtPrivate::TypeAndForceComplete<void, std::false_type>, QtPrivate::TypeAndForceComplete<int, std::false_type>, QtPrivate::TypeAndForceComplete<void, std::false_type>, QtPrivate::TypeAndForceComplete<int, std::false_type>, QtPrivate::TypeAndForceComplete<void, std::false_type>, QtPrivate::TypeAndForceComplete<void, std::false_type>, QtPrivate::TypeAndForceComplete<const QModelIndex &, std::false_type>, QtPrivate::TypeAndForceComplete<void, std::false_type>, QtPrivate::TypeAndForceComplete<void, std::false_type>, QtPrivate::TypeAndForceComplete<void, std::false_type>, QtPrivate::TypeAndForceComplete<void, std::false_type>, QtPrivate::TypeAndForceComplete<const QByteArray &, std::false_type>, QtPrivate::TypeAndForceComplete<void, std::false_type>, QtPrivate::TypeAndForceComplete<void, std::false_type>, QtPrivate::TypeAndForceComplete<void, std::false_type>, QtPrivate::TypeAndForceComplete<void, std::false_type>, QtPrivate::TypeAndForceComplete<void, std::false_type>, QtPrivate::TypeAndForceComplete<void, std::false_type>, QtPrivate::TypeAndForceComplete<void, std::false_type>, QtPrivate::TypeAndForceComplete<void, std::false_type>, QtPrivate::TypeAndForceComplete<void, std::false_type>, QtPrivate::TypeAndForceComplete<void, std::false_type>, QtPrivate::TypeAndForceComplete<void, std::false_type>, QtPrivate::TypeAndForceComplete<void, std::false_type>, QtPrivate::TypeAndForceComplete<int, std::false_type>, QtPrivate::TypeAndForceComplete<void, std::false_type>, QtPrivate::TypeAndForceComplete<void, std::false_type>, QtPrivate::TypeAndForceComplete<bool, std::false_type>, QtPrivate::TypeAndForceComplete<void, std::false_type>, QtPrivate::TypeAndForceComplete<int, std::false_type>, QtPrivate::TypeAndForceComplete<void, std::false_type>, QtPrivate::TypeAndForceComplete<void, std::false_type>, QtPrivate::TypeAndForceComplete<int, std::false_type>, QtPrivate::TypeAndForceComplete<int, std::false_type>, QtPrivate::TypeAndForceComplete<void, std::false_type>, QtPrivate::TypeAndForceComplete<void, std::false_type>, QtPrivate::TypeAndForceComplete<void, std::false_type>, QtPrivate::TypeAndForceComplete<void, std::false_type>, QtPrivate::TypeAndForceComplete<void, std::false_type>, QtPrivate::TypeAndForceComplete<const QString &, std::false_type>, QtPrivate::TypeAndForceComplete<float, std::false_type>, QtPrivate::TypeAndForceComplete<float, std::false_type>, QtPrivate::TypeAndForceComplete<float, std::false_type>, QtPrivate::TypeAndForceComplete<void, std::false_type>, QtPrivate::TypeAndForceComplete<void, std::false_type>, QtPrivate::TypeAndForceComplete<void, std::false_type>, QtPrivate::TypeAndForceComplete<void, std::false_type>, QtPrivate::TypeAndForceComplete<void, std::false_type>, QtPrivate::TypeAndForceComplete<void, std::false_type>, QtPrivate::TypeAndForceComplete<void, std::false_type>, QtPrivate::TypeAndForceComplete<void, std::false_type>, QtPrivate::TypeAndForceComplete<void, std::false_type>, QtPrivate::TypeAndForceComplete<void, std::false_type>, QtPrivate::TypeAndForceComplete<void, std::false_type>, QtPrivate::TypeAndForceComplete<void, std::false_type>, QtPrivate::TypeAndForceComplete<void, std::false_type>, QtPrivate::TypeAndForceComplete<int, std::false_type>, QtPrivate::TypeAndForceComplete<void, std::false_type>, QtPrivate::TypeAndForceComplete<void, std::false_type>, QtPrivate::TypeAndForceComplete<void, std::false_type>, QtPrivate::TypeAndForceComplete<void, std::false_type>, QtPrivate::TypeAndForceComplete<void, std::false_type>, QtPrivate::TypeAndForceComplete<void, std::false_type>, QtPrivate::TypeAndForceComplete<void, std::false_type>, QtPrivate::TypeAndForceComplete<void, std::false_type>, QtPrivate::TypeAndForceComplete<void, std::false_type>, QtPrivate::TypeAndForceComplete<void, std::false_type>, QtPrivate::TypeAndForceComplete<void, std::false_type>, QtPrivate::TypeAndForceComplete<void, std::false_type>, QtPrivate::TypeAndForceComplete<void, std::false_type>, QtPrivate::TypeAndForceComplete<void, std::false_type>, QtPrivate::TypeAndForceComplete<void, std::false_type>, QtPrivate::TypeAndForceComplete<void, std::false_type>, QtPrivate::TypeAndForceComplete<void, std::false_type>, QtPrivate::TypeAndForceComplete<void, std::false_type>, QtPrivate::TypeAndForceComplete<void, std::false_type>, QtPrivate::TypeAndForceComplete<void, std::false_type>, QtPrivate::TypeAndForceComplete<void, std::false_type>, QtPrivate::TypeAndForceComplete<void, std::false_type>, QtPrivate::TypeAndForceComplete<void, std::false_type>, QtPrivate::TypeAndForceComplete<void, std::false_type>, QtPrivate::TypeAndForceComplete<void, std::false_type>, QtPrivate::TypeAndForceComplete<void, std::false_type>, QtPrivate::TypeAndForceComplete<void, std::false_type>, QtPrivate::TypeAndForceComplete<void, std::false_type>, QtPrivate::TypeAndForceComplete<void, std::false_type>, QtPrivate::TypeAndForceComplete<void, std::false_type>, QtPrivate::TypeAndForceComplete<void, std::false_type>, QtPrivate::TypeAndForceComplete<void, std::false_type>, QtPrivate::TypeAndForceComplete<void, std::false_type>, QtPrivate::TypeAndForceComplete<void, std::false_type>, QtPrivate::TypeAndForceComplete<void, std::false_type>, QtPrivate::TypeAndForceComplete<void, std::false_type>, QtPrivate::TypeAndForceComplete<void, std::false_type>, QtPrivate::TypeAndForceComplete<void, std::false_type>, QtPrivate::TypeAndForceComplete<void, std::false_type>, QtPrivate::TypeAndForceComplete<int, std::false_type>, QtPrivate::TypeAndForceComplete<void, std::false_type>, QtPrivate::TypeAndForceComplete<int, std::false_type>, QtPrivate::TypeAndForceComplete<void, std::false_type>, QtPrivate::TypeAndForceComplete<int, std::false_type>, QtPrivate::TypeAndForceComplete<void, std::false_type>, QtPrivate::TypeAndForceComplete<int, std::false_type>, QtPrivate::TypeAndForceComplete<void, std::false_type>, QtPrivate::TypeAndForceComplete<int, std::false_type>, QtPrivate::TypeAndForceComplete<void, std::false_type>, QtPrivate::TypeAndForceComplete<void, std::false_type>, QtPrivate::TypeAndForceComplete<void, std::false_type>, QtPrivate::TypeAndForceComplete<int, std::false_type>, QtPrivate::TypeAndForceComplete<void, std::false_type>, QtPrivate::TypeAndForceComplete<int, std::false_type>, QtPrivate::TypeAndForceComplete<void, std::false_type>, QtPrivate::TypeAndForceComplete<int, std::false_type>, QtPrivate::TypeAndForceComplete<void, std::false_type>, QtPrivate::TypeAndForceComplete<int, std::false_type>, QtPrivate::TypeAndForceComplete<void, std::false_type>, QtPrivate::TypeAndForceComplete<int, std::false_type>, QtPrivate::TypeAndForceComplete<void, std::false_type>, QtPrivate::TypeAndForceComplete<void, std::false_type>, QtPrivate::TypeAndForceComplete<void, std::false_type>, QtPrivate::TypeAndForceComplete<void, std::false_type>, QtPrivate::TypeAndForceComplete<void, std::false_type>, QtPrivate::TypeAndForceComplete<void, std::false_type>, QtPrivate::TypeAndForceComplete<void, std::false_type>, QtPrivate::TypeAndForceComplete<void, std::false_type>, QtPrivate::TypeAndForceComplete<void, std::false_type>, QtPrivate::TypeAndForceComplete<void, std::false_type>, QtPrivate::TypeAndForceComplete<int, std::false_type>, QtPrivate::TypeAndForceComplete<void, std::false_type>, QtPrivate::TypeAndForceComplete<int, std::false_type>, QtPrivate::TypeAndForceComplete<void, std::false_type>, QtPrivate::TypeAndForceComplete<int, std::false_type>, QtPrivate::TypeAndForceComplete<void, std::false_type>, QtPrivate::TypeAndForceComplete<int, std::false_type>, QtPrivate::TypeAndForceComplete<void, std::false_type>, QtPrivate::TypeAndForceComplete<int, std::false_type>, QtPrivate::TypeAndForceComplete<void, std::false_type>, QtPrivate::TypeAndForceComplete<int, std::false_type>, QtPrivate::TypeAndForceComplete<void, std::false_type>, QtPrivate::TypeAndForceComplete<int, std::false_type>, QtPrivate::TypeAndForceComplete<void, std::false_type>, QtPrivate::TypeAndForceComplete<int, std::false_type>, QtPrivate::TypeAndForceComplete<void, std::false_type>, QtPrivate::TypeAndForceComplete<int, std::false_type>, QtPrivate::TypeAndForceComplete<void, std::false_type>, QtPrivate::TypeAndForceComplete<int, std::false_type>, QtPrivate::TypeAndForceComplete<void, std::false_type>, QtPrivate::TypeAndForceComplete<void, std::false_type>, QtPrivate::TypeAndForceComplete<void, std::false_type>, QtPrivate::TypeAndForceComplete<void, std::false_type>, QtPrivate::TypeAndForceComplete<void, std::false_type>, QtPrivate::TypeAndForceComplete<void, std::false_type>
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
        if (_id < 167)
            qt_static_metacall(this, _c, _id, _a);
        _id -= 167;
    } else if (_c == QMetaObject::RegisterMethodArgumentMetaType) {
        if (_id < 167)
            qt_static_metacall(this, _c, _id, _a);
        _id -= 167;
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

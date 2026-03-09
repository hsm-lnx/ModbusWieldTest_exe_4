#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>
#include <mytcp/mytcp.h>
#include <QMessageBox>
#include <QFileDialog>
#include <QDateTime>
#include <QBitArray>
#include <QThread>
#include <QTimer>
#include <QSqlDatabase>
#include <QSqlQueryModel>
#include <QSqlError>
#include <QTableView>
#include <QVBoxLayout>
#include <QMessageBox>
#include <QSqlQuery>
#include <QSqlRecord>
#include <QSqlField>
#include <QToolTip>
#include <Transition/transmodule.h>
#include <QtEndian>
#include <Robot/robot.h>
#include <ShowLaserImg/laser_camerathread.h>
#include <QQuaternion>
#include <QJsonDocument>
#include <QJsonObject>
#include <QJsonArray>
#include <QProcess>
#include <QScreen>
#include <QGuiApplication>
#include <PixToWorld/pix2world.h>
#include <fstream>
#include <opencv2/opencv.hpp>
#include <vector>
#include "discWidget/discwidget.h"
#include <vector>
// 包含向量容器库的头文件，用于存储动态数组
#include <random>
// 包含随机数生成库的头文件，用于生成随机数
#include <algorithm>
// 包含标准算法库的头文件，用于常见的算法操作
#include <cmath>
// 包含数学库的头文件，用于数学计算
#include <numeric>
// 包含数值算法库的头文件，用于数值计算
#include <filesystem>
// 包含文件系统库的头文件，用于文件和目录操作

#include <nlohmann/json.hpp>
#include <Robot2/zfollow.h>
#include <Robot/rm_interface.h>
#include <opencv2/imgproc.hpp>
#include <cmath>
#include <memory>
#include <QPainter>
#include <QSettings>


using namespace cv;
// 使用 OpenCV 命名空间，避免每次使用 OpenCV 类和函数时都要写 cv::
using namespace std;
// 使用标准命名空间，避免每次使用标准库类和函数时都要写 std::
namespace fs = std::filesystem;
// 为 std::filesystem 命名空间创建一个别名 fs，方便使用


QT_BEGIN_NAMESPACE
namespace Ui {
class MainWindow;
}
QT_END_NAMESPACE

class MainWindow : public QMainWindow
{
    Q_OBJECT

public:
    MainWindow(QWidget *parent = nullptr);
    ~MainWindow();

    // ==================== 模块初始化函数 ====================
    void initModbusModule();      // Modbus通信模块初始化
    void initModbusModule2();     // Modbus通信模块2初始化（抱卡）
    void initSqlModule();         // SQL数据库模块初始化
    void initTransModule();       // 转译模块初始化
    void initArmLasModule();      // 机械臂与激光模块初始化

    // ==================== 共享数据结构 ====================
    typedef struct Line {
        double a;          // 系数1（二次项/三次项）
        double b;          // 系数2（一次项/二次项）
        double c;          // 系数3（常数项/一次项）
        double d;          // 系数4（常数项，用于三次函数）
        bool is_curve;     // 是否为曲线
        int curve_degree;  // 曲线阶数（2=二次，3=三次）
    } Line;

public slots:
    // ==================== UI通用模块 ====================
    void showCameraImage(cv::Mat mat);
    // ==================== 机械臂与激光robot模块 ====================
    void onPoseChecked();

private:
    // ==================== UI通用模块 ====================
    DiscWidget *m_discWidget;
    Ui::MainWindow *ui;
    //指示灯
    void setLED(QLabel* label, int color, int size);
    //转盘控件
    void setDiscwidget();
    void Cycle();
    QRect calculateScaledImageRect(const QSize &, const QSize &);
    QPoint m_mousePos;
    bool m_isDragging = false;
    QLabel *m_zoomWidget = nullptr;
    int m_zoomFactor = 8;
    int m_zoomWidgetSize = 100;
    QPixmap m_currentPixmap;
    void updateZoomWidget();
    void initMagnify();
    bool saveOpen = false;
    QImage mat_to_image(const cv::Mat& mat);


    // ==================== Modbus通信模块 ====================
    ModbusTCP * mymodbus;
    QThread * sub;
    bool connectFlag = false;
    QTimer *Timer;
    TransModule *transModule;
    QThread * sub2;
    QTimer *Timer2;
    ModbusTCP * mymodbus2;
    QThread * sub3;
    bool connectFlag2 = false;


    // ==================== 卡盘控制chuck模块 ====================
    bool startServo(float bkRate, float Angle);
    Q_INVOKABLE void stopServo();
    void servoEngine();
    void servoReverse();
    QTimer *angleUpdateTimer;
    float targetAngle;
    float currentBkRate;
    float accumulatedAngle;
    float testAngle;
    float X_angle_initial;
    qint64 lastUpdateTime;
    double timeCount();
    float ServoStartangle = 90.0f;


    // ==================== 机械臂与激光robot模块 ====================
    Robot *robot;
    int X_angle;
    int taskId;
    QThread *sub4;
    QTcpSocket *Lasersocket;
    bool connectFlag3 = false;
    bool LaserFlag = false;
    bool ChaseFlag = false;
    QString rootPath;
    QString rootPath1;
    QString rootPath2;
    QString savePath;
    rm_pose_t seamToBot(const QStringList &elements);
    void writeToFile(rm_pose_t content);
    void saveCurrentPoseToOrigin();
    Laser_CameraThread *laser_cameraThread=nullptr;
    void show_Armv();
    float maxw = 0;
    float maxv = 0;
    QTimer *UDPCheck;  //以下为关节空间实时检测函数
    bool m_isMotionComplete;
    int m_zeroSpeedCount = 0;
    int arm_dof = 7;
    std::vector<float> JointSpeed;
    std::vector<float> currentJointPositions;
    std::vector<float> previousJointPositions;
    static MainWindow* instance;
    static void callback_rm_realtime_arm_joint_state(rm_realtime_arm_joint_state_t state);


    // ==================== 图像处理image模块 ====================
    std::vector<cv::Point> extractSkeletonPoints(const cv::Mat& skeleton);
    QString sourceFileDir = "D:\\Qtfiles\\ModbusWieldTest_exe_4";
    void calculateYCentroids(Mat& img, int threshold = 5);
    vector<cv::Point> frosac_preprocess(Mat original, QString originalFileName);
    bool fitLineWithLeastSquares(const std::vector<cv::Point>& points, double& a, double& b, double& c);
    std::vector<cv::Point> selectTwoRandomPoints(const std::vector<cv::Point>& D);
    bool update_D_(vector<cv::Point> &D, vector<cv::Point> &D_, vector<cv::Point> &D_next, MainWindow::Line line_temp, float &t);
    void calculateAverageX(const std::vector<cv::Point>& D_, vector<int>& x_min);
    vector<Line> FROSAC(vector<Point>&, vector<vector<Point>>&);
    void drawLines(const cv::Mat& image, const std::vector<Line>& lines, const std::string& originalImagePath,
                   cv::Point2f lt, cv::Point2f rt, cv::Point2f lb, cv::Point2f rb,
                   const cv::Scalar& color = cv::Scalar(0, 255, 0), int thickness = 2);
    cv::Point2f computeIntersection(const Line& line1, const Line& line2);
    void processOutputJson(vector<vector<double>> poses);
    vector<cv::Point> removeDiscontinuousOutliers(const vector<cv::Point> &points, int min_segment_size, int boundary_threshold, bool isVertical);
    bool fitQuadraticCurve(const std::vector<cv::Point> &points, cv::Vec3f &curve);
    void drawGlobalWeldCurve(const cv::Mat &image, const std::string &originalImagePath, cv::Point2f lt, cv::Point2f rt, cv::Point2f lb, cv::Point2f rb, const vector<vector<cv::Point> > &D_vec, const vector<Line> &lines);
    vector<int> detectCornerPoints(const vector<cv::Point> &points);
    std::vector<double> solveCubicEquation(double a, double b, double c, double d);
    void fitSingleSegmentCurve(const vector<cv::Point> &pts, cv::Vec4f &temp_coeffs, int &best_degree);
    void polyfit(const cv::Mat &x, const cv::Mat &y, int degree, cv::Mat &coeffs);
    vector<MainWindow::Line> fitGlobalWeldCurve(vector<cv::Point> &D, vector<vector<cv::Point> > &D_vec);
    void generateAngleChart(const std::vector<float>& angleChanges, const QString& saveDir, const QString& fileName);
    int detectCorPoints(const vector<cv::Point>& points);
    std::vector<cv::Point> compressPoints(vector<cv::Point> &allPoints);
    nlohmann::json m_outputJson;
    bool m_isRecording = false;
    QString m_jsonFilePath = "D:\\Qtfiles\\ModbusWieldTest_exe_4\\GetWavePoint_exe\\converted_weld_data.json";
    QString currentImagePath;
    QStringList img2ImageList;
    QStringList m_img2InitialOrder;
    int imageIndex = 0;
    void updateImgList();
    void updateCurrentImage();
    void updateCovertedPointInJSON();
    bool updtConPtJson = false;
    bool isJsonFileProcessing = false;
    bool JsonFileProcessing = false;


    // ==================== 数据库模块 ====================
    QSqlQueryModel model;
    QSqlDatabase db;
    QString items;
    void check_items(void);
    void set_le();
    void set_line();

    // ==================== 焊接参数welding模块 ====================
    QVector<int> trans;
    QJsonArray poseArray;
    int currentPoseIndex;
    QString currentJsonFileName;
    rm_pose_t startPose;
    bool ifRun = true;
    bool ifRecord = false;
    void ifRecord_Reverse();
    void ifRun_Reverse();
    int reconstructFromVector(const QVector<quint16> &valueList, int startIndex);
    void ACUnify_exe(int inputA, int corrV);
    void executeZonedWelding(float totalAngle, float duration);
    QTimer *m_weldingTimer = nullptr;
    int m_currentWeldingZoneIndex = 0;

    struct ZoneInfo {
        float startAngle;
        float endAngle;
        int current;
        int voltageCorr;
        int durationMs;
    };

    enum ReadDataType {
        READ_NONE,
        READ_VOLTAGE,
        READ_CURRENT,
        READ_FEEDER_CURRENT,
        READ_FEEDER_SPEED
    };
    ReadDataType currentReadType = READ_NONE;

    struct WeldingParams {
        int voltage;
        int current;
        int feederCurrent;
        int feederSpeed;
        bool isComplete;
        WeldingParams() : voltage(0), current(0), feederCurrent(0), feederSpeed(0), isComplete(false) {}
        void reset() {
            voltage = 0;
            current = 0;
            feederCurrent = 0;
            feederSpeed = 0;
            isComplete = false;
        }
    };
    WeldingParams currentParams;
    QVector<ZoneInfo> calculateWeldingZones(float totalAngle, float totalDurationMs);
    QVector<ZoneInfo> m_weldingZones;


    // ==================== 路径执行path模块 ====================
    bool ifGo = true;
    void sendNextPose();
    int routeNum = 0;
    bool ExihibitionR;
    bool ExihibitionS;
    bool getImage = false;
    QTimer *Imgtimer;
    QTimer *Imgtimer2;
    Pix2World *ptworld;
    bool posForceCtrl = false;
    ZFollow *zfollow;
    std::unique_ptr<ZFollow> m_pz;
    rm_robot_handle* m_phandle = nullptr;
    bool roundUp = false;
    bool roundLft = false;
    bool roundRgt = false;
    bool roundDown = false;
    double firstFramePhaseDiff = 0.0;
    bool firstFrameRecorded = false;
    int currentFileIndex;
    int totalFiles;
    bool isFirstFile;
    QStringList fileList;
    QString jsonDir;
    QJsonArray batchPoseArray;
    bool batchFlag = false;
    QTimer *m_syncTimer = nullptr;
    float m_trajectoryInterval = 500;
    float m_angleStep = 5.0f;
    float m_bkRate = 0.0f;
    int m_currentSyncStep = 0;
    int totalSyncSteps = 36;
    float temp_rx;
    float temp_ry;
    float temp_rz;
    float step_rx;
    float step_ry;
    float step_rz;
    void startSynchronizedWeldingAndMovement(float angleStep, float bkRate, float currangle);
    int getCurrentByZoneId(int zoneId);
    void sendNextPoseBatchWithSync();
    bool waitForWorkFrameUpdate(int maxWaitTime, int checkInterval, float currangle);
    bool m_workFrameUpdated = false;
    QMetaObject::Connection m_armFrameConnection;
    float m_startAngle;
    bool angleAutoUpdate = true;
    int getVolumeByZoneId(int zoneId);
    void adjpos(int adjX, int adjY, int adjZ);


protected:
    // ==================== 事件过滤 ====================
    bool eventFilter(QObject *obj, QEvent *event);


private slots:
    // ==================== Modbus通信模块槽函数 ====================
    void slot_connectionQualityChanged(const ConnectionQuality &quality);
    void slot_heartbeatTimeout();
    void slot_reconnectAttempt(int attempt, int maxAttempts);
    void slot_reconnectSuccess();
    void slot_reconnectFailed();
    void slot_stateChanged(bool flag);
    void slot_bkstateChanged(bool flag);
    void slot_readCoils(QVector<quint16> vAllData);
    void slot_readRegisters(QVector<quint16> valueList);
    void slot_writeCoils(QVector<quint16>);
    void slot_execTrans(QVector<quint16>);
    void onTimerTimeout();
    void onTimerTimeout2();
    bool on_pb_connect_clicked();
    void on_pb_unconnect_clicked();
    bool on_pb_bkconnect_clicked();
    void on_pb_bkdisconnect_clicked();
    void on_pb_readCoil_clicked();
    void on_pb_writeCoil_clicked();
    void on_pb_writeRegister_clicked();
    void on_pb_readRegister_clicked();


    // ==================== UI模块槽函数 ====================
    void on_pb_clear_clicked();
    void on_pb_clearRoute_clicked();
    void on_pb_reverseJson_clicked();
    void on_sb_routeNum_valueChanged(int arg1);
    void on_pb_selectfile_clicked();

    // ==================== 数据库模块database槽函数 ====================
    void on_cb_id_stateChanged(int arg1);
    void on_cb_inputA_stateChanged(int arg1);
    void on_cb_SSV_stateChanged(int arg1);
    void on_cb_inputV_stateChanged(int arg1);
    void on_cb_corrV_stateChanged(int arg1);
    void on_cb_func_stateChanged(int arg1);
    void on_cb_mode_stateChanged(int arg1);
    void on_pb_insert_clicked();
    void on_tableView_pressed(const QModelIndex &index);
    void on_pb_delete_clicked();
    void on_pb_update_clicked();
    void on_pb_select_clicked();

    // ==================== 机械臂控制robot模块槽函数 ====================
    void on_seamDataReceived(const QByteArray&);
    void on_stopSendButton_clicked();
    void on_pb_co_armlaser_clicked();
    void on_pb_dis_armlaser_clicked();
    void on_pb_laseronoff_clicked();
    void on_pb_laser_clicked();
    void on_pb_clrRobotsend_clicked();
    void on_pb_clearlstrans_clicked();
    void on_pb_clearFlag_clicked();
    void on_pb_armstop_clicked();
    void on_pb_armpause_clicked();
    void on_pb_armcontinue_clicked();
    void on_sb_job_valueChanged(int arg1);
    void checkRobotSpeed();
    void slot_armHeartbeatStatusChanged(bool status);   // 机械臂心跳保活槽函数 
    void slot_armConnectionQualityChanged(int quality);
    void slot_armHeartbeatTimeout();
    void slot_armReconnectAttempt(int attempt, int maxAttempts);
    void slot_armReconnectSuccess();
    void slot_armReconnectFailed();



    // ==================== 路径规划path模块槽函数 ====================
    void batchRunJsonFiles();
    void batchRunJsonFiles2();
    void executeJsonFile(const QString &filePath, float bkRate, float stepToMove, float currangle);
    void on_pb_saveRoute_clicked();
    void on_pb_run_clicked();
    void on_pb_runCtrl_clicked();
    void on_pb_getwave_clicked();
    void on_pb_stoprun_clicked();
    void on_pb_reCall_clicked();
    void on_pb_getcurrentpos_clicked();
    void on_pb_runRound_clicked();
    void on_pb_delCurrentPose_clicked();
    void on_pb_seek_clicked();
    void on_cb_adjustangle_clicked();
    void on_pb_adj_clicked();
    void on_cb_step_stateChanged(int arg1);
    void on_pb_test_clicked();
    void on_pb_leftup_clicked();
    void on_pb_up_clicked();
    void on_pb_rgtup_clicked();
    void on_pb_left_clicked();
    void on_pb_pause_clicked();
    void on_pb_right_clicked();
    void on_pb_leftdown_clicked();
    void on_pb_down_clicked();
    void on_pb_rgtdown_clicked();

    // ==================== 图像处理image模块槽函数 ====================
    void on_btn_start_get_img_clicked();
    void on_pb_ptworld_clicked();
    void straightImage();
    void roundImage();
    void on_pb_FROSAC_clicked();
    void on_pb_loadpix_clicked();
    void on_pb_deletpix_clicked();
    void on_pb_prevpix_clicked();
    void on_pb_nextpix_clicked();
    void on_pb_erase_clicked();
    void on_pb_savelastImg_clicked();
    void on_pb_update_2_clicked();
    void on_pb_FROSAC_2_clicked();

    // ==================== 焊接控制welding模块槽函数 ====================
    void on_rb_uniAC_clicked();
    void on_rb_uniIPS_clicked();
    void on_rb_job_clicked();
    void on_rb_nctrl_clicked();
    void on_rb_sctrl_clicked();
    void on_pb_Call_clicked();
    void on_pb_save_clicked();
    void on_rb_ACunify_clicked();
    void on_rb_Ipsunify_clicked();
    void on_rb_JOB_clicked();
    void on_rb_Nearctrl_clicked();
    void on_rb_Sepctrl_clicked();
    void on_pb_execute_clicked();
    void on_pb_reset_clicked();
    void on_pb_stop_clicked();
    void on_cb_servov_stateChanged(int arg1);
    void on_cb_servoang_stateChanged(int arg1);
    void on_cb_Gascheck_stateChanged(int arg1);
    void on_cb_Revdraw_stateChanged(int arg1);
    void on_cb_Jogfeed_stateChanged(int arg1);
    void on_pb_execute_2_clicked();
    void on_pb_stop_2_clicked();
    void on_cb_robotV_stateChanged(int arg1);
    void on_cb_wieldtype_stateChanged(int arg1);
    void on_cb_wieldlevel_stateChanged(int arg1);
    void on_cb_wieldline_stateChanged(int arg1);
    void on_cb_result_stateChanged(int arg1);
    void on_pb_roundV_clicked();
    void on_pb_adjFDiff_clicked();
    void on_pb_EHInput_clicked();
    void on_pb_EHRead_clicked();
    void readVoltageData();
    void readCurrentData();
    void readFeederCurrentData();
    void readFeederSpeedData();
    void saveWeldingParamsToJson();
    void onCheckBoxStateChanged(int state);
    void onCheckBoxStateChanged2(int state);
    void onCheckBoxStateChanged3(int state);
    void onCheckBoxStateChanged4(int state);
    void onCheckBoxStateChanged5(int state);
    void onCheckBoxStateChanged6(int state);
    void onCheckBoxStateChanged7(int state);
    void onCheckBoxStateChanged8(int state);
    void onCheckBoxStateChanged9(int state);
    void onCheckBoxStateChanged10(int state);

    // ==================== 卡盘控制chuck模块槽函数 ====================
    void on_pb_bkstart_clicked();
    void on_pb_bkstop_clicked();
    void on_pb_servoReverse_clicked();
    void updateAngle();
    void on_pb_setInsAngle_clicked();
    void on_pb_clearBk_clicked();



signals:
    // ==================== 信号函数 ====================
    void signal_write(const QVector<int> &);
    void signal_trans(const QVector<int> &);
    void sendBotDataToClient(const rm_pose_t& botData);
    void connectRobot(QString, quint16);
    void disconnectRobot();
    void sendTimeron();
    void sendTimeroff();
    void setVolumn(int);
    void setMergeRa(int);
    void setLoop(int);
    void accumulated_Angle(float&);
    void imageRecognitionSucceeded();
    void stopBatchProcess();
    void jsonFileExecuted(const QString& filePath, float bkRate,
        int totalFiles, float stepToMove, float& currentStep, float totalAngle, float initialAngle);
    void poseBatchSentComplete(const QString& filePath);

};
#endif // MAINWINDOW_H

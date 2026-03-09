/****************************************************************************
** Meta object code from reading C++ file 'robot.h'
**
** Created by: The Qt Meta Object Compiler version 68 (Qt 6.2.4)
**
** WARNING! All changes made in this file will be lost!
*****************************************************************************/

#include <memory>
#include "../Robot/robot.h"
#include <QtCore/qbytearray.h>
#include <QtCore/qmetatype.h>
#if !defined(Q_MOC_OUTPUT_REVISION)
#error "The header file 'robot.h' doesn't include <QObject>."
#elif Q_MOC_OUTPUT_REVISION != 68
#error "This file was generated using the moc from 6.2.4. It"
#error "cannot be used with the include files from this version of Qt."
#error "(The moc has changed too much.)"
#endif

QT_BEGIN_MOC_NAMESPACE
QT_WARNING_PUSH
QT_WARNING_DISABLE_DEPRECATED
struct qt_meta_stringdata_Robot_t {
    const uint offsetsAndSize[60];
    char stringdata0[387];
};
#define QT_MOC_LITERAL(ofs, len) \
    uint(offsetof(qt_meta_stringdata_Robot_t, stringdata0) + ofs), len 
static const qt_meta_stringdata_Robot_t qt_meta_stringdata_Robot = {
    {
QT_MOC_LITERAL(0, 5), // "Robot"
QT_MOC_LITERAL(6, 13), // "seamDataReady"
QT_MOC_LITERAL(20, 0), // ""
QT_MOC_LITERAL(21, 4), // "data"
QT_MOC_LITERAL(26, 14), // "connectsuccess"
QT_MOC_LITERAL(41, 11), // "poseChecked"
QT_MOC_LITERAL(53, 18), // "armInstallFrameSet"
QT_MOC_LITERAL(72, 17), // "accumulated_angle"
QT_MOC_LITERAL(90, 22), // "heartbeatStatusChanged"
QT_MOC_LITERAL(113, 6), // "status"
QT_MOC_LITERAL(120, 24), // "connectionQualityChanged"
QT_MOC_LITERAL(145, 7), // "quality"
QT_MOC_LITERAL(153, 16), // "reconnectAttempt"
QT_MOC_LITERAL(170, 7), // "attempt"
QT_MOC_LITERAL(178, 11), // "maxAttempts"
QT_MOC_LITERAL(190, 16), // "reconnectSuccess"
QT_MOC_LITERAL(207, 15), // "reconnectFailed"
QT_MOC_LITERAL(223, 16), // "heartbeatTimeout"
QT_MOC_LITERAL(240, 21), // "set_arm_install_frame"
QT_MOC_LITERAL(262, 6), // "float&"
QT_MOC_LITERAL(269, 16), // "sendBotDataToArm"
QT_MOC_LITERAL(286, 9), // "rm_pose_t"
QT_MOC_LITERAL(296, 1), // "c"
QT_MOC_LITERAL(298, 9), // "poseCheck"
QT_MOC_LITERAL(308, 11), // "sendTimeron"
QT_MOC_LITERAL(320, 12), // "sendTimeroff"
QT_MOC_LITERAL(333, 13), // "sendHeartbeat"
QT_MOC_LITERAL(347, 14), // "checkHeartbeat"
QT_MOC_LITERAL(362, 16), // "attemptReconnect"
QT_MOC_LITERAL(379, 7) // "getPose"

    },
    "Robot\0seamDataReady\0\0data\0connectsuccess\0"
    "poseChecked\0armInstallFrameSet\0"
    "accumulated_angle\0heartbeatStatusChanged\0"
    "status\0connectionQualityChanged\0quality\0"
    "reconnectAttempt\0attempt\0maxAttempts\0"
    "reconnectSuccess\0reconnectFailed\0"
    "heartbeatTimeout\0set_arm_install_frame\0"
    "float&\0sendBotDataToArm\0rm_pose_t\0c\0"
    "poseCheck\0sendTimeron\0sendTimeroff\0"
    "sendHeartbeat\0checkHeartbeat\0"
    "attemptReconnect\0getPose"
};
#undef QT_MOC_LITERAL

static const uint qt_meta_data_Robot[] = {

 // content:
      10,       // revision
       0,       // classname
       0,    0, // classinfo
      19,   14, // methods
       0,    0, // properties
       0,    0, // enums/sets
       0,    0, // constructors
       0,       // flags
      10,       // signalCount

 // signals: name, argc, parameters, tag, flags, initial metatype offsets
       1,    1,  128,    2, 0x06,    1 /* Public */,
       4,    0,  131,    2, 0x06,    3 /* Public */,
       5,    0,  132,    2, 0x06,    4 /* Public */,
       6,    1,  133,    2, 0x06,    5 /* Public */,
       8,    1,  136,    2, 0x06,    7 /* Public */,
      10,    1,  139,    2, 0x06,    9 /* Public */,
      12,    2,  142,    2, 0x06,   11 /* Public */,
      15,    0,  147,    2, 0x06,   14 /* Public */,
      16,    0,  148,    2, 0x06,   15 /* Public */,
      17,    0,  149,    2, 0x06,   16 /* Public */,

 // slots: name, argc, parameters, tag, flags, initial metatype offsets
      18,    1,  150,    2, 0x0a,   17 /* Public */,
      20,    1,  153,    2, 0x0a,   19 /* Public */,
      23,    0,  156,    2, 0x0a,   21 /* Public */,
      24,    0,  157,    2, 0x0a,   22 /* Public */,
      25,    0,  158,    2, 0x0a,   23 /* Public */,
      26,    0,  159,    2, 0x0a,   24 /* Public */,
      27,    0,  160,    2, 0x0a,   25 /* Public */,
      28,    0,  161,    2, 0x0a,   26 /* Public */,
      29,    0,  162,    2, 0x08,   27 /* Private */,

 // signals: parameters
    QMetaType::Void, QMetaType::QByteArray,    3,
    QMetaType::Void,
    QMetaType::Void,
    QMetaType::Void, QMetaType::Float,    7,
    QMetaType::Void, QMetaType::Bool,    9,
    QMetaType::Void, QMetaType::Int,   11,
    QMetaType::Void, QMetaType::Int, QMetaType::Int,   13,   14,
    QMetaType::Void,
    QMetaType::Void,
    QMetaType::Void,

 // slots: parameters
    QMetaType::Bool, 0x80000000 | 19,    2,
    QMetaType::Void, 0x80000000 | 21,   22,
    QMetaType::Bool,
    QMetaType::Void,
    QMetaType::Void,
    QMetaType::Void,
    QMetaType::Void,
    QMetaType::Void,
    QMetaType::Void,

       0        // eod
};

void Robot::qt_static_metacall(QObject *_o, QMetaObject::Call _c, int _id, void **_a)
{
    if (_c == QMetaObject::InvokeMetaMethod) {
        auto *_t = static_cast<Robot *>(_o);
        (void)_t;
        switch (_id) {
        case 0: _t->seamDataReady((*reinterpret_cast< std::add_pointer_t<QByteArray>>(_a[1]))); break;
        case 1: _t->connectsuccess(); break;
        case 2: _t->poseChecked(); break;
        case 3: _t->armInstallFrameSet((*reinterpret_cast< std::add_pointer_t<float>>(_a[1]))); break;
        case 4: _t->heartbeatStatusChanged((*reinterpret_cast< std::add_pointer_t<bool>>(_a[1]))); break;
        case 5: _t->connectionQualityChanged((*reinterpret_cast< std::add_pointer_t<int>>(_a[1]))); break;
        case 6: _t->reconnectAttempt((*reinterpret_cast< std::add_pointer_t<int>>(_a[1])),(*reinterpret_cast< std::add_pointer_t<int>>(_a[2]))); break;
        case 7: _t->reconnectSuccess(); break;
        case 8: _t->reconnectFailed(); break;
        case 9: _t->heartbeatTimeout(); break;
        case 10: { bool _r = _t->set_arm_install_frame((*reinterpret_cast< std::add_pointer_t<float&>>(_a[1])));
            if (_a[0]) *reinterpret_cast< bool*>(_a[0]) = std::move(_r); }  break;
        case 11: _t->sendBotDataToArm((*reinterpret_cast< std::add_pointer_t<rm_pose_t>>(_a[1]))); break;
        case 12: { bool _r = _t->poseCheck();
            if (_a[0]) *reinterpret_cast< bool*>(_a[0]) = std::move(_r); }  break;
        case 13: _t->sendTimeron(); break;
        case 14: _t->sendTimeroff(); break;
        case 15: _t->sendHeartbeat(); break;
        case 16: _t->checkHeartbeat(); break;
        case 17: _t->attemptReconnect(); break;
        case 18: _t->getPose(); break;
        default: ;
        }
    } else if (_c == QMetaObject::IndexOfMethod) {
        int *result = reinterpret_cast<int *>(_a[0]);
        {
            using _t = void (Robot::*)(const QByteArray & );
            if (*reinterpret_cast<_t *>(_a[1]) == static_cast<_t>(&Robot::seamDataReady)) {
                *result = 0;
                return;
            }
        }
        {
            using _t = void (Robot::*)();
            if (*reinterpret_cast<_t *>(_a[1]) == static_cast<_t>(&Robot::connectsuccess)) {
                *result = 1;
                return;
            }
        }
        {
            using _t = void (Robot::*)();
            if (*reinterpret_cast<_t *>(_a[1]) == static_cast<_t>(&Robot::poseChecked)) {
                *result = 2;
                return;
            }
        }
        {
            using _t = void (Robot::*)(float );
            if (*reinterpret_cast<_t *>(_a[1]) == static_cast<_t>(&Robot::armInstallFrameSet)) {
                *result = 3;
                return;
            }
        }
        {
            using _t = void (Robot::*)(bool );
            if (*reinterpret_cast<_t *>(_a[1]) == static_cast<_t>(&Robot::heartbeatStatusChanged)) {
                *result = 4;
                return;
            }
        }
        {
            using _t = void (Robot::*)(int );
            if (*reinterpret_cast<_t *>(_a[1]) == static_cast<_t>(&Robot::connectionQualityChanged)) {
                *result = 5;
                return;
            }
        }
        {
            using _t = void (Robot::*)(int , int );
            if (*reinterpret_cast<_t *>(_a[1]) == static_cast<_t>(&Robot::reconnectAttempt)) {
                *result = 6;
                return;
            }
        }
        {
            using _t = void (Robot::*)();
            if (*reinterpret_cast<_t *>(_a[1]) == static_cast<_t>(&Robot::reconnectSuccess)) {
                *result = 7;
                return;
            }
        }
        {
            using _t = void (Robot::*)();
            if (*reinterpret_cast<_t *>(_a[1]) == static_cast<_t>(&Robot::reconnectFailed)) {
                *result = 8;
                return;
            }
        }
        {
            using _t = void (Robot::*)();
            if (*reinterpret_cast<_t *>(_a[1]) == static_cast<_t>(&Robot::heartbeatTimeout)) {
                *result = 9;
                return;
            }
        }
    }
}

const QMetaObject Robot::staticMetaObject = { {
    QMetaObject::SuperData::link<QObject::staticMetaObject>(),
    qt_meta_stringdata_Robot.offsetsAndSize,
    qt_meta_data_Robot,
    qt_static_metacall,
    nullptr,
qt_incomplete_metaTypeArray<qt_meta_stringdata_Robot_t
, QtPrivate::TypeAndForceComplete<Robot, std::true_type>, QtPrivate::TypeAndForceComplete<void, std::false_type>, QtPrivate::TypeAndForceComplete<const QByteArray &, std::false_type>, QtPrivate::TypeAndForceComplete<void, std::false_type>, QtPrivate::TypeAndForceComplete<void, std::false_type>, QtPrivate::TypeAndForceComplete<void, std::false_type>, QtPrivate::TypeAndForceComplete<float, std::false_type>, QtPrivate::TypeAndForceComplete<void, std::false_type>, QtPrivate::TypeAndForceComplete<bool, std::false_type>, QtPrivate::TypeAndForceComplete<void, std::false_type>, QtPrivate::TypeAndForceComplete<int, std::false_type>, QtPrivate::TypeAndForceComplete<void, std::false_type>, QtPrivate::TypeAndForceComplete<int, std::false_type>, QtPrivate::TypeAndForceComplete<int, std::false_type>, QtPrivate::TypeAndForceComplete<void, std::false_type>, QtPrivate::TypeAndForceComplete<void, std::false_type>, QtPrivate::TypeAndForceComplete<void, std::false_type>
, QtPrivate::TypeAndForceComplete<bool, std::false_type>, QtPrivate::TypeAndForceComplete<float &, std::false_type>, QtPrivate::TypeAndForceComplete<void, std::false_type>, QtPrivate::TypeAndForceComplete<const rm_pose_t &, std::false_type>, QtPrivate::TypeAndForceComplete<bool, std::false_type>, QtPrivate::TypeAndForceComplete<void, std::false_type>, QtPrivate::TypeAndForceComplete<void, std::false_type>, QtPrivate::TypeAndForceComplete<void, std::false_type>, QtPrivate::TypeAndForceComplete<void, std::false_type>, QtPrivate::TypeAndForceComplete<void, std::false_type>, QtPrivate::TypeAndForceComplete<void, std::false_type>


>,
    nullptr
} };


const QMetaObject *Robot::metaObject() const
{
    return QObject::d_ptr->metaObject ? QObject::d_ptr->dynamicMetaObject() : &staticMetaObject;
}

void *Robot::qt_metacast(const char *_clname)
{
    if (!_clname) return nullptr;
    if (!strcmp(_clname, qt_meta_stringdata_Robot.stringdata0))
        return static_cast<void*>(this);
    return QObject::qt_metacast(_clname);
}

int Robot::qt_metacall(QMetaObject::Call _c, int _id, void **_a)
{
    _id = QObject::qt_metacall(_c, _id, _a);
    if (_id < 0)
        return _id;
    if (_c == QMetaObject::InvokeMetaMethod) {
        if (_id < 19)
            qt_static_metacall(this, _c, _id, _a);
        _id -= 19;
    } else if (_c == QMetaObject::RegisterMethodArgumentMetaType) {
        if (_id < 19)
            *reinterpret_cast<QMetaType *>(_a[0]) = QMetaType();
        _id -= 19;
    }
    return _id;
}

// SIGNAL 0
void Robot::seamDataReady(const QByteArray & _t1)
{
    void *_a[] = { nullptr, const_cast<void*>(reinterpret_cast<const void*>(std::addressof(_t1))) };
    QMetaObject::activate(this, &staticMetaObject, 0, _a);
}

// SIGNAL 1
void Robot::connectsuccess()
{
    QMetaObject::activate(this, &staticMetaObject, 1, nullptr);
}

// SIGNAL 2
void Robot::poseChecked()
{
    QMetaObject::activate(this, &staticMetaObject, 2, nullptr);
}

// SIGNAL 3
void Robot::armInstallFrameSet(float _t1)
{
    void *_a[] = { nullptr, const_cast<void*>(reinterpret_cast<const void*>(std::addressof(_t1))) };
    QMetaObject::activate(this, &staticMetaObject, 3, _a);
}

// SIGNAL 4
void Robot::heartbeatStatusChanged(bool _t1)
{
    void *_a[] = { nullptr, const_cast<void*>(reinterpret_cast<const void*>(std::addressof(_t1))) };
    QMetaObject::activate(this, &staticMetaObject, 4, _a);
}

// SIGNAL 5
void Robot::connectionQualityChanged(int _t1)
{
    void *_a[] = { nullptr, const_cast<void*>(reinterpret_cast<const void*>(std::addressof(_t1))) };
    QMetaObject::activate(this, &staticMetaObject, 5, _a);
}

// SIGNAL 6
void Robot::reconnectAttempt(int _t1, int _t2)
{
    void *_a[] = { nullptr, const_cast<void*>(reinterpret_cast<const void*>(std::addressof(_t1))), const_cast<void*>(reinterpret_cast<const void*>(std::addressof(_t2))) };
    QMetaObject::activate(this, &staticMetaObject, 6, _a);
}

// SIGNAL 7
void Robot::reconnectSuccess()
{
    QMetaObject::activate(this, &staticMetaObject, 7, nullptr);
}

// SIGNAL 8
void Robot::reconnectFailed()
{
    QMetaObject::activate(this, &staticMetaObject, 8, nullptr);
}

// SIGNAL 9
void Robot::heartbeatTimeout()
{
    QMetaObject::activate(this, &staticMetaObject, 9, nullptr);
}
QT_WARNING_POP
QT_END_MOC_NAMESPACE

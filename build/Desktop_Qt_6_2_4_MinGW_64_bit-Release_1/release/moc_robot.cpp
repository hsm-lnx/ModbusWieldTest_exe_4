/****************************************************************************
** Meta object code from reading C++ file 'robot.h'
**
** Created by: The Qt Meta Object Compiler version 68 (Qt 6.2.4)
**
** WARNING! All changes made in this file will be lost!
*****************************************************************************/

#include <memory>
#include "../../../Robot/robot.h"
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
    const uint offsetsAndSize[34];
    char stringdata0[191];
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
QT_MOC_LITERAL(90, 21), // "set_arm_install_frame"
QT_MOC_LITERAL(112, 6), // "float&"
QT_MOC_LITERAL(119, 16), // "sendBotDataToArm"
QT_MOC_LITERAL(136, 9), // "rm_pose_t"
QT_MOC_LITERAL(146, 1), // "c"
QT_MOC_LITERAL(148, 9), // "poseCheck"
QT_MOC_LITERAL(158, 11), // "sendTimeron"
QT_MOC_LITERAL(170, 12), // "sendTimeroff"
QT_MOC_LITERAL(183, 7) // "getPose"

    },
    "Robot\0seamDataReady\0\0data\0connectsuccess\0"
    "poseChecked\0armInstallFrameSet\0"
    "accumulated_angle\0set_arm_install_frame\0"
    "float&\0sendBotDataToArm\0rm_pose_t\0c\0"
    "poseCheck\0sendTimeron\0sendTimeroff\0"
    "getPose"
};
#undef QT_MOC_LITERAL

static const uint qt_meta_data_Robot[] = {

 // content:
      10,       // revision
       0,       // classname
       0,    0, // classinfo
      10,   14, // methods
       0,    0, // properties
       0,    0, // enums/sets
       0,    0, // constructors
       0,       // flags
       4,       // signalCount

 // signals: name, argc, parameters, tag, flags, initial metatype offsets
       1,    1,   74,    2, 0x06,    1 /* Public */,
       4,    0,   77,    2, 0x06,    3 /* Public */,
       5,    0,   78,    2, 0x06,    4 /* Public */,
       6,    1,   79,    2, 0x06,    5 /* Public */,

 // slots: name, argc, parameters, tag, flags, initial metatype offsets
       8,    1,   82,    2, 0x0a,    7 /* Public */,
      10,    1,   85,    2, 0x0a,    9 /* Public */,
      13,    0,   88,    2, 0x0a,   11 /* Public */,
      14,    0,   89,    2, 0x0a,   12 /* Public */,
      15,    0,   90,    2, 0x0a,   13 /* Public */,
      16,    0,   91,    2, 0x08,   14 /* Private */,

 // signals: parameters
    QMetaType::Void, QMetaType::QByteArray,    3,
    QMetaType::Void,
    QMetaType::Void,
    QMetaType::Void, QMetaType::Float,    7,

 // slots: parameters
    QMetaType::Bool, 0x80000000 | 9,    2,
    QMetaType::Void, 0x80000000 | 11,   12,
    QMetaType::Bool,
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
        case 4: { bool _r = _t->set_arm_install_frame((*reinterpret_cast< std::add_pointer_t<float&>>(_a[1])));
            if (_a[0]) *reinterpret_cast< bool*>(_a[0]) = std::move(_r); }  break;
        case 5: _t->sendBotDataToArm((*reinterpret_cast< std::add_pointer_t<rm_pose_t>>(_a[1]))); break;
        case 6: { bool _r = _t->poseCheck();
            if (_a[0]) *reinterpret_cast< bool*>(_a[0]) = std::move(_r); }  break;
        case 7: _t->sendTimeron(); break;
        case 8: _t->sendTimeroff(); break;
        case 9: _t->getPose(); break;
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
    }
}

const QMetaObject Robot::staticMetaObject = { {
    QMetaObject::SuperData::link<QObject::staticMetaObject>(),
    qt_meta_stringdata_Robot.offsetsAndSize,
    qt_meta_data_Robot,
    qt_static_metacall,
    nullptr,
qt_incomplete_metaTypeArray<qt_meta_stringdata_Robot_t
, QtPrivate::TypeAndForceComplete<Robot, std::true_type>, QtPrivate::TypeAndForceComplete<void, std::false_type>, QtPrivate::TypeAndForceComplete<const QByteArray &, std::false_type>, QtPrivate::TypeAndForceComplete<void, std::false_type>, QtPrivate::TypeAndForceComplete<void, std::false_type>, QtPrivate::TypeAndForceComplete<void, std::false_type>, QtPrivate::TypeAndForceComplete<float, std::false_type>
, QtPrivate::TypeAndForceComplete<bool, std::false_type>, QtPrivate::TypeAndForceComplete<float &, std::false_type>, QtPrivate::TypeAndForceComplete<void, std::false_type>, QtPrivate::TypeAndForceComplete<const rm_pose_t &, std::false_type>, QtPrivate::TypeAndForceComplete<bool, std::false_type>, QtPrivate::TypeAndForceComplete<void, std::false_type>, QtPrivate::TypeAndForceComplete<void, std::false_type>, QtPrivate::TypeAndForceComplete<void, std::false_type>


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
        if (_id < 10)
            qt_static_metacall(this, _c, _id, _a);
        _id -= 10;
    } else if (_c == QMetaObject::RegisterMethodArgumentMetaType) {
        if (_id < 10)
            *reinterpret_cast<QMetaType *>(_a[0]) = QMetaType();
        _id -= 10;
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
QT_WARNING_POP
QT_END_MOC_NAMESPACE

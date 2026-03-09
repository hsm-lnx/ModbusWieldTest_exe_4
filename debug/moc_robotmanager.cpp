/****************************************************************************
** Meta object code from reading C++ file 'robotmanager.h'
**
** Created by: The Qt Meta Object Compiler version 68 (Qt 6.2.4)
**
** WARNING! All changes made in this file will be lost!
*****************************************************************************/

#include <memory>
#include "../modules/robotmanager.h"
#include <QtCore/qbytearray.h>
#include <QtCore/qmetatype.h>
#if !defined(Q_MOC_OUTPUT_REVISION)
#error "The header file 'robotmanager.h' doesn't include <QObject>."
#elif Q_MOC_OUTPUT_REVISION != 68
#error "This file was generated using the moc from 6.2.4. It"
#error "cannot be used with the include files from this version of Qt."
#error "(The moc has changed too much.)"
#endif

QT_BEGIN_MOC_NAMESPACE
QT_WARNING_PUSH
QT_WARNING_DISABLE_DEPRECATED
struct qt_meta_stringdata_RobotManager_t {
    const uint offsetsAndSize[42];
    char stringdata0[249];
};
#define QT_MOC_LITERAL(ofs, len) \
    uint(offsetof(qt_meta_stringdata_RobotManager_t, stringdata0) + ofs), len 
static const qt_meta_stringdata_RobotManager_t qt_meta_stringdata_RobotManager = {
    {
QT_MOC_LITERAL(0, 12), // "RobotManager"
QT_MOC_LITERAL(13, 9), // "connected"
QT_MOC_LITERAL(23, 0), // ""
QT_MOC_LITERAL(24, 12), // "disconnected"
QT_MOC_LITERAL(37, 12), // "poseReceived"
QT_MOC_LITERAL(50, 9), // "rm_pose_t"
QT_MOC_LITERAL(60, 4), // "pose"
QT_MOC_LITERAL(65, 16), // "movementComplete"
QT_MOC_LITERAL(82, 13), // "seamDataReady"
QT_MOC_LITERAL(96, 4), // "data"
QT_MOC_LITERAL(101, 16), // "sendBotDataToArm"
QT_MOC_LITERAL(118, 11), // "sendTimeron"
QT_MOC_LITERAL(130, 12), // "sendTimeroff"
QT_MOC_LITERAL(143, 9), // "setVolumn"
QT_MOC_LITERAL(153, 5), // "value"
QT_MOC_LITERAL(159, 10), // "setMergeRa"
QT_MOC_LITERAL(170, 7), // "setLoop"
QT_MOC_LITERAL(178, 14), // "slot_connected"
QT_MOC_LITERAL(193, 17), // "slot_disconnected"
QT_MOC_LITERAL(211, 14), // "slot_readyRead"
QT_MOC_LITERAL(226, 22) // "slot_checkSpeedTimeout"

    },
    "RobotManager\0connected\0\0disconnected\0"
    "poseReceived\0rm_pose_t\0pose\0"
    "movementComplete\0seamDataReady\0data\0"
    "sendBotDataToArm\0sendTimeron\0sendTimeroff\0"
    "setVolumn\0value\0setMergeRa\0setLoop\0"
    "slot_connected\0slot_disconnected\0"
    "slot_readyRead\0slot_checkSpeedTimeout"
};
#undef QT_MOC_LITERAL

static const uint qt_meta_data_RobotManager[] = {

 // content:
      10,       // revision
       0,       // classname
       0,    0, // classinfo
      15,   14, // methods
       0,    0, // properties
       0,    0, // enums/sets
       0,    0, // constructors
       0,       // flags
      11,       // signalCount

 // signals: name, argc, parameters, tag, flags, initial metatype offsets
       1,    0,  104,    2, 0x06,    1 /* Public */,
       3,    0,  105,    2, 0x06,    2 /* Public */,
       4,    1,  106,    2, 0x06,    3 /* Public */,
       7,    0,  109,    2, 0x06,    5 /* Public */,
       8,    1,  110,    2, 0x06,    6 /* Public */,
      10,    1,  113,    2, 0x06,    8 /* Public */,
      11,    0,  116,    2, 0x06,   10 /* Public */,
      12,    0,  117,    2, 0x06,   11 /* Public */,
      13,    1,  118,    2, 0x06,   12 /* Public */,
      15,    1,  121,    2, 0x06,   14 /* Public */,
      16,    1,  124,    2, 0x06,   16 /* Public */,

 // slots: name, argc, parameters, tag, flags, initial metatype offsets
      17,    0,  127,    2, 0x08,   18 /* Private */,
      18,    0,  128,    2, 0x08,   19 /* Private */,
      19,    0,  129,    2, 0x08,   20 /* Private */,
      20,    0,  130,    2, 0x08,   21 /* Private */,

 // signals: parameters
    QMetaType::Void,
    QMetaType::Void,
    QMetaType::Void, 0x80000000 | 5,    6,
    QMetaType::Void,
    QMetaType::Void, QMetaType::QByteArray,    9,
    QMetaType::Void, 0x80000000 | 5,    6,
    QMetaType::Void,
    QMetaType::Void,
    QMetaType::Void, QMetaType::Int,   14,
    QMetaType::Void, QMetaType::Int,   14,
    QMetaType::Void, QMetaType::Int,   14,

 // slots: parameters
    QMetaType::Void,
    QMetaType::Void,
    QMetaType::Void,
    QMetaType::Void,

       0        // eod
};

void RobotManager::qt_static_metacall(QObject *_o, QMetaObject::Call _c, int _id, void **_a)
{
    if (_c == QMetaObject::InvokeMetaMethod) {
        auto *_t = static_cast<RobotManager *>(_o);
        (void)_t;
        switch (_id) {
        case 0: _t->connected(); break;
        case 1: _t->disconnected(); break;
        case 2: _t->poseReceived((*reinterpret_cast< std::add_pointer_t<rm_pose_t>>(_a[1]))); break;
        case 3: _t->movementComplete(); break;
        case 4: _t->seamDataReady((*reinterpret_cast< std::add_pointer_t<QByteArray>>(_a[1]))); break;
        case 5: _t->sendBotDataToArm((*reinterpret_cast< std::add_pointer_t<rm_pose_t>>(_a[1]))); break;
        case 6: _t->sendTimeron(); break;
        case 7: _t->sendTimeroff(); break;
        case 8: _t->setVolumn((*reinterpret_cast< std::add_pointer_t<int>>(_a[1]))); break;
        case 9: _t->setMergeRa((*reinterpret_cast< std::add_pointer_t<int>>(_a[1]))); break;
        case 10: _t->setLoop((*reinterpret_cast< std::add_pointer_t<int>>(_a[1]))); break;
        case 11: _t->slot_connected(); break;
        case 12: _t->slot_disconnected(); break;
        case 13: _t->slot_readyRead(); break;
        case 14: _t->slot_checkSpeedTimeout(); break;
        default: ;
        }
    } else if (_c == QMetaObject::IndexOfMethod) {
        int *result = reinterpret_cast<int *>(_a[0]);
        {
            using _t = void (RobotManager::*)();
            if (*reinterpret_cast<_t *>(_a[1]) == static_cast<_t>(&RobotManager::connected)) {
                *result = 0;
                return;
            }
        }
        {
            using _t = void (RobotManager::*)();
            if (*reinterpret_cast<_t *>(_a[1]) == static_cast<_t>(&RobotManager::disconnected)) {
                *result = 1;
                return;
            }
        }
        {
            using _t = void (RobotManager::*)(const rm_pose_t & );
            if (*reinterpret_cast<_t *>(_a[1]) == static_cast<_t>(&RobotManager::poseReceived)) {
                *result = 2;
                return;
            }
        }
        {
            using _t = void (RobotManager::*)();
            if (*reinterpret_cast<_t *>(_a[1]) == static_cast<_t>(&RobotManager::movementComplete)) {
                *result = 3;
                return;
            }
        }
        {
            using _t = void (RobotManager::*)(const QByteArray & );
            if (*reinterpret_cast<_t *>(_a[1]) == static_cast<_t>(&RobotManager::seamDataReady)) {
                *result = 4;
                return;
            }
        }
        {
            using _t = void (RobotManager::*)(const rm_pose_t & );
            if (*reinterpret_cast<_t *>(_a[1]) == static_cast<_t>(&RobotManager::sendBotDataToArm)) {
                *result = 5;
                return;
            }
        }
        {
            using _t = void (RobotManager::*)();
            if (*reinterpret_cast<_t *>(_a[1]) == static_cast<_t>(&RobotManager::sendTimeron)) {
                *result = 6;
                return;
            }
        }
        {
            using _t = void (RobotManager::*)();
            if (*reinterpret_cast<_t *>(_a[1]) == static_cast<_t>(&RobotManager::sendTimeroff)) {
                *result = 7;
                return;
            }
        }
        {
            using _t = void (RobotManager::*)(int );
            if (*reinterpret_cast<_t *>(_a[1]) == static_cast<_t>(&RobotManager::setVolumn)) {
                *result = 8;
                return;
            }
        }
        {
            using _t = void (RobotManager::*)(int );
            if (*reinterpret_cast<_t *>(_a[1]) == static_cast<_t>(&RobotManager::setMergeRa)) {
                *result = 9;
                return;
            }
        }
        {
            using _t = void (RobotManager::*)(int );
            if (*reinterpret_cast<_t *>(_a[1]) == static_cast<_t>(&RobotManager::setLoop)) {
                *result = 10;
                return;
            }
        }
    }
}

const QMetaObject RobotManager::staticMetaObject = { {
    QMetaObject::SuperData::link<QObject::staticMetaObject>(),
    qt_meta_stringdata_RobotManager.offsetsAndSize,
    qt_meta_data_RobotManager,
    qt_static_metacall,
    nullptr,
qt_incomplete_metaTypeArray<qt_meta_stringdata_RobotManager_t
, QtPrivate::TypeAndForceComplete<RobotManager, std::true_type>, QtPrivate::TypeAndForceComplete<void, std::false_type>, QtPrivate::TypeAndForceComplete<void, std::false_type>, QtPrivate::TypeAndForceComplete<void, std::false_type>, QtPrivate::TypeAndForceComplete<const rm_pose_t &, std::false_type>, QtPrivate::TypeAndForceComplete<void, std::false_type>, QtPrivate::TypeAndForceComplete<void, std::false_type>, QtPrivate::TypeAndForceComplete<const QByteArray &, std::false_type>, QtPrivate::TypeAndForceComplete<void, std::false_type>, QtPrivate::TypeAndForceComplete<const rm_pose_t &, std::false_type>, QtPrivate::TypeAndForceComplete<void, std::false_type>, QtPrivate::TypeAndForceComplete<void, std::false_type>, QtPrivate::TypeAndForceComplete<void, std::false_type>, QtPrivate::TypeAndForceComplete<int, std::false_type>, QtPrivate::TypeAndForceComplete<void, std::false_type>, QtPrivate::TypeAndForceComplete<int, std::false_type>, QtPrivate::TypeAndForceComplete<void, std::false_type>, QtPrivate::TypeAndForceComplete<int, std::false_type>
, QtPrivate::TypeAndForceComplete<void, std::false_type>, QtPrivate::TypeAndForceComplete<void, std::false_type>, QtPrivate::TypeAndForceComplete<void, std::false_type>, QtPrivate::TypeAndForceComplete<void, std::false_type>


>,
    nullptr
} };


const QMetaObject *RobotManager::metaObject() const
{
    return QObject::d_ptr->metaObject ? QObject::d_ptr->dynamicMetaObject() : &staticMetaObject;
}

void *RobotManager::qt_metacast(const char *_clname)
{
    if (!_clname) return nullptr;
    if (!strcmp(_clname, qt_meta_stringdata_RobotManager.stringdata0))
        return static_cast<void*>(this);
    return QObject::qt_metacast(_clname);
}

int RobotManager::qt_metacall(QMetaObject::Call _c, int _id, void **_a)
{
    _id = QObject::qt_metacall(_c, _id, _a);
    if (_id < 0)
        return _id;
    if (_c == QMetaObject::InvokeMetaMethod) {
        if (_id < 15)
            qt_static_metacall(this, _c, _id, _a);
        _id -= 15;
    } else if (_c == QMetaObject::RegisterMethodArgumentMetaType) {
        if (_id < 15)
            *reinterpret_cast<QMetaType *>(_a[0]) = QMetaType();
        _id -= 15;
    }
    return _id;
}

// SIGNAL 0
void RobotManager::connected()
{
    QMetaObject::activate(this, &staticMetaObject, 0, nullptr);
}

// SIGNAL 1
void RobotManager::disconnected()
{
    QMetaObject::activate(this, &staticMetaObject, 1, nullptr);
}

// SIGNAL 2
void RobotManager::poseReceived(const rm_pose_t & _t1)
{
    void *_a[] = { nullptr, const_cast<void*>(reinterpret_cast<const void*>(std::addressof(_t1))) };
    QMetaObject::activate(this, &staticMetaObject, 2, _a);
}

// SIGNAL 3
void RobotManager::movementComplete()
{
    QMetaObject::activate(this, &staticMetaObject, 3, nullptr);
}

// SIGNAL 4
void RobotManager::seamDataReady(const QByteArray & _t1)
{
    void *_a[] = { nullptr, const_cast<void*>(reinterpret_cast<const void*>(std::addressof(_t1))) };
    QMetaObject::activate(this, &staticMetaObject, 4, _a);
}

// SIGNAL 5
void RobotManager::sendBotDataToArm(const rm_pose_t & _t1)
{
    void *_a[] = { nullptr, const_cast<void*>(reinterpret_cast<const void*>(std::addressof(_t1))) };
    QMetaObject::activate(this, &staticMetaObject, 5, _a);
}

// SIGNAL 6
void RobotManager::sendTimeron()
{
    QMetaObject::activate(this, &staticMetaObject, 6, nullptr);
}

// SIGNAL 7
void RobotManager::sendTimeroff()
{
    QMetaObject::activate(this, &staticMetaObject, 7, nullptr);
}

// SIGNAL 8
void RobotManager::setVolumn(int _t1)
{
    void *_a[] = { nullptr, const_cast<void*>(reinterpret_cast<const void*>(std::addressof(_t1))) };
    QMetaObject::activate(this, &staticMetaObject, 8, _a);
}

// SIGNAL 9
void RobotManager::setMergeRa(int _t1)
{
    void *_a[] = { nullptr, const_cast<void*>(reinterpret_cast<const void*>(std::addressof(_t1))) };
    QMetaObject::activate(this, &staticMetaObject, 9, _a);
}

// SIGNAL 10
void RobotManager::setLoop(int _t1)
{
    void *_a[] = { nullptr, const_cast<void*>(reinterpret_cast<const void*>(std::addressof(_t1))) };
    QMetaObject::activate(this, &staticMetaObject, 10, _a);
}
QT_WARNING_POP
QT_END_MOC_NAMESPACE

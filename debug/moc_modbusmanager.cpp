/****************************************************************************
** Meta object code from reading C++ file 'modbusmanager.h'
**
** Created by: The Qt Meta Object Compiler version 68 (Qt 6.2.4)
**
** WARNING! All changes made in this file will be lost!
*****************************************************************************/

#include <memory>
#include "../modules/modbusmanager.h"
#include <QtCore/qbytearray.h>
#include <QtCore/qmetatype.h>
#include <QtCore/QList>
#if !defined(Q_MOC_OUTPUT_REVISION)
#error "The header file 'modbusmanager.h' doesn't include <QObject>."
#elif Q_MOC_OUTPUT_REVISION != 68
#error "This file was generated using the moc from 6.2.4. It"
#error "cannot be used with the include files from this version of Qt."
#error "(The moc has changed too much.)"
#endif

QT_BEGIN_MOC_NAMESPACE
QT_WARNING_PUSH
QT_WARNING_DISABLE_DEPRECATED
struct qt_meta_stringdata_ModbusManager_t {
    const uint offsetsAndSize[48];
    char stringdata0[387];
};
#define QT_MOC_LITERAL(ofs, len) \
    uint(offsetof(qt_meta_stringdata_ModbusManager_t, stringdata0) + ofs), len 
static const qt_meta_stringdata_ModbusManager_t qt_meta_stringdata_ModbusManager = {
    {
QT_MOC_LITERAL(0, 13), // "ModbusManager"
QT_MOC_LITERAL(14, 9), // "connected"
QT_MOC_LITERAL(24, 0), // ""
QT_MOC_LITERAL(25, 12), // "disconnected"
QT_MOC_LITERAL(38, 24), // "connectionQualityChanged"
QT_MOC_LITERAL(63, 17), // "ConnectionQuality"
QT_MOC_LITERAL(81, 7), // "quality"
QT_MOC_LITERAL(89, 16), // "heartbeatTimeout"
QT_MOC_LITERAL(106, 16), // "reconnectAttempt"
QT_MOC_LITERAL(123, 7), // "attempt"
QT_MOC_LITERAL(131, 11), // "maxAttempts"
QT_MOC_LITERAL(143, 16), // "reconnectSuccess"
QT_MOC_LITERAL(160, 15), // "reconnectFailed"
QT_MOC_LITERAL(176, 17), // "readCoilsReceived"
QT_MOC_LITERAL(194, 14), // "QList<quint16>"
QT_MOC_LITERAL(209, 4), // "data"
QT_MOC_LITERAL(214, 21), // "readRegistersReceived"
QT_MOC_LITERAL(236, 17), // "slot_stateChanged"
QT_MOC_LITERAL(254, 19), // "slot_readReadyCoils"
QT_MOC_LITERAL(274, 23), // "slot_readReadyRegisters"
QT_MOC_LITERAL(298, 21), // "slot_keepAliveTimeout"
QT_MOC_LITERAL(320, 22), // "slot_heartbeatResponse"
QT_MOC_LITERAL(343, 21), // "slot_heartbeatTimeout"
QT_MOC_LITERAL(365, 21) // "slot_reconnectTimeout"

    },
    "ModbusManager\0connected\0\0disconnected\0"
    "connectionQualityChanged\0ConnectionQuality\0"
    "quality\0heartbeatTimeout\0reconnectAttempt\0"
    "attempt\0maxAttempts\0reconnectSuccess\0"
    "reconnectFailed\0readCoilsReceived\0"
    "QList<quint16>\0data\0readRegistersReceived\0"
    "slot_stateChanged\0slot_readReadyCoils\0"
    "slot_readReadyRegisters\0slot_keepAliveTimeout\0"
    "slot_heartbeatResponse\0slot_heartbeatTimeout\0"
    "slot_reconnectTimeout"
};
#undef QT_MOC_LITERAL

static const uint qt_meta_data_ModbusManager[] = {

 // content:
      10,       // revision
       0,       // classname
       0,    0, // classinfo
      16,   14, // methods
       0,    0, // properties
       0,    0, // enums/sets
       0,    0, // constructors
       0,       // flags
       9,       // signalCount

 // signals: name, argc, parameters, tag, flags, initial metatype offsets
       1,    0,  110,    2, 0x06,    1 /* Public */,
       3,    0,  111,    2, 0x06,    2 /* Public */,
       4,    1,  112,    2, 0x06,    3 /* Public */,
       7,    0,  115,    2, 0x06,    5 /* Public */,
       8,    2,  116,    2, 0x06,    6 /* Public */,
      11,    0,  121,    2, 0x06,    9 /* Public */,
      12,    0,  122,    2, 0x06,   10 /* Public */,
      13,    1,  123,    2, 0x06,   11 /* Public */,
      16,    1,  126,    2, 0x06,   13 /* Public */,

 // slots: name, argc, parameters, tag, flags, initial metatype offsets
      17,    0,  129,    2, 0x08,   15 /* Private */,
      18,    0,  130,    2, 0x08,   16 /* Private */,
      19,    0,  131,    2, 0x08,   17 /* Private */,
      20,    0,  132,    2, 0x08,   18 /* Private */,
      21,    0,  133,    2, 0x08,   19 /* Private */,
      22,    0,  134,    2, 0x08,   20 /* Private */,
      23,    0,  135,    2, 0x08,   21 /* Private */,

 // signals: parameters
    QMetaType::Void,
    QMetaType::Void,
    QMetaType::Void, 0x80000000 | 5,    6,
    QMetaType::Void,
    QMetaType::Void, QMetaType::Int, QMetaType::Int,    9,   10,
    QMetaType::Void,
    QMetaType::Void,
    QMetaType::Void, 0x80000000 | 14,   15,
    QMetaType::Void, 0x80000000 | 14,   15,

 // slots: parameters
    QMetaType::Void,
    QMetaType::Void,
    QMetaType::Void,
    QMetaType::Void,
    QMetaType::Void,
    QMetaType::Void,
    QMetaType::Void,

       0        // eod
};

void ModbusManager::qt_static_metacall(QObject *_o, QMetaObject::Call _c, int _id, void **_a)
{
    if (_c == QMetaObject::InvokeMetaMethod) {
        auto *_t = static_cast<ModbusManager *>(_o);
        (void)_t;
        switch (_id) {
        case 0: _t->connected(); break;
        case 1: _t->disconnected(); break;
        case 2: _t->connectionQualityChanged((*reinterpret_cast< std::add_pointer_t<ConnectionQuality>>(_a[1]))); break;
        case 3: _t->heartbeatTimeout(); break;
        case 4: _t->reconnectAttempt((*reinterpret_cast< std::add_pointer_t<int>>(_a[1])),(*reinterpret_cast< std::add_pointer_t<int>>(_a[2]))); break;
        case 5: _t->reconnectSuccess(); break;
        case 6: _t->reconnectFailed(); break;
        case 7: _t->readCoilsReceived((*reinterpret_cast< std::add_pointer_t<QList<quint16>>>(_a[1]))); break;
        case 8: _t->readRegistersReceived((*reinterpret_cast< std::add_pointer_t<QList<quint16>>>(_a[1]))); break;
        case 9: _t->slot_stateChanged(); break;
        case 10: _t->slot_readReadyCoils(); break;
        case 11: _t->slot_readReadyRegisters(); break;
        case 12: _t->slot_keepAliveTimeout(); break;
        case 13: _t->slot_heartbeatResponse(); break;
        case 14: _t->slot_heartbeatTimeout(); break;
        case 15: _t->slot_reconnectTimeout(); break;
        default: ;
        }
    } else if (_c == QMetaObject::RegisterMethodArgumentMetaType) {
        switch (_id) {
        default: *reinterpret_cast<QMetaType *>(_a[0]) = QMetaType(); break;
        case 7:
            switch (*reinterpret_cast<int*>(_a[1])) {
            default: *reinterpret_cast<QMetaType *>(_a[0]) = QMetaType(); break;
            case 0:
                *reinterpret_cast<QMetaType *>(_a[0]) = QMetaType::fromType< QList<quint16> >(); break;
            }
            break;
        case 8:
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
            using _t = void (ModbusManager::*)();
            if (*reinterpret_cast<_t *>(_a[1]) == static_cast<_t>(&ModbusManager::connected)) {
                *result = 0;
                return;
            }
        }
        {
            using _t = void (ModbusManager::*)();
            if (*reinterpret_cast<_t *>(_a[1]) == static_cast<_t>(&ModbusManager::disconnected)) {
                *result = 1;
                return;
            }
        }
        {
            using _t = void (ModbusManager::*)(const ConnectionQuality & );
            if (*reinterpret_cast<_t *>(_a[1]) == static_cast<_t>(&ModbusManager::connectionQualityChanged)) {
                *result = 2;
                return;
            }
        }
        {
            using _t = void (ModbusManager::*)();
            if (*reinterpret_cast<_t *>(_a[1]) == static_cast<_t>(&ModbusManager::heartbeatTimeout)) {
                *result = 3;
                return;
            }
        }
        {
            using _t = void (ModbusManager::*)(int , int );
            if (*reinterpret_cast<_t *>(_a[1]) == static_cast<_t>(&ModbusManager::reconnectAttempt)) {
                *result = 4;
                return;
            }
        }
        {
            using _t = void (ModbusManager::*)();
            if (*reinterpret_cast<_t *>(_a[1]) == static_cast<_t>(&ModbusManager::reconnectSuccess)) {
                *result = 5;
                return;
            }
        }
        {
            using _t = void (ModbusManager::*)();
            if (*reinterpret_cast<_t *>(_a[1]) == static_cast<_t>(&ModbusManager::reconnectFailed)) {
                *result = 6;
                return;
            }
        }
        {
            using _t = void (ModbusManager::*)(QVector<quint16> );
            if (*reinterpret_cast<_t *>(_a[1]) == static_cast<_t>(&ModbusManager::readCoilsReceived)) {
                *result = 7;
                return;
            }
        }
        {
            using _t = void (ModbusManager::*)(QVector<quint16> );
            if (*reinterpret_cast<_t *>(_a[1]) == static_cast<_t>(&ModbusManager::readRegistersReceived)) {
                *result = 8;
                return;
            }
        }
    }
}

const QMetaObject ModbusManager::staticMetaObject = { {
    QMetaObject::SuperData::link<QObject::staticMetaObject>(),
    qt_meta_stringdata_ModbusManager.offsetsAndSize,
    qt_meta_data_ModbusManager,
    qt_static_metacall,
    nullptr,
qt_incomplete_metaTypeArray<qt_meta_stringdata_ModbusManager_t
, QtPrivate::TypeAndForceComplete<ModbusManager, std::true_type>, QtPrivate::TypeAndForceComplete<void, std::false_type>, QtPrivate::TypeAndForceComplete<void, std::false_type>, QtPrivate::TypeAndForceComplete<void, std::false_type>, QtPrivate::TypeAndForceComplete<const ConnectionQuality &, std::false_type>, QtPrivate::TypeAndForceComplete<void, std::false_type>, QtPrivate::TypeAndForceComplete<void, std::false_type>, QtPrivate::TypeAndForceComplete<int, std::false_type>, QtPrivate::TypeAndForceComplete<int, std::false_type>, QtPrivate::TypeAndForceComplete<void, std::false_type>, QtPrivate::TypeAndForceComplete<void, std::false_type>, QtPrivate::TypeAndForceComplete<void, std::false_type>, QtPrivate::TypeAndForceComplete<QVector<quint16>, std::false_type>, QtPrivate::TypeAndForceComplete<void, std::false_type>, QtPrivate::TypeAndForceComplete<QVector<quint16>, std::false_type>
, QtPrivate::TypeAndForceComplete<void, std::false_type>, QtPrivate::TypeAndForceComplete<void, std::false_type>, QtPrivate::TypeAndForceComplete<void, std::false_type>, QtPrivate::TypeAndForceComplete<void, std::false_type>, QtPrivate::TypeAndForceComplete<void, std::false_type>, QtPrivate::TypeAndForceComplete<void, std::false_type>, QtPrivate::TypeAndForceComplete<void, std::false_type>


>,
    nullptr
} };


const QMetaObject *ModbusManager::metaObject() const
{
    return QObject::d_ptr->metaObject ? QObject::d_ptr->dynamicMetaObject() : &staticMetaObject;
}

void *ModbusManager::qt_metacast(const char *_clname)
{
    if (!_clname) return nullptr;
    if (!strcmp(_clname, qt_meta_stringdata_ModbusManager.stringdata0))
        return static_cast<void*>(this);
    return QObject::qt_metacast(_clname);
}

int ModbusManager::qt_metacall(QMetaObject::Call _c, int _id, void **_a)
{
    _id = QObject::qt_metacall(_c, _id, _a);
    if (_id < 0)
        return _id;
    if (_c == QMetaObject::InvokeMetaMethod) {
        if (_id < 16)
            qt_static_metacall(this, _c, _id, _a);
        _id -= 16;
    } else if (_c == QMetaObject::RegisterMethodArgumentMetaType) {
        if (_id < 16)
            qt_static_metacall(this, _c, _id, _a);
        _id -= 16;
    }
    return _id;
}

// SIGNAL 0
void ModbusManager::connected()
{
    QMetaObject::activate(this, &staticMetaObject, 0, nullptr);
}

// SIGNAL 1
void ModbusManager::disconnected()
{
    QMetaObject::activate(this, &staticMetaObject, 1, nullptr);
}

// SIGNAL 2
void ModbusManager::connectionQualityChanged(const ConnectionQuality & _t1)
{
    void *_a[] = { nullptr, const_cast<void*>(reinterpret_cast<const void*>(std::addressof(_t1))) };
    QMetaObject::activate(this, &staticMetaObject, 2, _a);
}

// SIGNAL 3
void ModbusManager::heartbeatTimeout()
{
    QMetaObject::activate(this, &staticMetaObject, 3, nullptr);
}

// SIGNAL 4
void ModbusManager::reconnectAttempt(int _t1, int _t2)
{
    void *_a[] = { nullptr, const_cast<void*>(reinterpret_cast<const void*>(std::addressof(_t1))), const_cast<void*>(reinterpret_cast<const void*>(std::addressof(_t2))) };
    QMetaObject::activate(this, &staticMetaObject, 4, _a);
}

// SIGNAL 5
void ModbusManager::reconnectSuccess()
{
    QMetaObject::activate(this, &staticMetaObject, 5, nullptr);
}

// SIGNAL 6
void ModbusManager::reconnectFailed()
{
    QMetaObject::activate(this, &staticMetaObject, 6, nullptr);
}

// SIGNAL 7
void ModbusManager::readCoilsReceived(QVector<quint16> _t1)
{
    void *_a[] = { nullptr, const_cast<void*>(reinterpret_cast<const void*>(std::addressof(_t1))) };
    QMetaObject::activate(this, &staticMetaObject, 7, _a);
}

// SIGNAL 8
void ModbusManager::readRegistersReceived(QVector<quint16> _t1)
{
    void *_a[] = { nullptr, const_cast<void*>(reinterpret_cast<const void*>(std::addressof(_t1))) };
    QMetaObject::activate(this, &staticMetaObject, 8, _a);
}
QT_WARNING_POP
QT_END_MOC_NAMESPACE

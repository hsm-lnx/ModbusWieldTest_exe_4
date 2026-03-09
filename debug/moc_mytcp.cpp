/****************************************************************************
** Meta object code from reading C++ file 'mytcp.h'
**
** Created by: The Qt Meta Object Compiler version 68 (Qt 6.2.4)
**
** WARNING! All changes made in this file will be lost!
*****************************************************************************/

#include <memory>
#include "../mytcp/mytcp.h"
#include <QtCore/qbytearray.h>
#include <QtCore/qmetatype.h>
#include <QtCore/QList>
#if !defined(Q_MOC_OUTPUT_REVISION)
#error "The header file 'mytcp.h' doesn't include <QObject>."
#elif Q_MOC_OUTPUT_REVISION != 68
#error "This file was generated using the moc from 6.2.4. It"
#error "cannot be used with the include files from this version of Qt."
#error "(The moc has changed too much.)"
#endif

QT_BEGIN_MOC_NAMESPACE
QT_WARNING_PUSH
QT_WARNING_DISABLE_DEPRECATED
struct qt_meta_stringdata_ModbusTCP_t {
    const uint offsetsAndSize[50];
    char stringdata0[433];
};
#define QT_MOC_LITERAL(ofs, len) \
    uint(offsetof(qt_meta_stringdata_ModbusTCP_t, stringdata0) + ofs), len 
static const qt_meta_stringdata_ModbusTCP_t qt_meta_stringdata_ModbusTCP = {
    {
QT_MOC_LITERAL(0, 9), // "ModbusTCP"
QT_MOC_LITERAL(10, 19), // "signal_stateChanged"
QT_MOC_LITERAL(30, 0), // ""
QT_MOC_LITERAL(31, 5), // "flags"
QT_MOC_LITERAL(37, 31), // "signal_connectionQualityChanged"
QT_MOC_LITERAL(69, 17), // "ConnectionQuality"
QT_MOC_LITERAL(87, 7), // "quality"
QT_MOC_LITERAL(95, 23), // "signal_heartbeatTimeout"
QT_MOC_LITERAL(119, 23), // "signal_reconnectAttempt"
QT_MOC_LITERAL(143, 7), // "attempt"
QT_MOC_LITERAL(151, 11), // "maxAttempts"
QT_MOC_LITERAL(163, 23), // "signal_reconnectSuccess"
QT_MOC_LITERAL(187, 22), // "signal_reconnectFailed"
QT_MOC_LITERAL(210, 16), // "signal_readCoils"
QT_MOC_LITERAL(227, 14), // "QList<quint16>"
QT_MOC_LITERAL(242, 8), // "vAllData"
QT_MOC_LITERAL(251, 20), // "signal_readRegisters"
QT_MOC_LITERAL(272, 9), // "valueList"
QT_MOC_LITERAL(282, 17), // "slot_stateChanged"
QT_MOC_LITERAL(300, 19), // "slot_readReadyCoils"
QT_MOC_LITERAL(320, 23), // "slot_readReadyRegisters"
QT_MOC_LITERAL(344, 21), // "slot_keepAliveTimeout"
QT_MOC_LITERAL(366, 22), // "slot_heartbeatResponse"
QT_MOC_LITERAL(389, 21), // "slot_heartbeatTimeout"
QT_MOC_LITERAL(411, 21) // "slot_reconnectTimeout"

    },
    "ModbusTCP\0signal_stateChanged\0\0flags\0"
    "signal_connectionQualityChanged\0"
    "ConnectionQuality\0quality\0"
    "signal_heartbeatTimeout\0signal_reconnectAttempt\0"
    "attempt\0maxAttempts\0signal_reconnectSuccess\0"
    "signal_reconnectFailed\0signal_readCoils\0"
    "QList<quint16>\0vAllData\0signal_readRegisters\0"
    "valueList\0slot_stateChanged\0"
    "slot_readReadyCoils\0slot_readReadyRegisters\0"
    "slot_keepAliveTimeout\0slot_heartbeatResponse\0"
    "slot_heartbeatTimeout\0slot_reconnectTimeout"
};
#undef QT_MOC_LITERAL

static const uint qt_meta_data_ModbusTCP[] = {

 // content:
      10,       // revision
       0,       // classname
       0,    0, // classinfo
      15,   14, // methods
       0,    0, // properties
       0,    0, // enums/sets
       0,    0, // constructors
       0,       // flags
       8,       // signalCount

 // signals: name, argc, parameters, tag, flags, initial metatype offsets
       1,    1,  104,    2, 0x06,    1 /* Public */,
       4,    1,  107,    2, 0x06,    3 /* Public */,
       7,    0,  110,    2, 0x06,    5 /* Public */,
       8,    2,  111,    2, 0x06,    6 /* Public */,
      11,    0,  116,    2, 0x06,    9 /* Public */,
      12,    0,  117,    2, 0x06,   10 /* Public */,
      13,    1,  118,    2, 0x06,   11 /* Public */,
      16,    1,  121,    2, 0x06,   13 /* Public */,

 // slots: name, argc, parameters, tag, flags, initial metatype offsets
      18,    0,  124,    2, 0x08,   15 /* Private */,
      19,    0,  125,    2, 0x08,   16 /* Private */,
      20,    0,  126,    2, 0x08,   17 /* Private */,
      21,    0,  127,    2, 0x08,   18 /* Private */,
      22,    0,  128,    2, 0x08,   19 /* Private */,
      23,    0,  129,    2, 0x08,   20 /* Private */,
      24,    0,  130,    2, 0x08,   21 /* Private */,

 // signals: parameters
    QMetaType::Void, QMetaType::Bool,    3,
    QMetaType::Void, 0x80000000 | 5,    6,
    QMetaType::Void,
    QMetaType::Void, QMetaType::Int, QMetaType::Int,    9,   10,
    QMetaType::Void,
    QMetaType::Void,
    QMetaType::Void, 0x80000000 | 14,   15,
    QMetaType::Void, 0x80000000 | 14,   17,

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

void ModbusTCP::qt_static_metacall(QObject *_o, QMetaObject::Call _c, int _id, void **_a)
{
    if (_c == QMetaObject::InvokeMetaMethod) {
        auto *_t = static_cast<ModbusTCP *>(_o);
        (void)_t;
        switch (_id) {
        case 0: _t->signal_stateChanged((*reinterpret_cast< std::add_pointer_t<bool>>(_a[1]))); break;
        case 1: _t->signal_connectionQualityChanged((*reinterpret_cast< std::add_pointer_t<ConnectionQuality>>(_a[1]))); break;
        case 2: _t->signal_heartbeatTimeout(); break;
        case 3: _t->signal_reconnectAttempt((*reinterpret_cast< std::add_pointer_t<int>>(_a[1])),(*reinterpret_cast< std::add_pointer_t<int>>(_a[2]))); break;
        case 4: _t->signal_reconnectSuccess(); break;
        case 5: _t->signal_reconnectFailed(); break;
        case 6: _t->signal_readCoils((*reinterpret_cast< std::add_pointer_t<QList<quint16>>>(_a[1]))); break;
        case 7: _t->signal_readRegisters((*reinterpret_cast< std::add_pointer_t<QList<quint16>>>(_a[1]))); break;
        case 8: _t->slot_stateChanged(); break;
        case 9: _t->slot_readReadyCoils(); break;
        case 10: _t->slot_readReadyRegisters(); break;
        case 11: _t->slot_keepAliveTimeout(); break;
        case 12: _t->slot_heartbeatResponse(); break;
        case 13: _t->slot_heartbeatTimeout(); break;
        case 14: _t->slot_reconnectTimeout(); break;
        default: ;
        }
    } else if (_c == QMetaObject::RegisterMethodArgumentMetaType) {
        switch (_id) {
        default: *reinterpret_cast<QMetaType *>(_a[0]) = QMetaType(); break;
        case 6:
            switch (*reinterpret_cast<int*>(_a[1])) {
            default: *reinterpret_cast<QMetaType *>(_a[0]) = QMetaType(); break;
            case 0:
                *reinterpret_cast<QMetaType *>(_a[0]) = QMetaType::fromType< QList<quint16> >(); break;
            }
            break;
        case 7:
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
            using _t = void (ModbusTCP::*)(bool );
            if (*reinterpret_cast<_t *>(_a[1]) == static_cast<_t>(&ModbusTCP::signal_stateChanged)) {
                *result = 0;
                return;
            }
        }
        {
            using _t = void (ModbusTCP::*)(const ConnectionQuality & );
            if (*reinterpret_cast<_t *>(_a[1]) == static_cast<_t>(&ModbusTCP::signal_connectionQualityChanged)) {
                *result = 1;
                return;
            }
        }
        {
            using _t = void (ModbusTCP::*)();
            if (*reinterpret_cast<_t *>(_a[1]) == static_cast<_t>(&ModbusTCP::signal_heartbeatTimeout)) {
                *result = 2;
                return;
            }
        }
        {
            using _t = void (ModbusTCP::*)(int , int );
            if (*reinterpret_cast<_t *>(_a[1]) == static_cast<_t>(&ModbusTCP::signal_reconnectAttempt)) {
                *result = 3;
                return;
            }
        }
        {
            using _t = void (ModbusTCP::*)();
            if (*reinterpret_cast<_t *>(_a[1]) == static_cast<_t>(&ModbusTCP::signal_reconnectSuccess)) {
                *result = 4;
                return;
            }
        }
        {
            using _t = void (ModbusTCP::*)();
            if (*reinterpret_cast<_t *>(_a[1]) == static_cast<_t>(&ModbusTCP::signal_reconnectFailed)) {
                *result = 5;
                return;
            }
        }
        {
            using _t = void (ModbusTCP::*)(QVector<quint16> );
            if (*reinterpret_cast<_t *>(_a[1]) == static_cast<_t>(&ModbusTCP::signal_readCoils)) {
                *result = 6;
                return;
            }
        }
        {
            using _t = void (ModbusTCP::*)(QVector<quint16> );
            if (*reinterpret_cast<_t *>(_a[1]) == static_cast<_t>(&ModbusTCP::signal_readRegisters)) {
                *result = 7;
                return;
            }
        }
    }
}

const QMetaObject ModbusTCP::staticMetaObject = { {
    QMetaObject::SuperData::link<QObject::staticMetaObject>(),
    qt_meta_stringdata_ModbusTCP.offsetsAndSize,
    qt_meta_data_ModbusTCP,
    qt_static_metacall,
    nullptr,
qt_incomplete_metaTypeArray<qt_meta_stringdata_ModbusTCP_t
, QtPrivate::TypeAndForceComplete<ModbusTCP, std::true_type>, QtPrivate::TypeAndForceComplete<void, std::false_type>, QtPrivate::TypeAndForceComplete<bool, std::false_type>, QtPrivate::TypeAndForceComplete<void, std::false_type>, QtPrivate::TypeAndForceComplete<const ConnectionQuality &, std::false_type>, QtPrivate::TypeAndForceComplete<void, std::false_type>, QtPrivate::TypeAndForceComplete<void, std::false_type>, QtPrivate::TypeAndForceComplete<int, std::false_type>, QtPrivate::TypeAndForceComplete<int, std::false_type>, QtPrivate::TypeAndForceComplete<void, std::false_type>, QtPrivate::TypeAndForceComplete<void, std::false_type>, QtPrivate::TypeAndForceComplete<void, std::false_type>, QtPrivate::TypeAndForceComplete<QVector<quint16>, std::false_type>, QtPrivate::TypeAndForceComplete<void, std::false_type>, QtPrivate::TypeAndForceComplete<QVector<quint16>, std::false_type>
, QtPrivate::TypeAndForceComplete<void, std::false_type>, QtPrivate::TypeAndForceComplete<void, std::false_type>, QtPrivate::TypeAndForceComplete<void, std::false_type>, QtPrivate::TypeAndForceComplete<void, std::false_type>, QtPrivate::TypeAndForceComplete<void, std::false_type>, QtPrivate::TypeAndForceComplete<void, std::false_type>, QtPrivate::TypeAndForceComplete<void, std::false_type>


>,
    nullptr
} };


const QMetaObject *ModbusTCP::metaObject() const
{
    return QObject::d_ptr->metaObject ? QObject::d_ptr->dynamicMetaObject() : &staticMetaObject;
}

void *ModbusTCP::qt_metacast(const char *_clname)
{
    if (!_clname) return nullptr;
    if (!strcmp(_clname, qt_meta_stringdata_ModbusTCP.stringdata0))
        return static_cast<void*>(this);
    return QObject::qt_metacast(_clname);
}

int ModbusTCP::qt_metacall(QMetaObject::Call _c, int _id, void **_a)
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
            qt_static_metacall(this, _c, _id, _a);
        _id -= 15;
    }
    return _id;
}

// SIGNAL 0
void ModbusTCP::signal_stateChanged(bool _t1)
{
    void *_a[] = { nullptr, const_cast<void*>(reinterpret_cast<const void*>(std::addressof(_t1))) };
    QMetaObject::activate(this, &staticMetaObject, 0, _a);
}

// SIGNAL 1
void ModbusTCP::signal_connectionQualityChanged(const ConnectionQuality & _t1)
{
    void *_a[] = { nullptr, const_cast<void*>(reinterpret_cast<const void*>(std::addressof(_t1))) };
    QMetaObject::activate(this, &staticMetaObject, 1, _a);
}

// SIGNAL 2
void ModbusTCP::signal_heartbeatTimeout()
{
    QMetaObject::activate(this, &staticMetaObject, 2, nullptr);
}

// SIGNAL 3
void ModbusTCP::signal_reconnectAttempt(int _t1, int _t2)
{
    void *_a[] = { nullptr, const_cast<void*>(reinterpret_cast<const void*>(std::addressof(_t1))), const_cast<void*>(reinterpret_cast<const void*>(std::addressof(_t2))) };
    QMetaObject::activate(this, &staticMetaObject, 3, _a);
}

// SIGNAL 4
void ModbusTCP::signal_reconnectSuccess()
{
    QMetaObject::activate(this, &staticMetaObject, 4, nullptr);
}

// SIGNAL 5
void ModbusTCP::signal_reconnectFailed()
{
    QMetaObject::activate(this, &staticMetaObject, 5, nullptr);
}

// SIGNAL 6
void ModbusTCP::signal_readCoils(QVector<quint16> _t1)
{
    void *_a[] = { nullptr, const_cast<void*>(reinterpret_cast<const void*>(std::addressof(_t1))) };
    QMetaObject::activate(this, &staticMetaObject, 6, _a);
}

// SIGNAL 7
void ModbusTCP::signal_readRegisters(QVector<quint16> _t1)
{
    void *_a[] = { nullptr, const_cast<void*>(reinterpret_cast<const void*>(std::addressof(_t1))) };
    QMetaObject::activate(this, &staticMetaObject, 7, _a);
}
QT_WARNING_POP
QT_END_MOC_NAMESPACE

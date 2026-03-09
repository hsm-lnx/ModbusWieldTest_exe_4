/****************************************************************************
** Meta object code from reading C++ file 'chuckcontroller.h'
**
** Created by: The Qt Meta Object Compiler version 68 (Qt 6.2.4)
**
** WARNING! All changes made in this file will be lost!
*****************************************************************************/

#include <memory>
#include "../modules/chuckcontroller.h"
#include <QtCore/qbytearray.h>
#include <QtCore/qmetatype.h>
#include <QtCore/QList>
#if !defined(Q_MOC_OUTPUT_REVISION)
#error "The header file 'chuckcontroller.h' doesn't include <QObject>."
#elif Q_MOC_OUTPUT_REVISION != 68
#error "This file was generated using the moc from 6.2.4. It"
#error "cannot be used with the include files from this version of Qt."
#error "(The moc has changed too much.)"
#endif

QT_BEGIN_MOC_NAMESPACE
QT_WARNING_PUSH
QT_WARNING_DISABLE_DEPRECATED
struct qt_meta_stringdata_ChuckController_t {
    const uint offsetsAndSize[24];
    char stringdata0[163];
};
#define QT_MOC_LITERAL(ofs, len) \
    uint(offsetof(qt_meta_stringdata_ChuckController_t, stringdata0) + ofs), len 
static const qt_meta_stringdata_ChuckController_t qt_meta_stringdata_ChuckController = {
    {
QT_MOC_LITERAL(0, 15), // "ChuckController"
QT_MOC_LITERAL(16, 15), // "rotationStarted"
QT_MOC_LITERAL(32, 0), // ""
QT_MOC_LITERAL(33, 15), // "rotationStopped"
QT_MOC_LITERAL(49, 13), // "syncCompleted"
QT_MOC_LITERAL(63, 13), // "stepCompleted"
QT_MOC_LITERAL(77, 4), // "step"
QT_MOC_LITERAL(82, 23), // "signal_sendChuckCommand"
QT_MOC_LITERAL(106, 10), // "QList<int>"
QT_MOC_LITERAL(117, 7), // "command"
QT_MOC_LITERAL(125, 20), // "slot_rotationTimeout"
QT_MOC_LITERAL(146, 16) // "slot_stepTimeout"

    },
    "ChuckController\0rotationStarted\0\0"
    "rotationStopped\0syncCompleted\0"
    "stepCompleted\0step\0signal_sendChuckCommand\0"
    "QList<int>\0command\0slot_rotationTimeout\0"
    "slot_stepTimeout"
};
#undef QT_MOC_LITERAL

static const uint qt_meta_data_ChuckController[] = {

 // content:
      10,       // revision
       0,       // classname
       0,    0, // classinfo
       7,   14, // methods
       0,    0, // properties
       0,    0, // enums/sets
       0,    0, // constructors
       0,       // flags
       5,       // signalCount

 // signals: name, argc, parameters, tag, flags, initial metatype offsets
       1,    0,   56,    2, 0x06,    1 /* Public */,
       3,    0,   57,    2, 0x06,    2 /* Public */,
       4,    0,   58,    2, 0x06,    3 /* Public */,
       5,    1,   59,    2, 0x06,    4 /* Public */,
       7,    1,   62,    2, 0x06,    6 /* Public */,

 // slots: name, argc, parameters, tag, flags, initial metatype offsets
      10,    0,   65,    2, 0x08,    8 /* Private */,
      11,    0,   66,    2, 0x08,    9 /* Private */,

 // signals: parameters
    QMetaType::Void,
    QMetaType::Void,
    QMetaType::Void,
    QMetaType::Void, QMetaType::Int,    6,
    QMetaType::Void, 0x80000000 | 8,    9,

 // slots: parameters
    QMetaType::Void,
    QMetaType::Void,

       0        // eod
};

void ChuckController::qt_static_metacall(QObject *_o, QMetaObject::Call _c, int _id, void **_a)
{
    if (_c == QMetaObject::InvokeMetaMethod) {
        auto *_t = static_cast<ChuckController *>(_o);
        (void)_t;
        switch (_id) {
        case 0: _t->rotationStarted(); break;
        case 1: _t->rotationStopped(); break;
        case 2: _t->syncCompleted(); break;
        case 3: _t->stepCompleted((*reinterpret_cast< std::add_pointer_t<int>>(_a[1]))); break;
        case 4: _t->signal_sendChuckCommand((*reinterpret_cast< std::add_pointer_t<QList<int>>>(_a[1]))); break;
        case 5: _t->slot_rotationTimeout(); break;
        case 6: _t->slot_stepTimeout(); break;
        default: ;
        }
    } else if (_c == QMetaObject::RegisterMethodArgumentMetaType) {
        switch (_id) {
        default: *reinterpret_cast<QMetaType *>(_a[0]) = QMetaType(); break;
        case 4:
            switch (*reinterpret_cast<int*>(_a[1])) {
            default: *reinterpret_cast<QMetaType *>(_a[0]) = QMetaType(); break;
            case 0:
                *reinterpret_cast<QMetaType *>(_a[0]) = QMetaType::fromType< QList<int> >(); break;
            }
            break;
        }
    } else if (_c == QMetaObject::IndexOfMethod) {
        int *result = reinterpret_cast<int *>(_a[0]);
        {
            using _t = void (ChuckController::*)();
            if (*reinterpret_cast<_t *>(_a[1]) == static_cast<_t>(&ChuckController::rotationStarted)) {
                *result = 0;
                return;
            }
        }
        {
            using _t = void (ChuckController::*)();
            if (*reinterpret_cast<_t *>(_a[1]) == static_cast<_t>(&ChuckController::rotationStopped)) {
                *result = 1;
                return;
            }
        }
        {
            using _t = void (ChuckController::*)();
            if (*reinterpret_cast<_t *>(_a[1]) == static_cast<_t>(&ChuckController::syncCompleted)) {
                *result = 2;
                return;
            }
        }
        {
            using _t = void (ChuckController::*)(int );
            if (*reinterpret_cast<_t *>(_a[1]) == static_cast<_t>(&ChuckController::stepCompleted)) {
                *result = 3;
                return;
            }
        }
        {
            using _t = void (ChuckController::*)(const QVector<int> & );
            if (*reinterpret_cast<_t *>(_a[1]) == static_cast<_t>(&ChuckController::signal_sendChuckCommand)) {
                *result = 4;
                return;
            }
        }
    }
}

const QMetaObject ChuckController::staticMetaObject = { {
    QMetaObject::SuperData::link<QObject::staticMetaObject>(),
    qt_meta_stringdata_ChuckController.offsetsAndSize,
    qt_meta_data_ChuckController,
    qt_static_metacall,
    nullptr,
qt_incomplete_metaTypeArray<qt_meta_stringdata_ChuckController_t
, QtPrivate::TypeAndForceComplete<ChuckController, std::true_type>, QtPrivate::TypeAndForceComplete<void, std::false_type>, QtPrivate::TypeAndForceComplete<void, std::false_type>, QtPrivate::TypeAndForceComplete<void, std::false_type>, QtPrivate::TypeAndForceComplete<void, std::false_type>, QtPrivate::TypeAndForceComplete<int, std::false_type>, QtPrivate::TypeAndForceComplete<void, std::false_type>, QtPrivate::TypeAndForceComplete<const QVector<int> &, std::false_type>
, QtPrivate::TypeAndForceComplete<void, std::false_type>, QtPrivate::TypeAndForceComplete<void, std::false_type>


>,
    nullptr
} };


const QMetaObject *ChuckController::metaObject() const
{
    return QObject::d_ptr->metaObject ? QObject::d_ptr->dynamicMetaObject() : &staticMetaObject;
}

void *ChuckController::qt_metacast(const char *_clname)
{
    if (!_clname) return nullptr;
    if (!strcmp(_clname, qt_meta_stringdata_ChuckController.stringdata0))
        return static_cast<void*>(this);
    return QObject::qt_metacast(_clname);
}

int ChuckController::qt_metacall(QMetaObject::Call _c, int _id, void **_a)
{
    _id = QObject::qt_metacall(_c, _id, _a);
    if (_id < 0)
        return _id;
    if (_c == QMetaObject::InvokeMetaMethod) {
        if (_id < 7)
            qt_static_metacall(this, _c, _id, _a);
        _id -= 7;
    } else if (_c == QMetaObject::RegisterMethodArgumentMetaType) {
        if (_id < 7)
            qt_static_metacall(this, _c, _id, _a);
        _id -= 7;
    }
    return _id;
}

// SIGNAL 0
void ChuckController::rotationStarted()
{
    QMetaObject::activate(this, &staticMetaObject, 0, nullptr);
}

// SIGNAL 1
void ChuckController::rotationStopped()
{
    QMetaObject::activate(this, &staticMetaObject, 1, nullptr);
}

// SIGNAL 2
void ChuckController::syncCompleted()
{
    QMetaObject::activate(this, &staticMetaObject, 2, nullptr);
}

// SIGNAL 3
void ChuckController::stepCompleted(int _t1)
{
    void *_a[] = { nullptr, const_cast<void*>(reinterpret_cast<const void*>(std::addressof(_t1))) };
    QMetaObject::activate(this, &staticMetaObject, 3, _a);
}

// SIGNAL 4
void ChuckController::signal_sendChuckCommand(const QVector<int> & _t1)
{
    void *_a[] = { nullptr, const_cast<void*>(reinterpret_cast<const void*>(std::addressof(_t1))) };
    QMetaObject::activate(this, &staticMetaObject, 4, _a);
}
QT_WARNING_POP
QT_END_MOC_NAMESPACE

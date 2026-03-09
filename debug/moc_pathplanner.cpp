/****************************************************************************
** Meta object code from reading C++ file 'pathplanner.h'
**
** Created by: The Qt Meta Object Compiler version 68 (Qt 6.2.4)
**
** WARNING! All changes made in this file will be lost!
*****************************************************************************/

#include <memory>
#include "../modules/pathplanner.h"
#include <QtCore/qbytearray.h>
#include <QtCore/qmetatype.h>
#if !defined(Q_MOC_OUTPUT_REVISION)
#error "The header file 'pathplanner.h' doesn't include <QObject>."
#elif Q_MOC_OUTPUT_REVISION != 68
#error "This file was generated using the moc from 6.2.4. It"
#error "cannot be used with the include files from this version of Qt."
#error "(The moc has changed too much.)"
#endif

QT_BEGIN_MOC_NAMESPACE
QT_WARNING_PUSH
QT_WARNING_DISABLE_DEPRECATED
struct qt_meta_stringdata_PathPlanner_t {
    const uint offsetsAndSize[20];
    char stringdata0[119];
};
#define QT_MOC_LITERAL(ofs, len) \
    uint(offsetof(qt_meta_stringdata_PathPlanner_t, stringdata0) + ofs), len 
static const qt_meta_stringdata_PathPlanner_t qt_meta_stringdata_PathPlanner = {
    {
QT_MOC_LITERAL(0, 11), // "PathPlanner"
QT_MOC_LITERAL(12, 13), // "pathGenerated"
QT_MOC_LITERAL(26, 0), // ""
QT_MOC_LITERAL(27, 4), // "path"
QT_MOC_LITERAL(32, 12), // "pathSmoothed"
QT_MOC_LITERAL(45, 22), // "batchProcessingStarted"
QT_MOC_LITERAL(68, 24), // "batchProcessingCompleted"
QT_MOC_LITERAL(93, 15), // "signal_sendPose"
QT_MOC_LITERAL(109, 4), // "Pose"
QT_MOC_LITERAL(114, 4) // "pose"

    },
    "PathPlanner\0pathGenerated\0\0path\0"
    "pathSmoothed\0batchProcessingStarted\0"
    "batchProcessingCompleted\0signal_sendPose\0"
    "Pose\0pose"
};
#undef QT_MOC_LITERAL

static const uint qt_meta_data_PathPlanner[] = {

 // content:
      10,       // revision
       0,       // classname
       0,    0, // classinfo
       5,   14, // methods
       0,    0, // properties
       0,    0, // enums/sets
       0,    0, // constructors
       0,       // flags
       5,       // signalCount

 // signals: name, argc, parameters, tag, flags, initial metatype offsets
       1,    1,   44,    2, 0x06,    1 /* Public */,
       4,    1,   47,    2, 0x06,    3 /* Public */,
       5,    0,   50,    2, 0x06,    5 /* Public */,
       6,    0,   51,    2, 0x06,    6 /* Public */,
       7,    1,   52,    2, 0x06,    7 /* Public */,

 // signals: parameters
    QMetaType::Void, QMetaType::QJsonArray,    3,
    QMetaType::Void, QMetaType::QJsonArray,    3,
    QMetaType::Void,
    QMetaType::Void,
    QMetaType::Void, 0x80000000 | 8,    9,

       0        // eod
};

void PathPlanner::qt_static_metacall(QObject *_o, QMetaObject::Call _c, int _id, void **_a)
{
    if (_c == QMetaObject::InvokeMetaMethod) {
        auto *_t = static_cast<PathPlanner *>(_o);
        (void)_t;
        switch (_id) {
        case 0: _t->pathGenerated((*reinterpret_cast< std::add_pointer_t<QJsonArray>>(_a[1]))); break;
        case 1: _t->pathSmoothed((*reinterpret_cast< std::add_pointer_t<QJsonArray>>(_a[1]))); break;
        case 2: _t->batchProcessingStarted(); break;
        case 3: _t->batchProcessingCompleted(); break;
        case 4: _t->signal_sendPose((*reinterpret_cast< std::add_pointer_t<Pose>>(_a[1]))); break;
        default: ;
        }
    } else if (_c == QMetaObject::IndexOfMethod) {
        int *result = reinterpret_cast<int *>(_a[0]);
        {
            using _t = void (PathPlanner::*)(const QJsonArray & );
            if (*reinterpret_cast<_t *>(_a[1]) == static_cast<_t>(&PathPlanner::pathGenerated)) {
                *result = 0;
                return;
            }
        }
        {
            using _t = void (PathPlanner::*)(const QJsonArray & );
            if (*reinterpret_cast<_t *>(_a[1]) == static_cast<_t>(&PathPlanner::pathSmoothed)) {
                *result = 1;
                return;
            }
        }
        {
            using _t = void (PathPlanner::*)();
            if (*reinterpret_cast<_t *>(_a[1]) == static_cast<_t>(&PathPlanner::batchProcessingStarted)) {
                *result = 2;
                return;
            }
        }
        {
            using _t = void (PathPlanner::*)();
            if (*reinterpret_cast<_t *>(_a[1]) == static_cast<_t>(&PathPlanner::batchProcessingCompleted)) {
                *result = 3;
                return;
            }
        }
        {
            using _t = void (PathPlanner::*)(const Pose & );
            if (*reinterpret_cast<_t *>(_a[1]) == static_cast<_t>(&PathPlanner::signal_sendPose)) {
                *result = 4;
                return;
            }
        }
    }
}

const QMetaObject PathPlanner::staticMetaObject = { {
    QMetaObject::SuperData::link<QObject::staticMetaObject>(),
    qt_meta_stringdata_PathPlanner.offsetsAndSize,
    qt_meta_data_PathPlanner,
    qt_static_metacall,
    nullptr,
qt_incomplete_metaTypeArray<qt_meta_stringdata_PathPlanner_t
, QtPrivate::TypeAndForceComplete<PathPlanner, std::true_type>, QtPrivate::TypeAndForceComplete<void, std::false_type>, QtPrivate::TypeAndForceComplete<const QJsonArray &, std::false_type>, QtPrivate::TypeAndForceComplete<void, std::false_type>, QtPrivate::TypeAndForceComplete<const QJsonArray &, std::false_type>, QtPrivate::TypeAndForceComplete<void, std::false_type>, QtPrivate::TypeAndForceComplete<void, std::false_type>, QtPrivate::TypeAndForceComplete<void, std::false_type>, QtPrivate::TypeAndForceComplete<const Pose &, std::false_type>



>,
    nullptr
} };


const QMetaObject *PathPlanner::metaObject() const
{
    return QObject::d_ptr->metaObject ? QObject::d_ptr->dynamicMetaObject() : &staticMetaObject;
}

void *PathPlanner::qt_metacast(const char *_clname)
{
    if (!_clname) return nullptr;
    if (!strcmp(_clname, qt_meta_stringdata_PathPlanner.stringdata0))
        return static_cast<void*>(this);
    return QObject::qt_metacast(_clname);
}

int PathPlanner::qt_metacall(QMetaObject::Call _c, int _id, void **_a)
{
    _id = QObject::qt_metacall(_c, _id, _a);
    if (_id < 0)
        return _id;
    if (_c == QMetaObject::InvokeMetaMethod) {
        if (_id < 5)
            qt_static_metacall(this, _c, _id, _a);
        _id -= 5;
    } else if (_c == QMetaObject::RegisterMethodArgumentMetaType) {
        if (_id < 5)
            *reinterpret_cast<QMetaType *>(_a[0]) = QMetaType();
        _id -= 5;
    }
    return _id;
}

// SIGNAL 0
void PathPlanner::pathGenerated(const QJsonArray & _t1)
{
    void *_a[] = { nullptr, const_cast<void*>(reinterpret_cast<const void*>(std::addressof(_t1))) };
    QMetaObject::activate(this, &staticMetaObject, 0, _a);
}

// SIGNAL 1
void PathPlanner::pathSmoothed(const QJsonArray & _t1)
{
    void *_a[] = { nullptr, const_cast<void*>(reinterpret_cast<const void*>(std::addressof(_t1))) };
    QMetaObject::activate(this, &staticMetaObject, 1, _a);
}

// SIGNAL 2
void PathPlanner::batchProcessingStarted()
{
    QMetaObject::activate(this, &staticMetaObject, 2, nullptr);
}

// SIGNAL 3
void PathPlanner::batchProcessingCompleted()
{
    QMetaObject::activate(this, &staticMetaObject, 3, nullptr);
}

// SIGNAL 4
void PathPlanner::signal_sendPose(const Pose & _t1)
{
    void *_a[] = { nullptr, const_cast<void*>(reinterpret_cast<const void*>(std::addressof(_t1))) };
    QMetaObject::activate(this, &staticMetaObject, 4, _a);
}
QT_WARNING_POP
QT_END_MOC_NAMESPACE

/****************************************************************************
** Meta object code from reading C++ file 'Viewer.h'
**
** Created by: The Qt Meta Object Compiler version 68 (Qt 6.6.3)
**
** WARNING! All changes made in this file will be lost!
*****************************************************************************/

#include "../src/Viewer.h"
#include <QtCore/qmetatype.h>

#if __has_include(<QtCore/qtmochelpers.h>)
#include <QtCore/qtmochelpers.h>
#else
QT_BEGIN_MOC_NAMESPACE
#endif


#include <memory>

#if !defined(Q_MOC_OUTPUT_REVISION)
#error "The header file 'Viewer.h' doesn't include <QObject>."
#elif Q_MOC_OUTPUT_REVISION != 68
#error "This file was generated using the moc from 6.6.3. It"
#error "cannot be used with the include files from this version of Qt."
#error "(The moc has changed too much.)"
#endif

#ifndef Q_CONSTINIT
#define Q_CONSTINIT
#endif

QT_WARNING_PUSH
QT_WARNING_DISABLE_DEPRECATED
QT_WARNING_DISABLE_GCC("-Wuseless-cast")
namespace {

#ifdef QT_MOC_HAS_STRINGDATA
struct qt_meta_stringdata_CLASSViewerENDCLASS_t {};
constexpr auto qt_meta_stringdata_CLASSViewerENDCLASS = QtMocHelpers::stringData(
    "Viewer",
    "doTraveling",
    "",
    "t",
    "pause",
    "setTimerInterval",
    "changePort",
    "p",
    "changeInteractionMode",
    "InteractionMode",
    "m"
);
#else  // !QT_MOC_HAS_STRING_DATA
struct qt_meta_stringdata_CLASSViewerENDCLASS_t {
    uint offsetsAndSizes[22];
    char stringdata0[7];
    char stringdata1[12];
    char stringdata2[1];
    char stringdata3[2];
    char stringdata4[6];
    char stringdata5[17];
    char stringdata6[11];
    char stringdata7[2];
    char stringdata8[22];
    char stringdata9[16];
    char stringdata10[2];
};
#define QT_MOC_LITERAL(ofs, len) \
    uint(sizeof(qt_meta_stringdata_CLASSViewerENDCLASS_t::offsetsAndSizes) + ofs), len 
Q_CONSTINIT static const qt_meta_stringdata_CLASSViewerENDCLASS_t qt_meta_stringdata_CLASSViewerENDCLASS = {
    {
        QT_MOC_LITERAL(0, 6),  // "Viewer"
        QT_MOC_LITERAL(7, 11),  // "doTraveling"
        QT_MOC_LITERAL(19, 0),  // ""
        QT_MOC_LITERAL(20, 1),  // "t"
        QT_MOC_LITERAL(22, 5),  // "pause"
        QT_MOC_LITERAL(28, 16),  // "setTimerInterval"
        QT_MOC_LITERAL(45, 10),  // "changePort"
        QT_MOC_LITERAL(56, 1),  // "p"
        QT_MOC_LITERAL(58, 21),  // "changeInteractionMode"
        QT_MOC_LITERAL(80, 15),  // "InteractionMode"
        QT_MOC_LITERAL(96, 1)   // "m"
    },
    "Viewer",
    "doTraveling",
    "",
    "t",
    "pause",
    "setTimerInterval",
    "changePort",
    "p",
    "changeInteractionMode",
    "InteractionMode",
    "m"
};
#undef QT_MOC_LITERAL
#endif // !QT_MOC_HAS_STRING_DATA
} // unnamed namespace

Q_CONSTINIT static const uint qt_meta_data_CLASSViewerENDCLASS[] = {

 // content:
      12,       // revision
       0,       // classname
       0,    0, // classinfo
       5,   14, // methods
       0,    0, // properties
       0,    0, // enums/sets
       0,    0, // constructors
       0,       // flags
       0,       // signalCount

 // slots: name, argc, parameters, tag, flags, initial metatype offsets
       1,    1,   44,    2, 0x0a,    1 /* Public */,
       4,    1,   47,    2, 0x0a,    3 /* Public */,
       5,    1,   50,    2, 0x0a,    5 /* Public */,
       6,    1,   53,    2, 0x0a,    7 /* Public */,
       8,    1,   56,    2, 0x0a,    9 /* Public */,

 // slots: parameters
    QMetaType::Void, QMetaType::QVector3D,    3,
    QMetaType::Void, QMetaType::Bool,    2,
    QMetaType::Void, QMetaType::Int,    2,
    QMetaType::Void, QMetaType::Int,    7,
    QMetaType::Void, 0x80000000 | 9,   10,

       0        // eod
};

Q_CONSTINIT const QMetaObject Viewer::staticMetaObject = { {
    QMetaObject::SuperData::link<TrackingViewer::staticMetaObject>(),
    qt_meta_stringdata_CLASSViewerENDCLASS.offsetsAndSizes,
    qt_meta_data_CLASSViewerENDCLASS,
    qt_static_metacall,
    nullptr,
    qt_incomplete_metaTypeArray<qt_meta_stringdata_CLASSViewerENDCLASS_t,
        // Q_OBJECT / Q_GADGET
        QtPrivate::TypeAndForceComplete<Viewer, std::true_type>,
        // method 'doTraveling'
        QtPrivate::TypeAndForceComplete<void, std::false_type>,
        QtPrivate::TypeAndForceComplete<const QVector3D &, std::false_type>,
        // method 'pause'
        QtPrivate::TypeAndForceComplete<void, std::false_type>,
        QtPrivate::TypeAndForceComplete<bool, std::false_type>,
        // method 'setTimerInterval'
        QtPrivate::TypeAndForceComplete<void, std::false_type>,
        QtPrivate::TypeAndForceComplete<int, std::false_type>,
        // method 'changePort'
        QtPrivate::TypeAndForceComplete<void, std::false_type>,
        QtPrivate::TypeAndForceComplete<int, std::false_type>,
        // method 'changeInteractionMode'
        QtPrivate::TypeAndForceComplete<void, std::false_type>,
        QtPrivate::TypeAndForceComplete<InteractionMode, std::false_type>
    >,
    nullptr
} };

void Viewer::qt_static_metacall(QObject *_o, QMetaObject::Call _c, int _id, void **_a)
{
    if (_c == QMetaObject::InvokeMetaMethod) {
        auto *_t = static_cast<Viewer *>(_o);
        (void)_t;
        switch (_id) {
        case 0: _t->doTraveling((*reinterpret_cast< std::add_pointer_t<QVector3D>>(_a[1]))); break;
        case 1: _t->pause((*reinterpret_cast< std::add_pointer_t<bool>>(_a[1]))); break;
        case 2: _t->setTimerInterval((*reinterpret_cast< std::add_pointer_t<int>>(_a[1]))); break;
        case 3: _t->changePort((*reinterpret_cast< std::add_pointer_t<int>>(_a[1]))); break;
        case 4: _t->changeInteractionMode((*reinterpret_cast< std::add_pointer_t<InteractionMode>>(_a[1]))); break;
        default: ;
        }
    }
}

const QMetaObject *Viewer::metaObject() const
{
    return QObject::d_ptr->metaObject ? QObject::d_ptr->dynamicMetaObject() : &staticMetaObject;
}

void *Viewer::qt_metacast(const char *_clname)
{
    if (!_clname) return nullptr;
    if (!strcmp(_clname, qt_meta_stringdata_CLASSViewerENDCLASS.stringdata0))
        return static_cast<void*>(this);
    return TrackingViewer::qt_metacast(_clname);
}

int Viewer::qt_metacall(QMetaObject::Call _c, int _id, void **_a)
{
    _id = TrackingViewer::qt_metacall(_c, _id, _a);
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
QT_WARNING_POP

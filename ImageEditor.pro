QT += widgets
CONFIG += c++17

SOURCES += \
    main.cpp \
    mainwindow.cpp \
    imageprocessor.cpp \
    imagetransform.cpp

HEADERS += \
    mainwindow.h \
    imageprocessor.h \
    imagetransform.h

FORMS += \
    mainwindow.ui \
    imagetransform.ui

RESOURCES += \
    resourrce.qrc

qnx: target.path = /tmp/$${TARGET}/bin
else: unix:!android: target.path = /opt/$${TARGET}/bin
!isEmpty(target.path): INSTALLS += target
QT += widgets
CONFIG += c++17
SOURCES += \
    main.cpp \
    mainwindow.cpp \
    imageprocessor.cpp \
    imagetransform.cpp \
    histogramdialog.cpp
HEADERS += \
    mainwindow.h \
    imageprocessor.h \
    imagetransform.h \
    histogramdialog.h
FORMS += \
    mainwindow.ui \
    imagetransform.ui \
    histogramdialog.ui
RESOURCES += resourrce.qrc
qnx: target.path = /tmp/$${TARGET}/bin
else: unix:!android: target.path = /opt/$${TARGET}/bin
!isEmpty(target.path): INSTALLS += target

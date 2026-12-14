/********************************************************************************
** Form generated from reading UI file 'mainwindow.ui'
**
** Created by: Qt User Interface Compiler version 6.11.2
**
** WARNING! All changes made in this file will be lost when recompiling UI file!
********************************************************************************/

#ifndef UI_MAINWINDOW_H
#define UI_MAINWINDOW_H

#include <QtCore/QVariant>
#include <QtGui/QAction>
#include <QtGui/QIcon>
#include <QtWidgets/QApplication>
#include <QtWidgets/QDockWidget>
#include <QtWidgets/QMainWindow>
#include <QtWidgets/QMenu>
#include <QtWidgets/QMenuBar>
#include <QtWidgets/QPushButton>
#include <QtWidgets/QScrollArea>
#include <QtWidgets/QStatusBar>
#include <QtWidgets/QToolBar>
#include <QtWidgets/QVBoxLayout>
#include <QtWidgets/QWidget>

QT_BEGIN_NAMESPACE

class Ui_MainWindow
{
public:
    QAction *actionOpen_Image;
    QAction *actionSave;
    QAction *actionSave_As;
    QAction *actionExit;
    QAction *actionCrop;
    QAction *actionRotate_Right_90;
    QAction *actionNew;
    QAction *actionCopy;
    QAction *actionUndo;
    QAction *actionAll_Select;
    QAction *actionPaste;
    QAction *actionExport;
    QAction *actionImageTransform;
    QAction *actionZoom_In;
    QAction *actionZoom_Out;
    QWidget *centralwidget;
    QVBoxLayout *verticalLayout;
    QScrollArea *scrollArea;
    QWidget *scrollAreaWidgetContents;
    QStatusBar *statusbar;
    QMenuBar *menubar;
    QMenu *menuFile;
    QMenu *menuEdit;
    QToolBar *FiletoolBar;
    QToolBar *EdittoolBar;
    QDockWidget *dockWidget;
    QWidget *dockWidgetContents;
    QVBoxLayout *verticalLayout_2;
    QPushButton *btnCrop;
    QPushButton *btnRotate;
    QPushButton *btnTransform;
    QPushButton *btnZoomIn;
    QPushButton *btnZoomOut;
    QPushButton *btnCenterImage;

    void setupUi(QMainWindow *MainWindow)
    {
        if (MainWindow->objectName().isEmpty())
            MainWindow->setObjectName("MainWindow");
        MainWindow->resize(800, 600);
        actionOpen_Image = new QAction(MainWindow);
        actionOpen_Image->setObjectName("actionOpen_Image");
        QIcon icon;
        icon.addFile(QString::fromUtf8(":/images/images/open.png"), QSize(), QIcon::Mode::Normal, QIcon::State::Off);
        actionOpen_Image->setIcon(icon);
        actionSave = new QAction(MainWindow);
        actionSave->setObjectName("actionSave");
        QIcon icon1;
        icon1.addFile(QString::fromUtf8(":/images/images/save.png"), QSize(), QIcon::Mode::Normal, QIcon::State::Off);
        actionSave->setIcon(icon1);
        actionSave->setMenuRole(QAction::MenuRole::QuitRole);
        actionSave_As = new QAction(MainWindow);
        actionSave_As->setObjectName("actionSave_As");
        QIcon icon2;
        icon2.addFile(QString::fromUtf8(":/images/images/asave.png"), QSize(), QIcon::Mode::Normal, QIcon::State::Off);
        actionSave_As->setIcon(icon2);
        actionExit = new QAction(MainWindow);
        actionExit->setObjectName("actionExit");
        actionCrop = new QAction(MainWindow);
        actionCrop->setObjectName("actionCrop");
        QIcon icon3;
        icon3.addFile(QString::fromUtf8(":/images/images/cut.png"), QSize(), QIcon::Mode::Normal, QIcon::State::Off);
        actionCrop->setIcon(icon3);
        actionRotate_Right_90 = new QAction(MainWindow);
        actionRotate_Right_90->setObjectName("actionRotate_Right_90");
        actionNew = new QAction(MainWindow);
        actionNew->setObjectName("actionNew");
        QIcon icon4;
        icon4.addFile(QString::fromUtf8(":/images/images/new.png"), QSize(), QIcon::Mode::Normal, QIcon::State::Off);
        actionNew->setIcon(icon4);
        actionCopy = new QAction(MainWindow);
        actionCopy->setObjectName("actionCopy");
        QIcon icon5;
        icon5.addFile(QString::fromUtf8(":/images/images/copy.png"), QSize(), QIcon::Mode::Normal, QIcon::State::Off);
        actionCopy->setIcon(icon5);
        actionUndo = new QAction(MainWindow);
        actionUndo->setObjectName("actionUndo");
        QIcon icon6;
        icon6.addFile(QString::fromUtf8(":/images/images/undo.png"), QSize(), QIcon::Mode::Normal, QIcon::State::Off);
        actionUndo->setIcon(icon6);
        actionAll_Select = new QAction(MainWindow);
        actionAll_Select->setObjectName("actionAll_Select");
        actionPaste = new QAction(MainWindow);
        actionPaste->setObjectName("actionPaste");
        QIcon icon7;
        icon7.addFile(QString::fromUtf8(":/images/images/paste.png"), QSize(), QIcon::Mode::Normal, QIcon::State::Off);
        actionPaste->setIcon(icon7);
        actionExport = new QAction(MainWindow);
        actionExport->setObjectName("actionExport");
        actionImageTransform = new QAction(MainWindow);
        actionImageTransform->setObjectName("actionImageTransform");
        QIcon icon8;
        icon8.addFile(QString::fromUtf8(":/images/images/editor.png"), QSize(), QIcon::Mode::Normal, QIcon::State::Off);
        actionImageTransform->setIcon(icon8);
        actionZoom_In = new QAction(MainWindow);
        actionZoom_In->setObjectName("actionZoom_In");
        actionZoom_Out = new QAction(MainWindow);
        actionZoom_Out->setObjectName("actionZoom_Out");
        centralwidget = new QWidget(MainWindow);
        centralwidget->setObjectName("centralwidget");
        verticalLayout = new QVBoxLayout(centralwidget);
        verticalLayout->setObjectName("verticalLayout");
        scrollArea = new QScrollArea(centralwidget);
        scrollArea->setObjectName("scrollArea");
        scrollArea->setWidgetResizable(true);
        scrollAreaWidgetContents = new QWidget();
        scrollAreaWidgetContents->setObjectName("scrollAreaWidgetContents");
        scrollAreaWidgetContents->setGeometry(QRect(0, 0, 654, 499));
        scrollArea->setWidget(scrollAreaWidgetContents);

        verticalLayout->addWidget(scrollArea);

        MainWindow->setCentralWidget(centralwidget);
        statusbar = new QStatusBar(MainWindow);
        statusbar->setObjectName("statusbar");
        MainWindow->setStatusBar(statusbar);
        menubar = new QMenuBar(MainWindow);
        menubar->setObjectName("menubar");
        menubar->setGeometry(QRect(0, 0, 800, 20));
        menuFile = new QMenu(menubar);
        menuFile->setObjectName("menuFile");
        menuEdit = new QMenu(menubar);
        menuEdit->setObjectName("menuEdit");
        MainWindow->setMenuBar(menubar);
        FiletoolBar = new QToolBar(MainWindow);
        FiletoolBar->setObjectName("FiletoolBar");
        MainWindow->addToolBar(Qt::ToolBarArea::TopToolBarArea, FiletoolBar);
        EdittoolBar = new QToolBar(MainWindow);
        EdittoolBar->setObjectName("EdittoolBar");
        MainWindow->addToolBar(Qt::ToolBarArea::TopToolBarArea, EdittoolBar);
        dockWidget = new QDockWidget(MainWindow);
        dockWidget->setObjectName("dockWidget");
        dockWidgetContents = new QWidget();
        dockWidgetContents->setObjectName("dockWidgetContents");
        verticalLayout_2 = new QVBoxLayout(dockWidgetContents);
        verticalLayout_2->setObjectName("verticalLayout_2");
        btnCrop = new QPushButton(dockWidgetContents);
        btnCrop->setObjectName("btnCrop");
        btnCrop->setIcon(icon3);

        verticalLayout_2->addWidget(btnCrop);

        btnRotate = new QPushButton(dockWidgetContents);
        btnRotate->setObjectName("btnRotate");

        verticalLayout_2->addWidget(btnRotate);

        btnTransform = new QPushButton(dockWidgetContents);
        btnTransform->setObjectName("btnTransform");

        verticalLayout_2->addWidget(btnTransform);

        btnZoomIn = new QPushButton(dockWidgetContents);
        btnZoomIn->setObjectName("btnZoomIn");

        verticalLayout_2->addWidget(btnZoomIn);

        btnZoomOut = new QPushButton(dockWidgetContents);
        btnZoomOut->setObjectName("btnZoomOut");

        verticalLayout_2->addWidget(btnZoomOut);

        btnCenterImage = new QPushButton(dockWidgetContents);
        btnCenterImage->setObjectName("btnCenterImage");

        verticalLayout_2->addWidget(btnCenterImage);

        dockWidget->setWidget(dockWidgetContents);
        MainWindow->addDockWidget(Qt::DockWidgetArea::LeftDockWidgetArea, dockWidget);

        menubar->addAction(menuFile->menuAction());
        menubar->addAction(menuEdit->menuAction());
        menuFile->addAction(actionNew);
        menuFile->addAction(actionOpen_Image);
        menuFile->addAction(actionSave);
        menuFile->addAction(actionSave_As);
        menuFile->addAction(actionExport);
        menuFile->addAction(actionExit);
        menuEdit->addAction(actionUndo);
        menuEdit->addAction(actionCrop);
        menuEdit->addAction(actionCopy);
        menuEdit->addAction(actionAll_Select);
        menuEdit->addAction(actionPaste);
        menuEdit->addAction(actionRotate_Right_90);
        menuEdit->addAction(actionImageTransform);
        menuEdit->addAction(actionZoom_In);
        menuEdit->addAction(actionZoom_Out);
        FiletoolBar->addAction(actionNew);
        FiletoolBar->addAction(actionOpen_Image);
        FiletoolBar->addAction(actionSave);
        FiletoolBar->addAction(actionSave_As);
        EdittoolBar->addAction(actionUndo);
        EdittoolBar->addAction(actionCrop);
        EdittoolBar->addAction(actionCopy);
        EdittoolBar->addAction(actionPaste);
        EdittoolBar->addAction(actionRotate_Right_90);
        EdittoolBar->addAction(actionImageTransform);
        EdittoolBar->addAction(actionZoom_In);
        EdittoolBar->addAction(actionZoom_Out);

        retranslateUi(MainWindow);

        QMetaObject::connectSlotsByName(MainWindow);
    } // setupUi

    void retranslateUi(QMainWindow *MainWindow)
    {
        MainWindow->setWindowTitle(QCoreApplication::translate("MainWindow", "MainWindow", nullptr));
        actionOpen_Image->setText(QCoreApplication::translate("MainWindow", "Open Image", nullptr));
#if QT_CONFIG(shortcut)
        actionOpen_Image->setShortcut(QCoreApplication::translate("MainWindow", "Ctrl+O", nullptr));
#endif // QT_CONFIG(shortcut)
        actionSave->setText(QCoreApplication::translate("MainWindow", "Save", nullptr));
#if QT_CONFIG(shortcut)
        actionSave->setShortcut(QCoreApplication::translate("MainWindow", "Ctrl+S", nullptr));
#endif // QT_CONFIG(shortcut)
        actionSave_As->setText(QCoreApplication::translate("MainWindow", "Save As", nullptr));
#if QT_CONFIG(shortcut)
        actionSave_As->setShortcut(QCoreApplication::translate("MainWindow", "Ctrl+Shift+S", nullptr));
#endif // QT_CONFIG(shortcut)
        actionExit->setText(QCoreApplication::translate("MainWindow", "Exit", nullptr));
        actionCrop->setText(QCoreApplication::translate("MainWindow", "Crop", nullptr));
#if QT_CONFIG(shortcut)
        actionCrop->setShortcut(QCoreApplication::translate("MainWindow", "Ctrl+X", nullptr));
#endif // QT_CONFIG(shortcut)
        actionRotate_Right_90->setText(QCoreApplication::translate("MainWindow", "Rotate Right 90\302\260", nullptr));
        actionNew->setText(QCoreApplication::translate("MainWindow", "New", nullptr));
#if QT_CONFIG(shortcut)
        actionNew->setShortcut(QCoreApplication::translate("MainWindow", "Ctrl+N", nullptr));
#endif // QT_CONFIG(shortcut)
        actionCopy->setText(QCoreApplication::translate("MainWindow", "Copy", nullptr));
#if QT_CONFIG(shortcut)
        actionCopy->setShortcut(QCoreApplication::translate("MainWindow", "Ctrl+C", nullptr));
#endif // QT_CONFIG(shortcut)
        actionUndo->setText(QCoreApplication::translate("MainWindow", "Undo", nullptr));
#if QT_CONFIG(shortcut)
        actionUndo->setShortcut(QCoreApplication::translate("MainWindow", "Ctrl+Z", nullptr));
#endif // QT_CONFIG(shortcut)
        actionAll_Select->setText(QCoreApplication::translate("MainWindow", "All Select", nullptr));
#if QT_CONFIG(shortcut)
        actionAll_Select->setShortcut(QCoreApplication::translate("MainWindow", "Ctrl+A", nullptr));
#endif // QT_CONFIG(shortcut)
        actionPaste->setText(QCoreApplication::translate("MainWindow", "Paste", nullptr));
#if QT_CONFIG(shortcut)
        actionPaste->setShortcut(QCoreApplication::translate("MainWindow", "Ctrl+V", nullptr));
#endif // QT_CONFIG(shortcut)
        actionExport->setText(QCoreApplication::translate("MainWindow", "Export", nullptr));
        actionImageTransform->setText(QCoreApplication::translate("MainWindow", "Image Transform", nullptr));
#if QT_CONFIG(tooltip)
        actionImageTransform->setToolTip(QCoreApplication::translate("MainWindow", "Image Transform (Mirror / Rotate)", nullptr));
#endif // QT_CONFIG(tooltip)
        actionZoom_In->setText(QCoreApplication::translate("MainWindow", "Zoom In", nullptr));
        actionZoom_Out->setText(QCoreApplication::translate("MainWindow", "Zoom Out", nullptr));
        menuFile->setTitle(QCoreApplication::translate("MainWindow", "File", nullptr));
        menuEdit->setTitle(QCoreApplication::translate("MainWindow", "Edit", nullptr));
        FiletoolBar->setWindowTitle(QCoreApplication::translate("MainWindow", "File", nullptr));
        EdittoolBar->setWindowTitle(QCoreApplication::translate("MainWindow", "Edit", nullptr));
        dockWidget->setWindowTitle(QCoreApplication::translate("MainWindow", "\345\275\261\345\203\217\350\231\225\347\220\206", nullptr));
        btnCrop->setText(QCoreApplication::translate("MainWindow", "Crop", nullptr));
        btnRotate->setText(QCoreApplication::translate("MainWindow", "Rotate Right 90\302\260", nullptr));
        btnTransform->setText(QCoreApplication::translate("MainWindow", "Image Transform", nullptr));
        btnZoomIn->setText(QCoreApplication::translate("MainWindow", "Zoom In", nullptr));
        btnZoomOut->setText(QCoreApplication::translate("MainWindow", "Zoom Out", nullptr));
        btnCenterImage->setText(QCoreApplication::translate("MainWindow", "Center Image", nullptr));
    } // retranslateUi

};

namespace Ui {
    class MainWindow: public Ui_MainWindow {};
} // namespace Ui

QT_END_NAMESPACE

#endif // UI_MAINWINDOW_H

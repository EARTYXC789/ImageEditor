/********************************************************************************
** Form generated from reading UI file 'imagetransform.ui'
**
** Created by: Qt User Interface Compiler version 6.11.2
**
** WARNING! All changes made in this file will be lost when recompiling UI file!
********************************************************************************/

#ifndef UI_IMAGETRANSFORM_H
#define UI_IMAGETRANSFORM_H

#include <QtCore/QVariant>
#include <QtWidgets/QApplication>
#include <QtWidgets/QCheckBox>
#include <QtWidgets/QDial>
#include <QtWidgets/QDialog>
#include <QtWidgets/QGroupBox>
#include <QtWidgets/QHBoxLayout>
#include <QtWidgets/QLabel>
#include <QtWidgets/QPushButton>
#include <QtWidgets/QSpacerItem>
#include <QtWidgets/QVBoxLayout>

QT_BEGIN_NAMESPACE

class Ui_ImageTransform
{
public:
    QVBoxLayout *dialogLayout;
    QHBoxLayout *contentLayout;
    QVBoxLayout *controlLayout;
    QGroupBox *groupMirror;
    QVBoxLayout *mirrorLayout;
    QCheckBox *checkHorizontal;
    QCheckBox *checkVertical;
    QPushButton *btnExecute;
    QLabel *labelRotateTitle;
    QDial *dialRotate;
    QLabel *labelAngle;
    QHBoxLayout *rotateButtonsLayout;
    QPushButton *btnLeft30;
    QPushButton *btnRight30;
    QSpacerItem *controlSpacer;
    QLabel *labelPreview;
    QHBoxLayout *buttonLayout;
    QSpacerItem *buttonSpacer;
    QPushButton *btnReset;
    QPushButton *btnApply;
    QPushButton *btnCancel;

    void setupUi(QDialog *ImageTransform)
    {
        if (ImageTransform->objectName().isEmpty())
            ImageTransform->setObjectName("ImageTransform");
        ImageTransform->resize(640, 400);
        dialogLayout = new QVBoxLayout(ImageTransform);
        dialogLayout->setObjectName("dialogLayout");
        contentLayout = new QHBoxLayout();
        contentLayout->setObjectName("contentLayout");
        controlLayout = new QVBoxLayout();
        controlLayout->setObjectName("controlLayout");
        groupMirror = new QGroupBox(ImageTransform);
        groupMirror->setObjectName("groupMirror");
        mirrorLayout = new QVBoxLayout(groupMirror);
        mirrorLayout->setObjectName("mirrorLayout");
        checkHorizontal = new QCheckBox(groupMirror);
        checkHorizontal->setObjectName("checkHorizontal");

        mirrorLayout->addWidget(checkHorizontal);

        checkVertical = new QCheckBox(groupMirror);
        checkVertical->setObjectName("checkVertical");

        mirrorLayout->addWidget(checkVertical);

        btnExecute = new QPushButton(groupMirror);
        btnExecute->setObjectName("btnExecute");

        mirrorLayout->addWidget(btnExecute);


        controlLayout->addWidget(groupMirror);

        labelRotateTitle = new QLabel(ImageTransform);
        labelRotateTitle->setObjectName("labelRotateTitle");
        labelRotateTitle->setAlignment(Qt::AlignCenter);

        controlLayout->addWidget(labelRotateTitle);

        dialRotate = new QDial(ImageTransform);
        dialRotate->setObjectName("dialRotate");
        dialRotate->setMinimumSize(QSize(120, 120));
        dialRotate->setMinimum(-180);
        dialRotate->setMaximum(180);
        dialRotate->setSingleStep(1);
        dialRotate->setPageStep(30);
        dialRotate->setValue(0);
        dialRotate->setTracking(true);
        dialRotate->setWrapping(false);
        dialRotate->setNotchesVisible(true);

        controlLayout->addWidget(dialRotate, 0, Qt::AlignHCenter);

        labelAngle = new QLabel(ImageTransform);
        labelAngle->setObjectName("labelAngle");
        labelAngle->setAlignment(Qt::AlignCenter);

        controlLayout->addWidget(labelAngle);

        rotateButtonsLayout = new QHBoxLayout();
        rotateButtonsLayout->setObjectName("rotateButtonsLayout");
        btnLeft30 = new QPushButton(ImageTransform);
        btnLeft30->setObjectName("btnLeft30");

        rotateButtonsLayout->addWidget(btnLeft30);

        btnRight30 = new QPushButton(ImageTransform);
        btnRight30->setObjectName("btnRight30");

        rotateButtonsLayout->addWidget(btnRight30);


        controlLayout->addLayout(rotateButtonsLayout);

        controlSpacer = new QSpacerItem(20, 12, QSizePolicy::Policy::Minimum, QSizePolicy::Policy::Expanding);

        controlLayout->addItem(controlSpacer);


        contentLayout->addLayout(controlLayout);

        labelPreview = new QLabel(ImageTransform);
        labelPreview->setObjectName("labelPreview");
        labelPreview->setMinimumSize(QSize(400, 300));
        labelPreview->setMaximumSize(QSize(400, 300));
        labelPreview->setStyleSheet(QString::fromUtf8("QLabel { background-color: white; }"));
        labelPreview->setScaledContents(false);
        labelPreview->setAlignment(Qt::AlignCenter);

        contentLayout->addWidget(labelPreview, 0, Qt::AlignCenter);


        dialogLayout->addLayout(contentLayout);

        buttonLayout = new QHBoxLayout();
        buttonLayout->setObjectName("buttonLayout");
        buttonSpacer = new QSpacerItem(40, 20, QSizePolicy::Policy::Expanding, QSizePolicy::Policy::Minimum);

        buttonLayout->addItem(buttonSpacer);

        btnReset = new QPushButton(ImageTransform);
        btnReset->setObjectName("btnReset");
        btnReset->setAutoDefault(false);

        buttonLayout->addWidget(btnReset);

        btnApply = new QPushButton(ImageTransform);
        btnApply->setObjectName("btnApply");
        btnApply->setEnabled(false);
        btnApply->setAutoDefault(false);

        buttonLayout->addWidget(btnApply);

        btnCancel = new QPushButton(ImageTransform);
        btnCancel->setObjectName("btnCancel");
        btnCancel->setAutoDefault(false);

        buttonLayout->addWidget(btnCancel);


        dialogLayout->addLayout(buttonLayout);


        retranslateUi(ImageTransform);

        QMetaObject::connectSlotsByName(ImageTransform);
    } // setupUi

    void retranslateUi(QDialog *ImageTransform)
    {
        ImageTransform->setWindowTitle(QCoreApplication::translate("ImageTransform", "ImageTransform", nullptr));
        groupMirror->setTitle(QCoreApplication::translate("ImageTransform", "\351\217\241\345\260\204", nullptr));
        checkHorizontal->setText(QCoreApplication::translate("ImageTransform", "\346\260\264\345\271\263", nullptr));
        checkVertical->setText(QCoreApplication::translate("ImageTransform", "\345\236\202\347\233\264", nullptr));
        btnExecute->setText(QCoreApplication::translate("ImageTransform", "\345\237\267\350\241\214", nullptr));
        labelRotateTitle->setText(QCoreApplication::translate("ImageTransform", "\346\227\213\350\275\211\350\247\222\345\272\246", nullptr));
        labelAngle->setText(QCoreApplication::translate("ImageTransform", "0\302\260", nullptr));
        btnLeft30->setText(QCoreApplication::translate("ImageTransform", "-30\302\260", nullptr));
        btnRight30->setText(QCoreApplication::translate("ImageTransform", "+30\302\260", nullptr));
        labelPreview->setText(QString());
        btnReset->setText(QCoreApplication::translate("ImageTransform", "\351\207\215\350\250\255", nullptr));
        btnApply->setText(QCoreApplication::translate("ImageTransform", "\345\245\227\347\224\250", nullptr));
        btnCancel->setText(QCoreApplication::translate("ImageTransform", "\345\217\226\346\266\210", nullptr));
    } // retranslateUi

};

namespace Ui {
    class ImageTransform: public Ui_ImageTransform {};
} // namespace Ui

QT_END_NAMESPACE

#endif // UI_IMAGETRANSFORM_H

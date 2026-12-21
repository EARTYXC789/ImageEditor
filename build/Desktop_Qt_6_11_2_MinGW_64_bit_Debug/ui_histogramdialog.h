/********************************************************************************
** Form generated from reading UI file 'histogramdialog.ui'
**
** Created by: Qt User Interface Compiler version 6.11.2
**
** WARNING! All changes made in this file will be lost when recompiling UI file!
********************************************************************************/

#ifndef UI_HISTOGRAMDIALOG_H
#define UI_HISTOGRAMDIALOG_H

#include <QtCore/QVariant>
#include <QtWidgets/QApplication>
#include <QtWidgets/QDialog>
#include <QtWidgets/QLabel>
#include <QtWidgets/QPushButton>
#include <QtWidgets/QVBoxLayout>

QT_BEGIN_NAMESPACE

class Ui_HistogramDialog
{
public:
    QVBoxLayout *verticalLayout;
    QLabel *histogramLabel;
    QLabel *infoLabel;
    QPushButton *btnClose;

    void setupUi(QDialog *HistogramDialog)
    {
        if (HistogramDialog->objectName().isEmpty())
            HistogramDialog->setObjectName("HistogramDialog");
        HistogramDialog->resize(680, 420);
        verticalLayout = new QVBoxLayout(HistogramDialog);
        verticalLayout->setObjectName("verticalLayout");
        histogramLabel = new QLabel(HistogramDialog);
        histogramLabel->setObjectName("histogramLabel");
        histogramLabel->setMinimumSize(QSize(640, 340));
        histogramLabel->setAlignment(Qt::AlignCenter);

        verticalLayout->addWidget(histogramLabel);

        infoLabel = new QLabel(HistogramDialog);
        infoLabel->setObjectName("infoLabel");
        infoLabel->setAlignment(Qt::AlignCenter);

        verticalLayout->addWidget(infoLabel);

        btnClose = new QPushButton(HistogramDialog);
        btnClose->setObjectName("btnClose");

        verticalLayout->addWidget(btnClose);


        retranslateUi(HistogramDialog);

        QMetaObject::connectSlotsByName(HistogramDialog);
    } // setupUi

    void retranslateUi(QDialog *HistogramDialog)
    {
        HistogramDialog->setWindowTitle(QCoreApplication::translate("HistogramDialog", "\347\201\260\351\232\216\347\233\264\346\226\271\345\234\226", nullptr));
        histogramLabel->setText(QCoreApplication::translate("HistogramDialog", "Histogram Preview", nullptr));
        infoLabel->setText(QCoreApplication::translate("HistogramDialog", "\345\203\217\347\264\240\347\270\275\346\225\270\357\274\2320 | \346\234\200\351\253\230\346\254\241\346\225\270\357\274\2320", nullptr));
        btnClose->setText(QCoreApplication::translate("HistogramDialog", "\351\227\234\351\226\211", nullptr));
    } // retranslateUi

};

namespace Ui {
    class HistogramDialog: public Ui_HistogramDialog {};
} // namespace Ui

QT_END_NAMESPACE

#endif // UI_HISTOGRAMDIALOG_H

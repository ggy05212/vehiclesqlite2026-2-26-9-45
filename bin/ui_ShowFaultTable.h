/********************************************************************************
** Form generated from reading UI file 'ShowFaultTable.ui'
**
** Created by: Qt User Interface Compiler version 5.12.2
**
** WARNING! All changes made in this file will be lost when recompiling UI file!
********************************************************************************/

#ifndef UI_SHOWFAULTTABLE_H
#define UI_SHOWFAULTTABLE_H

#include <QtCore/QVariant>
#include <QtWidgets/QApplication>
#include <QtWidgets/QComboBox>
#include <QtWidgets/QGridLayout>
#include <QtWidgets/QGroupBox>
#include <QtWidgets/QHBoxLayout>
#include <QtWidgets/QHeaderView>
#include <QtWidgets/QLabel>
#include <QtWidgets/QLineEdit>
#include <QtWidgets/QTableWidget>
#include <QtWidgets/QWidget>

QT_BEGIN_NAMESPACE

class Ui_ShowFaultTable
{
public:
    QGridLayout *gridLayout;
    QGroupBox *groupBox_5;
    QHBoxLayout *horizontalLayout_14;
    QGridLayout *gridLayout_6;
    QHBoxLayout *horizontalLayout_15;
    QLabel *label_11;
    QComboBox *cboVehicle_2;
    QHBoxLayout *horizontalLayout_16;
    QLabel *label_12;
    QComboBox *cboEquipment_2;
    QHBoxLayout *horizontalLayout_17;
    QLabel *label_13;
    QLineEdit *lineEdit_2;
    QTableWidget *tableWidget_2;

    void setupUi(QWidget *ShowFaultTable)
    {
        if (ShowFaultTable->objectName().isEmpty())
            ShowFaultTable->setObjectName(QString::fromUtf8("ShowFaultTable"));
        ShowFaultTable->resize(929, 576);
        gridLayout = new QGridLayout(ShowFaultTable);
        gridLayout->setObjectName(QString::fromUtf8("gridLayout"));
        groupBox_5 = new QGroupBox(ShowFaultTable);
        groupBox_5->setObjectName(QString::fromUtf8("groupBox_5"));
        horizontalLayout_14 = new QHBoxLayout(groupBox_5);
        horizontalLayout_14->setObjectName(QString::fromUtf8("horizontalLayout_14"));
        gridLayout_6 = new QGridLayout();
        gridLayout_6->setObjectName(QString::fromUtf8("gridLayout_6"));
        horizontalLayout_15 = new QHBoxLayout();
        horizontalLayout_15->setObjectName(QString::fromUtf8("horizontalLayout_15"));
        label_11 = new QLabel(groupBox_5);
        label_11->setObjectName(QString::fromUtf8("label_11"));

        horizontalLayout_15->addWidget(label_11);

        cboVehicle_2 = new QComboBox(groupBox_5);
        cboVehicle_2->setObjectName(QString::fromUtf8("cboVehicle_2"));

        horizontalLayout_15->addWidget(cboVehicle_2);


        gridLayout_6->addLayout(horizontalLayout_15, 0, 0, 1, 1);

        horizontalLayout_16 = new QHBoxLayout();
        horizontalLayout_16->setObjectName(QString::fromUtf8("horizontalLayout_16"));
        label_12 = new QLabel(groupBox_5);
        label_12->setObjectName(QString::fromUtf8("label_12"));

        horizontalLayout_16->addWidget(label_12);

        cboEquipment_2 = new QComboBox(groupBox_5);
        cboEquipment_2->setObjectName(QString::fromUtf8("cboEquipment_2"));

        horizontalLayout_16->addWidget(cboEquipment_2);


        gridLayout_6->addLayout(horizontalLayout_16, 0, 1, 1, 1);

        horizontalLayout_17 = new QHBoxLayout();
        horizontalLayout_17->setObjectName(QString::fromUtf8("horizontalLayout_17"));
        label_13 = new QLabel(groupBox_5);
        label_13->setObjectName(QString::fromUtf8("label_13"));

        horizontalLayout_17->addWidget(label_13);

        lineEdit_2 = new QLineEdit(groupBox_5);
        lineEdit_2->setObjectName(QString::fromUtf8("lineEdit_2"));

        horizontalLayout_17->addWidget(lineEdit_2);


        gridLayout_6->addLayout(horizontalLayout_17, 0, 2, 1, 1);


        horizontalLayout_14->addLayout(gridLayout_6);


        gridLayout->addWidget(groupBox_5, 0, 0, 1, 1);

        tableWidget_2 = new QTableWidget(ShowFaultTable);
        tableWidget_2->setObjectName(QString::fromUtf8("tableWidget_2"));

        gridLayout->addWidget(tableWidget_2, 1, 0, 1, 1);


        retranslateUi(ShowFaultTable);

        QMetaObject::connectSlotsByName(ShowFaultTable);
    } // setupUi

    void retranslateUi(QWidget *ShowFaultTable)
    {
        ShowFaultTable->setWindowTitle(QApplication::translate("ShowFaultTable", "Form", nullptr));
        groupBox_5->setTitle(QApplication::translate("ShowFaultTable", "\346\225\205\351\232\234\347\255\233\351\200\211", nullptr));
        label_11->setText(QApplication::translate("ShowFaultTable", "\350\275\246\345\236\213\357\274\232", nullptr));
        label_12->setText(QApplication::translate("ShowFaultTable", "\346\225\205\351\232\234\351\203\250\344\273\266\357\274\232", nullptr));
        label_13->setText(QApplication::translate("ShowFaultTable", "\350\276\223\345\205\245\346\241\206\357\274\232", nullptr));
    } // retranslateUi

};

namespace Ui {
    class ShowFaultTable: public Ui_ShowFaultTable {};
} // namespace Ui

QT_END_NAMESPACE

#endif // UI_SHOWFAULTTABLE_H

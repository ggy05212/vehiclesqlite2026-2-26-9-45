/********************************************************************************
** Form generated from reading UI file 'ChangeFaultTable.ui'
**
** Created by: Qt User Interface Compiler version 5.12.2
**
** WARNING! All changes made in this file will be lost when recompiling UI file!
********************************************************************************/

#ifndef UI_CHANGEFAULTTABLE_H
#define UI_CHANGEFAULTTABLE_H

#include <QtCore/QVariant>
#include <QtWidgets/QApplication>
#include <QtWidgets/QComboBox>
#include <QtWidgets/QGridLayout>
#include <QtWidgets/QGroupBox>
#include <QtWidgets/QHBoxLayout>
#include <QtWidgets/QHeaderView>
#include <QtWidgets/QLabel>
#include <QtWidgets/QLineEdit>
#include <QtWidgets/QPushButton>
#include <QtWidgets/QSpacerItem>
#include <QtWidgets/QTableWidget>
#include <QtWidgets/QWidget>

QT_BEGIN_NAMESPACE

class Ui_ChangeFaultTable
{
public:
    QGridLayout *gridLayout;
    QGroupBox *groupBox_4;
    QHBoxLayout *horizontalLayout_18;
    QGridLayout *gridLayout_8;
    QHBoxLayout *horizontalLayout_19;
    QLabel *label_14;
    QComboBox *cboVehicle;
    QHBoxLayout *horizontalLayout_20;
    QLabel *label_15;
    QComboBox *cboEquipment;
    QHBoxLayout *horizontalLayout_21;
    QLabel *label_16;
    QLineEdit *lineEdit;
    QSpacerItem *horizontalSpacer;
    QPushButton *pushButton_3;
    QPushButton *pushButton_4;
    QGroupBox *groupBox_7;
    QGridLayout *gridLayout_10;
    QHBoxLayout *horizontalLayout_27;
    QHBoxLayout *horizontalLayout_28;
    QLabel *label_21;
    QLineEdit *leVehicleName;
    QHBoxLayout *horizontalLayout_29;
    QLabel *label_22;
    QLineEdit *leEquipmentName;
    QHBoxLayout *horizontalLayout_30;
    QLabel *label_23;
    QLineEdit *leFaultPhenomenon;
    QPushButton *commitbutton;
    QGroupBox *groupBox_6;
    QGridLayout *gridLayout_9;
    QHBoxLayout *horizontalLayout_22;
    QHBoxLayout *horizontalLayout_23;
    QLabel *label_17;
    QLineEdit *lePartName;
    QHBoxLayout *horizontalLayout_24;
    QLabel *label_18;
    QLineEdit *leFaultReason;
    QHBoxLayout *horizontalLayout_25;
    QLabel *label_19;
    QLineEdit *leRepairSuggest;
    QHBoxLayout *horizontalLayout_26;
    QLabel *label_20;
    QLineEdit *leProbability;
    QPushButton *pushButton;
    QTableWidget *tableWidget;
    QHBoxLayout *horizontalLayout;

    void setupUi(QWidget *ChangeFaultTable)
    {
        if (ChangeFaultTable->objectName().isEmpty())
            ChangeFaultTable->setObjectName(QString::fromUtf8("ChangeFaultTable"));
        ChangeFaultTable->resize(959, 606);
        gridLayout = new QGridLayout(ChangeFaultTable);
        gridLayout->setObjectName(QString::fromUtf8("gridLayout"));
        groupBox_4 = new QGroupBox(ChangeFaultTable);
        groupBox_4->setObjectName(QString::fromUtf8("groupBox_4"));
        horizontalLayout_18 = new QHBoxLayout(groupBox_4);
        horizontalLayout_18->setObjectName(QString::fromUtf8("horizontalLayout_18"));
        gridLayout_8 = new QGridLayout();
        gridLayout_8->setObjectName(QString::fromUtf8("gridLayout_8"));
        horizontalLayout_19 = new QHBoxLayout();
        horizontalLayout_19->setObjectName(QString::fromUtf8("horizontalLayout_19"));
        label_14 = new QLabel(groupBox_4);
        label_14->setObjectName(QString::fromUtf8("label_14"));

        horizontalLayout_19->addWidget(label_14);

        cboVehicle = new QComboBox(groupBox_4);
        cboVehicle->setObjectName(QString::fromUtf8("cboVehicle"));

        horizontalLayout_19->addWidget(cboVehicle);


        gridLayout_8->addLayout(horizontalLayout_19, 0, 0, 1, 1);

        horizontalLayout_20 = new QHBoxLayout();
        horizontalLayout_20->setObjectName(QString::fromUtf8("horizontalLayout_20"));
        label_15 = new QLabel(groupBox_4);
        label_15->setObjectName(QString::fromUtf8("label_15"));

        horizontalLayout_20->addWidget(label_15);

        cboEquipment = new QComboBox(groupBox_4);
        cboEquipment->setObjectName(QString::fromUtf8("cboEquipment"));

        horizontalLayout_20->addWidget(cboEquipment);


        gridLayout_8->addLayout(horizontalLayout_20, 0, 1, 1, 1);

        horizontalLayout_21 = new QHBoxLayout();
        horizontalLayout_21->setObjectName(QString::fromUtf8("horizontalLayout_21"));
        label_16 = new QLabel(groupBox_4);
        label_16->setObjectName(QString::fromUtf8("label_16"));

        horizontalLayout_21->addWidget(label_16);

        lineEdit = new QLineEdit(groupBox_4);
        lineEdit->setObjectName(QString::fromUtf8("lineEdit"));

        horizontalLayout_21->addWidget(lineEdit);

        horizontalSpacer = new QSpacerItem(40, 20, QSizePolicy::Expanding, QSizePolicy::Minimum);

        horizontalLayout_21->addItem(horizontalSpacer);

        pushButton_3 = new QPushButton(groupBox_4);
        pushButton_3->setObjectName(QString::fromUtf8("pushButton_3"));

        horizontalLayout_21->addWidget(pushButton_3);

        pushButton_4 = new QPushButton(groupBox_4);
        pushButton_4->setObjectName(QString::fromUtf8("pushButton_4"));

        horizontalLayout_21->addWidget(pushButton_4);


        gridLayout_8->addLayout(horizontalLayout_21, 0, 2, 1, 1);


        horizontalLayout_18->addLayout(gridLayout_8);


        gridLayout->addWidget(groupBox_4, 0, 0, 1, 1);

        groupBox_7 = new QGroupBox(ChangeFaultTable);
        groupBox_7->setObjectName(QString::fromUtf8("groupBox_7"));
        gridLayout_10 = new QGridLayout(groupBox_7);
        gridLayout_10->setObjectName(QString::fromUtf8("gridLayout_10"));
        horizontalLayout_27 = new QHBoxLayout();
        horizontalLayout_27->setObjectName(QString::fromUtf8("horizontalLayout_27"));
        horizontalLayout_28 = new QHBoxLayout();
        horizontalLayout_28->setObjectName(QString::fromUtf8("horizontalLayout_28"));
        label_21 = new QLabel(groupBox_7);
        label_21->setObjectName(QString::fromUtf8("label_21"));

        horizontalLayout_28->addWidget(label_21);

        leVehicleName = new QLineEdit(groupBox_7);
        leVehicleName->setObjectName(QString::fromUtf8("leVehicleName"));

        horizontalLayout_28->addWidget(leVehicleName);


        horizontalLayout_27->addLayout(horizontalLayout_28);

        horizontalLayout_29 = new QHBoxLayout();
        horizontalLayout_29->setObjectName(QString::fromUtf8("horizontalLayout_29"));
        label_22 = new QLabel(groupBox_7);
        label_22->setObjectName(QString::fromUtf8("label_22"));

        horizontalLayout_29->addWidget(label_22);

        leEquipmentName = new QLineEdit(groupBox_7);
        leEquipmentName->setObjectName(QString::fromUtf8("leEquipmentName"));

        horizontalLayout_29->addWidget(leEquipmentName);


        horizontalLayout_27->addLayout(horizontalLayout_29);

        horizontalLayout_30 = new QHBoxLayout();
        horizontalLayout_30->setObjectName(QString::fromUtf8("horizontalLayout_30"));
        label_23 = new QLabel(groupBox_7);
        label_23->setObjectName(QString::fromUtf8("label_23"));

        horizontalLayout_30->addWidget(label_23);

        leFaultPhenomenon = new QLineEdit(groupBox_7);
        leFaultPhenomenon->setObjectName(QString::fromUtf8("leFaultPhenomenon"));

        horizontalLayout_30->addWidget(leFaultPhenomenon);


        horizontalLayout_27->addLayout(horizontalLayout_30);


        gridLayout_10->addLayout(horizontalLayout_27, 0, 0, 1, 1);

        commitbutton = new QPushButton(groupBox_7);
        commitbutton->setObjectName(QString::fromUtf8("commitbutton"));

        gridLayout_10->addWidget(commitbutton, 0, 1, 1, 1);


        gridLayout->addWidget(groupBox_7, 1, 0, 1, 1);

        groupBox_6 = new QGroupBox(ChangeFaultTable);
        groupBox_6->setObjectName(QString::fromUtf8("groupBox_6"));
        gridLayout_9 = new QGridLayout(groupBox_6);
        gridLayout_9->setObjectName(QString::fromUtf8("gridLayout_9"));
        horizontalLayout_22 = new QHBoxLayout();
        horizontalLayout_22->setObjectName(QString::fromUtf8("horizontalLayout_22"));
        horizontalLayout_23 = new QHBoxLayout();
        horizontalLayout_23->setObjectName(QString::fromUtf8("horizontalLayout_23"));
        label_17 = new QLabel(groupBox_6);
        label_17->setObjectName(QString::fromUtf8("label_17"));

        horizontalLayout_23->addWidget(label_17);

        lePartName = new QLineEdit(groupBox_6);
        lePartName->setObjectName(QString::fromUtf8("lePartName"));

        horizontalLayout_23->addWidget(lePartName);


        horizontalLayout_22->addLayout(horizontalLayout_23);

        horizontalLayout_24 = new QHBoxLayout();
        horizontalLayout_24->setObjectName(QString::fromUtf8("horizontalLayout_24"));
        label_18 = new QLabel(groupBox_6);
        label_18->setObjectName(QString::fromUtf8("label_18"));

        horizontalLayout_24->addWidget(label_18);

        leFaultReason = new QLineEdit(groupBox_6);
        leFaultReason->setObjectName(QString::fromUtf8("leFaultReason"));

        horizontalLayout_24->addWidget(leFaultReason);


        horizontalLayout_22->addLayout(horizontalLayout_24);

        horizontalLayout_25 = new QHBoxLayout();
        horizontalLayout_25->setObjectName(QString::fromUtf8("horizontalLayout_25"));
        label_19 = new QLabel(groupBox_6);
        label_19->setObjectName(QString::fromUtf8("label_19"));

        horizontalLayout_25->addWidget(label_19);

        leRepairSuggest = new QLineEdit(groupBox_6);
        leRepairSuggest->setObjectName(QString::fromUtf8("leRepairSuggest"));

        horizontalLayout_25->addWidget(leRepairSuggest);


        horizontalLayout_22->addLayout(horizontalLayout_25);

        horizontalLayout_26 = new QHBoxLayout();
        horizontalLayout_26->setObjectName(QString::fromUtf8("horizontalLayout_26"));
        label_20 = new QLabel(groupBox_6);
        label_20->setObjectName(QString::fromUtf8("label_20"));

        horizontalLayout_26->addWidget(label_20);

        leProbability = new QLineEdit(groupBox_6);
        leProbability->setObjectName(QString::fromUtf8("leProbability"));

        horizontalLayout_26->addWidget(leProbability);


        horizontalLayout_22->addLayout(horizontalLayout_26);

        pushButton = new QPushButton(groupBox_6);
        pushButton->setObjectName(QString::fromUtf8("pushButton"));

        horizontalLayout_22->addWidget(pushButton);


        gridLayout_9->addLayout(horizontalLayout_22, 0, 0, 1, 1);


        gridLayout->addWidget(groupBox_6, 2, 0, 1, 1);

        tableWidget = new QTableWidget(ChangeFaultTable);
        tableWidget->setObjectName(QString::fromUtf8("tableWidget"));

        gridLayout->addWidget(tableWidget, 3, 0, 1, 1);

        horizontalLayout = new QHBoxLayout();
        horizontalLayout->setObjectName(QString::fromUtf8("horizontalLayout"));

        gridLayout->addLayout(horizontalLayout, 4, 0, 1, 1);


        retranslateUi(ChangeFaultTable);

        QMetaObject::connectSlotsByName(ChangeFaultTable);
    } // setupUi

    void retranslateUi(QWidget *ChangeFaultTable)
    {
        ChangeFaultTable->setWindowTitle(QApplication::translate("ChangeFaultTable", "Form", nullptr));
        groupBox_4->setTitle(QApplication::translate("ChangeFaultTable", "\346\225\205\351\232\234\347\255\233\351\200\211", nullptr));
        label_14->setText(QApplication::translate("ChangeFaultTable", "\350\275\246\345\236\213\357\274\232", nullptr));
        label_15->setText(QApplication::translate("ChangeFaultTable", "\346\225\205\351\232\234\351\203\250\344\273\266\357\274\232", nullptr));
        label_16->setText(QApplication::translate("ChangeFaultTable", "\350\276\223\345\205\245\346\241\206\357\274\232", nullptr));
        pushButton_3->setText(QApplication::translate("ChangeFaultTable", "\345\242\236\345\212\240\350\275\246\345\236\213\350\256\276\345\244\207", nullptr));
        pushButton_4->setText(QApplication::translate("ChangeFaultTable", "\346\226\260\345\242\236\346\225\205\351\232\234", nullptr));
        groupBox_7->setTitle(QApplication::translate("ChangeFaultTable", "\345\242\236\345\212\240\350\275\246\345\236\213\344\270\216\350\256\276\345\244\207", nullptr));
        label_21->setText(QApplication::translate("ChangeFaultTable", "\350\275\246\345\236\213\357\274\232", nullptr));
        label_22->setText(QApplication::translate("ChangeFaultTable", "\346\225\205\351\232\234\350\256\276\345\244\207\357\274\232", nullptr));
        label_23->setText(QApplication::translate("ChangeFaultTable", "\346\225\205\351\232\234\347\216\260\350\261\241\357\274\232", nullptr));
        commitbutton->setText(QApplication::translate("ChangeFaultTable", "\347\241\256\350\256\244", nullptr));
        groupBox_6->setTitle(QApplication::translate("ChangeFaultTable", "\346\226\260\345\242\236\346\225\205\351\232\234\357\274\232", nullptr));
        label_17->setText(QApplication::translate("ChangeFaultTable", "\351\203\250\344\273\266\345\220\215\347\247\260\357\274\232", nullptr));
        label_18->setText(QApplication::translate("ChangeFaultTable", "\346\225\205\351\232\234\345\216\237\345\233\240\357\274\232", nullptr));
        label_19->setText(QApplication::translate("ChangeFaultTable", "\347\273\264\344\277\256\345\273\272\350\256\256\357\274\232", nullptr));
        label_20->setText(QApplication::translate("ChangeFaultTable", "\346\225\205\351\232\234\346\246\202\347\216\207\357\274\232", nullptr));
        pushButton->setText(QApplication::translate("ChangeFaultTable", "\344\277\235\345\255\230", nullptr));
    } // retranslateUi

};

namespace Ui {
    class ChangeFaultTable: public Ui_ChangeFaultTable {};
} // namespace Ui

QT_END_NAMESPACE

#endif // UI_CHANGEFAULTTABLE_H

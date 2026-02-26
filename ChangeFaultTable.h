#ifndef CHANGEFAULTTABLE_H
#define CHANGEFAULTTABLE_H

#include <QWidget>
#include"dbuse.h"
#include <QPushButton>
#include <QUuid>
#include <QModelIndex>
#include<QMenu>
#include<QAction>
#include<QMessageBox>
#include <QContextMenuEvent>
#include <QEvent>
#include"PossibilityDelegate.h"

namespace Ui {
class ChangeFaultTable;
}

class ChangeFaultTable : public QWidget
{
    Q_OBJECT

public:

    void initFaultTable();

    bool initDatabase();

    void initComboBoxData();

    bool loadVehicleData();

    void initSignalSlots();

    void onVehicleChanged(int index);

    void filterFaultData(const QString &vehicle, const QString &equipment, const QString &searchKeyword);

    bool loadEquipmentDataByVehicle(const QString &vehicleName);

    void renderFaultTable(QSqlQuery &query);

    void onComboBoxChanged();

    bool addVehicle(const QString &vehicleName);

    QString generateUuid();

    bool addEquipment(const QString &vehicleName, const QString &equipmentName, const QString &faultPhenomenon);

    bool addFaultPart(const QString &vehicleName, const QString &equipmentName, const QString &partName, const QString &faultReason, const QString &repairSuggest, int faultProbability);


    explicit ChangeFaultTable(QWidget *parent = nullptr);
    ~ChangeFaultTable();

private slots:

void on_commitbutton_clicked();

void on_pushButton_clicked();

//void on_pushButton_2_clicked();

void on_pushButton_3_clicked();

void on_pushButton_4_clicked();

private:
    Ui::ChangeFaultTable *ui;

    DBuse *m_dbInstance;

    bool flag1 = false;

    bool flag2 = false;

    bool flag3 = false;

    PossibilityDelegate* m_possibilityDelegate = nullptr;

};

#endif // CHANGEFAULTTABLE_H

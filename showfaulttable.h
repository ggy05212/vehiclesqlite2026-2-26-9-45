#ifndef SHOWFAULTTABLE_H
#define SHOWFAULTTABLE_H

#include <QWidget>
#include"dbuse.h"
#include <QPushButton>
#include <QUuid>
#include <QModelIndex>
#include<QMenu>
#include<QAction>
#include<QMessageBox>
#include <QTableWidgetItem>
#include <QContextMenuEvent>
#include <QEvent>
#include "PossibilityDelegate.h"




namespace Ui {
class ShowFaultTable;
}

class ShowFaultTable : public QWidget
{
    Q_OBJECT

public:
    explicit ShowFaultTable(QWidget *parent = nullptr);

    bool initDatabase();

    void initFaulTable();

    void initComboBoxData();

    bool loadVehicleData();

    void initSignalSlots();

    void onVehicleChanged(int index);

    void filterFaultData(const QString &vehicle, const QString &equipment, const QString &searchKeyword);

    bool loadEquipmentDataByVehicle(const QString &vehicleName);

    void renderFaultTable(QSqlQuery &query);

    void onComboBoxChanged();

    ~ShowFaultTable();

private:
    Ui::ShowFaultTable *ui;

    DBuse *m_dbInstance;

    PossibilityDelegate* m_possibilityDelegate = nullptr;

};

#endif // SHOWFAULTTABLE_H

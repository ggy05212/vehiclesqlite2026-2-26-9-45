#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>
#include"faulttable.h"
#include"ShowFaultTable.h"
#include"ChangeFaultTable.h"
namespace Ui {
class MainWindow;
}

class MainWindow : public QMainWindow
{
    Q_OBJECT

public:
    explicit MainWindow(QWidget *parent = nullptr);
    ~MainWindow();
    void closeEvent(QCloseEvent *event);

private slots:
    void on_actionswitch_triggered();

private:
    Ui::MainWindow *ui;
    FaultTable* m_FaultTable;
    ShowFaultTable* m_ShowFaultTable;
    ChangeFaultTable* m_ChangeFaultTable;
        bool m_isShowFaultVisible;
};

#endif // MAINWINDOW_H

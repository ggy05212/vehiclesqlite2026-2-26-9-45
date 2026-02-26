#include "mainwindow.h"
#include "ui_mainwindow.h"

MainWindow::MainWindow(QWidget *parent) :
    QMainWindow(parent),
    ui(new Ui::MainWindow),
    m_isShowFaultVisible(true)
{
    ui->setupUi(this);
    this->setWindowTitle("故障库管理系统");
    //    m_FaultTable = new FaultTable;
    //    ui->gridLayout->addWidget(m_FaultTable);
    m_ShowFaultTable = new ShowFaultTable;
    ui->gridLayout->addWidget(m_ShowFaultTable);
    m_ChangeFaultTable = new ChangeFaultTable;
    ui->gridLayout->addWidget(m_ChangeFaultTable);
    m_ShowFaultTable->show();
    m_ChangeFaultTable->hide();
}

MainWindow::~MainWindow()
{
    delete ui;
}
void MainWindow::closeEvent(QCloseEvent *event)
{
    DBuse::getInstance()->closeConnection();
    event->accept();
}

void MainWindow::on_actionswitch_triggered()
{
    m_isShowFaultVisible = !m_isShowFaultVisible;

    // 根据状态切换两个组件的可见性
    if (m_isShowFaultVisible)
    {
        m_ShowFaultTable->show();   // 显示查看面板
        m_ChangeFaultTable->hide(); // 隐藏编辑面板
        // 可选：更新窗口标题/按钮文本，提升用户体验
        this->setWindowTitle("故障库管理系统 - 查看模式");
    }
    else
    {
        m_ShowFaultTable->hide();   // 隐藏查看面板
        m_ChangeFaultTable->show(); // 显示编辑面板
        this->setWindowTitle("故障库管理系统 - 编辑模式");
    }
}

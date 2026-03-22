#include "mainwindow.h"
#include "ui_mainwindow.h"
#include "addui.h"
#include "queryui.h"
#include <QMessageBox>
#include <QDebug>
#include "database.h" // 数据库初始化相关

MainWindow::MainWindow(QWidget *parent) :
    QMainWindow(parent),
    ui(new Ui::MainWindow),
    m_addDialog(nullptr),
    m_queryDialog(nullptr)
{
    ui->setupUi(this);

    // 数据库初始化（失败则弹窗提示）
    if (!Database::instance().init()) {
        QMessageBox::critical(this, "错误", "数据库初始化失败！请检查权限或路径。");
    }

    // 绑定“新增”按钮点击事件
    connect(ui->add, &QPushButton::clicked, this, &MainWindow::on_add_clicked);
    // 绑定“查询”按钮点击事件
    connect(ui->query, &QPushButton::clicked, this, &MainWindow::on_query_clicked);
}

MainWindow::~MainWindow()
{
    // 释放动态创建的对话框，避免内存泄漏
    delete m_addDialog;
    delete m_queryDialog;
    delete ui;
}

void MainWindow::on_add_clicked()
{
    // 关闭并释放已有“新增”对话框（若存在）
    if (m_addDialog) {
        m_addDialog->close();
        delete m_addDialog;
        m_addDialog = nullptr;
    }

    // 创建新的“新增”对话框并模态显示
    m_addDialog = new addui(this);
    // 连接“新增界面返回主窗口”的信号到激活主窗口的槽
    connect(m_addDialog, &addui::returnToMain, this, &MainWindow::onAdduiReturn);
    m_addDialog->exec();
}

void MainWindow::on_query_clicked()
{
    // 关闭并释放已有“查询”对话框（若存在）
    if (m_queryDialog) {
        m_queryDialog->close();
        delete m_queryDialog;
        m_queryDialog = nullptr;
    }

    // 创建新的“查询”对话框并模态显示
    m_queryDialog = new queryui(this);
    // 连接“结果界面返回主窗口”的转发信号到激活主窗口的槽
    connect(m_queryDialog, &queryui::outuiReturnToMain, this, &MainWindow::onOutuiReturn);
    m_queryDialog->exec();
}

void MainWindow::onAdduiReturn()
{
    // 确保主窗口显示、激活并置顶
    this->show();
    this->activateWindow();
    this->raise();
    qDebug() << "新增界面返回，主窗口已激活";
}

void MainWindow::onOutuiReturn()
{
    // 确保主窗口显示、激活并置顶
    this->show();
    this->activateWindow();
    this->raise();
    qDebug() << "结果界面返回，主窗口已激活";
}

#include "queryui.h"
#include "ui_queryui.h"
#include "outui.h"
#include <QMessageBox>
#include <QDate>
#include "database.h" // 保留数据库查询

queryui::queryui(QWidget *parent) :
    QDialog(parent),
    ui(new Ui::queryui),
    m_initialDate(QDate::currentDate()), // 初始日期设为当前日期
    m_outDialog(nullptr)
{
    ui->setupUi(this);
    // 保留原有信号连接
    connect(ui->queryuireturn, &QPushButton::clicked, this, &queryui::onReturnClicked);
    connect(ui->queryuiquery, &QPushButton::clicked, this, &queryui::onQueryClicked);

    // 保留原有日期/金额初始化
    ui->queryuidateEdit->setDisplayFormat("yyyy-MM-dd");
    ui->queryuidateEdit->setDate(m_initialDate);
    ui->querymoneyedit->setValue(0.0);
}

queryui::~queryui()
{
    delete m_outDialog; // 释放结果界面
    delete ui;
}

// 修复：查询界面返回按钮→标准关闭
void queryui::onReturnClicked()
{
    this->reject(); // 标准关闭，主窗口exec()立即返回
}

// 保留原有查询逻辑，仅补充信号转发
void queryui::onQueryClicked()
{
    // 1. 获取查询条件（原有逻辑不变）
    QString name = ui->queryuinameesit->text().trimmed();
    QString reason = ui->queryreasonedit->text().trimmed();
    QDate selectedDate = ui->queryuidateEdit->date();
    double money = ui->querymoneyedit->value();

    // 2. 处理日期条件（原有逻辑不变：用户未修改则忽略）
    QDate effectiveDate;
    if (selectedDate != m_initialDate) {
        effectiveDate = selectedDate;
    }

    // 3. 数据库查询（原有逻辑不变）
    QList<GiftRecord> records = Database::instance().queryRecords(
        name, reason, effectiveDate, money
        );

    // 4. 处理结果界面（原有逻辑不变，补充信号连接）
    if (m_outDialog) {
        delete m_outDialog;
        m_outDialog = nullptr;
    }
    m_outDialog = new outui(this);
    m_outDialog->setRecords(records);

    // 核心：连接结果界面的“返回主窗口”信号→转发给主窗口
    connect(m_outDialog, &outui::returnToMainWindow, this, &queryui::outuiReturnToMain);
    // 保留“返回查询”逻辑
    connect(m_outDialog, &outui::returnToQuery, this, &queryui::show);

    // 显示结果界面（原有逻辑不变）
    this->hide();
    m_outDialog->exec();
}

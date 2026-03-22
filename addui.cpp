#include "addui.h"
#include "ui_addui.h"
#include <QMessageBox>
#include <QDate>
#include "database.h" // 保留数据库操作

addui::addui(QWidget *parent) :
    QDialog(parent),
    ui(new Ui::addui)
{
    ui->setupUi(this);
    // 保留原有日期初始化逻辑
    ui->adduidateEdit->setDisplayFormat("yyyy-MM-dd");
    ui->adduidateEdit->setDate(QDate::currentDate());
}

addui::~addui()
{
    delete ui;
}

// 修复：返回按钮→发信号+标准关闭
void addui::on_adduireturnbutton_clicked()
{
    emit returnToMain(); // 触发“返回主窗口”信号
    this->reject();      // 标准关闭模态对话框，主窗口exec()立即返回
}

// 保留原有新增逻辑（输入验证+数据库插入）
void addui::on_adduisurebutton_clicked()
{
    // 1. 获取输入内容（去空格）
    QString name = ui->adduinameEdit->text().trimmed();
    QString reason = ui->adduireasonedit->text().trimmed();
    QString date = ui->adduidateEdit->date().toString("yyyy-MM-dd");
    double money = ui->adduimoneyedit->value();

    // 2. 输入验证（原有逻辑不变）
    if (name.isEmpty()) {
        QMessageBox::warning(this, "警告", "姓名不能为空！");
        return;
    }
    if (money <= 0) {
        QMessageBox::warning(this, "警告", "金额必须大于0！");
        return;
    }

    // 3. 封装数据并插入数据库（原有逻辑不变）
    GiftRecord record;
    record.name = name;
    record.reason = reason;
    record.date = date;
    record.money = money;

    if (Database::instance().insertRecord(record)) {
        QMessageBox::information(this, "成功", "记录添加成功！");
        this->accept(); // 标准关闭，标记“确认”
    } else {
        QMessageBox::critical(this, "失败", "记录添加失败！");
    }
}

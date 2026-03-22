#include "edit.h"
#include "ui_edit.h"
#include <QMessageBox>
#include <QDate>

edit::edit(const GiftRecord& originalRecord, QWidget *parent) :
    QDialog(parent),
    ui(new Ui::edit),
    m_originalRecord(originalRecord) // 保存原始记录（重点：保留id）
{
    ui->setupUi(this);
    // 1. 设置窗口标题（替代默认的“Dialog”）
    this->setWindowTitle("修改随礼记录");

    // 2. 初始化输入框：用原始记录填充，与UI控件名严格对应
    ui->eenameedit->setText(originalRecord.name);          // 姓名
    ui->eereasonedit->setText(originalRecord.reason);      // 随礼原因
    ui->eedateedit->setDisplayFormat("yyyy-MM-dd");         // 统一日期格式
    ui->eedateedit->setDate(QDate::fromString(originalRecord.date, "yyyy-MM-dd")); // 日期
    ui->eemoneyedit->setValue(originalRecord.money);        // 金额
    ui->eemoneyedit->setMinimum(0.01);                      // 防止输入0或负数

    // 3. 绑定按钮信号（若UI未自动生成，手动绑定）
    connect(ui->eesure, &QPushButton::clicked, this, &edit::on_eesure_clicked);
    connect(ui->eereturn, &QPushButton::clicked, this, &edit::on_eereturn_clicked);
}

edit::~edit()
{
    delete ui;
}

// 获取修改后的记录：从输入框提取数据，保留原始id
GiftRecord edit::getModifiedRecord() const
{
    GiftRecord modified = m_originalRecord; // 复制原始记录（保留id）
    modified.name = ui->eenameedit->text().trimmed();    // 去空格，避免空字符
    modified.reason = ui->eereasonedit->text().trimmed();
    modified.date = ui->eedateedit->date().toString("yyyy-MM-dd"); // 统一格式
    modified.money = ui->eemoneyedit->value();
    return modified;
}

// “确定修改”：输入验证 + 关闭对话框（标记成功）
void edit::on_eesure_clicked()
{
    // 输入验证（与新增界面逻辑一致，保证数据合法性）
    QString name = ui->eenameedit->text().trimmed();
    if (name.isEmpty()) {
        QMessageBox::warning(this, "警告", "姓名不能为空！");
        return;
    }
    if (ui->eemoneyedit->value() <= 0) {
        QMessageBox::warning(this, "警告", "随礼金额必须大于0！");
        return;
    }

    // 验证通过：关闭对话框，通知outui“修改完成”
    this->accept();
}

// “取消修改”：关闭对话框，不保存任何变更
void edit::on_eereturn_clicked()
{
    this->reject();
}

#include "outui.h"
#include "ui_outui.h"
#include <QTableWidgetItem>
#include <QHeaderView>
#include <QMessageBox>
#include <QCursor>
#include <QDebug>
#include "edit.h" // 引入修改对话框头文件
outui::outui(QWidget *parent) :
    QDialog(parent),
    ui(new Ui::outui)
{
    ui->setupUi(this);
    setModal(true);

    // 表格配置：点击选整行 + 单选 + 禁用直接编辑（解决文字重影）
    ui->tableWidget->setSelectionBehavior(QAbstractItemView::SelectRows);
    ui->tableWidget->setSelectionMode(QAbstractItemView::SingleSelection);
    ui->tableWidget->setEditTriggers(QAbstractItemView::NoEditTriggers);

    // 绑定表格“单元格点击”信号到自定义槽函数
    connect(ui->tableWidget, &QTableWidget::cellClicked, this, &outui::onTableCellClicked);

    // 原有按钮信号连接
    connect(ui->home, &QPushButton::clicked, this, &outui::on_home_clicked);
    connect(ui->outuireturn, &QPushButton::clicked, this, &outui::on_outuireturn_clicked);
}

outui::~outui()
{
    delete ui;
}

void outui::setRecords(const QList<GiftRecord>& records)
{
    m_records = records;
    populateTable();   // 填充表格
    calculateTotalMoney(); // 计算总金额
}

void outui::populateTable()
{
    ui->tableWidget->clear();
    ui->tableWidget->setColumnCount(4);
    ui->tableWidget->setHorizontalHeaderLabels({"姓名", "随礼原因", "随礼时间", "随礼金额（元）"});

    if (m_records.isEmpty()) {
        ui->tableWidget->setRowCount(1);
        QTableWidgetItem *emptyItem = new QTableWidgetItem("无符合条件的随礼记录");
        emptyItem->setFlags(Qt::ItemIsEnabled);
        emptyItem->setTextAlignment(Qt::AlignCenter);
        ui->tableWidget->setItem(0, 0, emptyItem);
        ui->tableWidget->setSpan(0, 0, 1, 4);
        return;
    }

    ui->tableWidget->setRowCount(m_records.size());
    for (int i = 0; i < m_records.size(); ++i) {
        const GiftRecord& rec = m_records[i];
        ui->tableWidget->setItem(i, 0, new QTableWidgetItem(rec.name));
        ui->tableWidget->setItem(i, 1, new QTableWidgetItem(rec.reason));
        ui->tableWidget->setItem(i, 2, new QTableWidgetItem(rec.date));
        ui->tableWidget->setItem(i, 3, new QTableWidgetItem(QString::number(rec.money, 'f', 2)));
    }
}

void outui::calculateTotalMoney()
{
    double total = 0.0;
    for (const auto& rec : m_records) {
        total += rec.money;
    }
    ui->allmoneyedit->setValue(total);
}

void outui::on_home_clicked()
{
    emit returnToMainWindow();
    this->reject();
}

void outui::on_outuireturn_clicked()
{
    emit returnToQuery();
    this->close();
}

// 表格单元格点击 → 弹出“修改/删除”菜单
void outui::onTableCellClicked(int row, int column)
{
    // 验证行有效性：有记录且行索引在范围内
    if (m_records.isEmpty() || row < 0 || row >= m_records.size()) {
        m_currentSelectedRow = -1;
        return;
    }

    m_currentSelectedRow = row;       // 记录当前选中行
    ui->tableWidget->selectRow(row);  // 高亮选中行（视觉反馈）

    QMenu menu(this);                 // 创建悬浮菜单
    QAction* actModify = menu.addAction("修改"); // 加“修改”选项
    QAction* actDelete = menu.addAction("删除"); // 加“删除”选项

    // 绑定菜单选项到处理函数
    connect(actModify, &QAction::triggered, this, &outui::onModifyMenuClicked);
    connect(actDelete, &QAction::triggered, this, &outui::onDeleteMenuClicked);

    menu.exec(QCursor::pos());        // 在鼠标位置弹出菜单
}

// 1. 实现“修改”菜单点击逻辑
void outui::onModifyMenuClicked()
{
    // 校验：是否选中有效行
    if (m_currentSelectedRow == -1 || m_records.isEmpty()) {
        QMessageBox::warning(this, "提示", "请先选中要修改的记录！");
        return;
    }

    // 2. 获取当前选中行的原始记录（含唯一id）
    GiftRecord originalRecord = m_records[m_currentSelectedRow];

    // 3. 弹出修改对话框
    edit modifyDlg(originalRecord, this);
    if (modifyDlg.exec() == QDialog::Accepted) { // 用户点击“确定修改”
        // 4. 获取修改后的记录
        GiftRecord modifiedRecord = modifyDlg.getModifiedRecord();

        // 5. 调用数据库更新（需传入原始记录的id，确保更新目标正确）
        if (Database::instance().updateRecord(originalRecord.id, modifiedRecord)) {
            // 6. 更新内存中的记录列表 + 刷新界面
            m_records[m_currentSelectedRow] = modifiedRecord;
            populateTable();         // 刷新表格显示
            calculateTotalMoney();   // 重新计算总金额
            QMessageBox::information(this, "成功", "记录修改成功！");
        } else {
            QMessageBox::critical(this, "失败", "数据库更新失败，请重试！");
        }
    }
    // 若用户点击“取消”，直接关闭对话框，不做任何操作
}

// 2. 实现“删除”菜单点击逻辑
void outui::onDeleteMenuClicked()
{
    // 校验：是否选中有效行
    if (m_currentSelectedRow == -1 || m_records.isEmpty()) {
        QMessageBox::warning(this, "提示", "请先选中要删除的记录！");
        return;
    }

    // 1. 获取当前选中行的记录（含唯一id，用于数据库删除）
    GiftRecord targetRecord = m_records[m_currentSelectedRow];
    // 2. 弹出确认对话框（明确告知用户删除的记录信息，避免误删）
    QString confirmText = QString("确定要删除「%1（%2，%3元）」的记录吗？")
                              .arg(targetRecord.name)
                              .arg(targetRecord.date)
                              .arg(QString::number(targetRecord.money, 'f', 2));
    int result = QMessageBox::question(
        this, "确认删除", confirmText,
        QMessageBox::Yes | QMessageBox::No, // 提供“是/否”选项
        QMessageBox::No                     // 默认选中“否”，降低误删风险
        );

    if (result == QMessageBox::Yes) { // 用户确认删除
        // 3. 调用数据库删除（传入唯一id，确保删除目标正确）
        if (Database::instance().deleteRecord(targetRecord.id)) {
            // 4. 从内存列表中移除记录 + 刷新界面
            m_records.removeAt(m_currentSelectedRow);
            populateTable();         // 刷新表格（删除行消失）
            calculateTotalMoney();   // 重新计算总金额（扣除删除的金额）
            QMessageBox::information(this, "成功", "记录已删除！");
            // 重置选中行（避免删除后选中行索引无效）
            m_currentSelectedRow = -1;
        } else {
            QMessageBox::critical(this, "失败", "数据库删除失败，请重试！");
        }
    }
}

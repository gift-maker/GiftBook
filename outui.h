#ifndef OUTUI_H
#define OUTUI_H
#include <QDialog>
#include "database.h"
#include <QMenu>
#include <QAction>

namespace Ui {
class outui;
}

class outui : public QDialog
{
    Q_OBJECT
public:
    explicit outui(QWidget *parent = nullptr);
    ~outui();
    void setRecords(const QList<GiftRecord>& records);

signals:
    void returnToQuery();
    void returnToMainWindow();

private slots:
    void on_home_clicked();
    void on_outuireturn_clicked();
    void onTableCellClicked(int row, int column); // 表格单元格点击
    void onModifyMenuClicked();                   // “修改”菜单点击
    void onDeleteMenuClicked();                   // “删除”菜单点击

private:
    Ui::outui *ui;
    QList<GiftRecord> m_records;
    int m_currentSelectedRow = -1; // 记录当前选中的行索引
    void populateTable();
    void calculateTotalMoney();
};

#endif // OUTUI_H

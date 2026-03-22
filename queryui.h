#ifndef QUERYUI_H
#define QUERYUI_H
#include <QDialog>
#include "outui.h"
#include "database.h" // 用于GiftRecord和数据库操作

namespace Ui {
class queryui;
}

class queryui : public QDialog
{
    Q_OBJECT
public:
    explicit queryui(QWidget *parent = nullptr);
    ~queryui();

signals:
    void outuiReturnToMain(); // 新增：转发结果界面的“返回主窗口”信号

private slots:
    void onReturnClicked();   // “返回”按钮槽函数
    void onQueryClicked();    // “查询”按钮槽函数

private:
    Ui::queryui *ui;
    outui *m_outDialog = nullptr; // 管理结果界面
    QDate m_initialDate;          // 初始日期（判断用户是否修改）
};

#endif // QUERYUI_H

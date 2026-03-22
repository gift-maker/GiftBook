#ifndef ADDUI_H
#define ADDUI_H
#include <QDialog>
#include "database.h" // 保留数据库头文件，用于GiftRecord

namespace Ui {
class addui;
}

class addui : public QDialog
{
    Q_OBJECT
public:
    explicit addui(QWidget *parent = nullptr);
    ~addui();

signals:
    void returnToMain(); // 新增：通知主窗口显示的信号

private slots:
    void on_adduireturnbutton_clicked();   // “返回”按钮槽函数
    void on_adduisurebutton_clicked();     // “确定新增”按钮槽函数

private:
    Ui::addui *ui;
};

#endif // ADDUI_H

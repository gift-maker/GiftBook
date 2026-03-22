#ifndef MAINWINDOW_H
#define MAINWINDOW_H
#include <QMainWindow>
#include "addui.h"
#include "queryui.h" // 管理新增/查询界面

namespace Ui {
class MainWindow;
}

class MainWindow : public QMainWindow
{
    Q_OBJECT
public:
    explicit MainWindow(QWidget *parent = nullptr);
    ~MainWindow();

private slots:
    void on_add_clicked();    // “新增”按钮槽函数
    void on_query_clicked();  // “查询”按钮槽函数
    void onAdduiReturn();     // 新增：处理新增界面返回
    void onOutuiReturn();     // 新增：处理结果界面返回

private:
    Ui::MainWindow *ui;
    addui *m_addDialog = nullptr;   // 管理新增界面
    queryui *m_queryDialog = nullptr; // 管理查询界面
};

#endif // MAINWINDOW_H

#ifndef EDIT_H
#define EDIT_H
#include <QDialog>
#include "database.h" // 引入GiftRecord结构体（用于接收/返回记录）

namespace Ui {
class edit; // 对应UI文件的<class>edit</class>
}

class edit : public QDialog
{
    Q_OBJECT
public:
    // 构造函数：接收原始记录（用于初始化输入框）
    explicit edit(const GiftRecord& originalRecord, QWidget *parent = nullptr);
    ~edit();

    // 关键：获取修改后的记录（供outui调用，更新数据库）
    GiftRecord getModifiedRecord() const;

private slots:
    // “确定修改”按钮槽函数（对应UI的eesure按钮）
    void on_eesure_clicked();
    // “取消”按钮槽函数（对应UI的eereturn按钮，实际功能是取消修改）
    void on_eereturn_clicked();

private:
    Ui::edit *ui;
    GiftRecord m_originalRecord; // 存储原始记录（含唯一id，用于更新数据库）
};

#endif // EDIT_H

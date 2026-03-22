#ifndef DATABASE_H
#define DATABASE_H

#include <QSqlDatabase>
#include <QSqlQuery>
#include <QList>
#include <QDate>

struct GiftRecord {
    int id;         // 数据库主键（唯一标识）
    QString name;
    QString reason;
    QString date;   // 格式：yyyy-MM-dd
    double money;
};

class Database {
public:
    static Database& instance(); // 单例模式，全局唯一数据库实例
    bool init();                 // 初始化数据库（创建表）
    bool insertRecord(const GiftRecord& record); // 新增记录
    QList<GiftRecord> queryRecords(const QString& name = "",
                                   const QString& reason = "",
                                   const QDate& date = QDate(),
                                   double money = -1); // 条件查询
    bool updateRecord(int id, const GiftRecord& record); // 修改记录
    bool deleteRecord(int id); // 删除记录

private:
    Database() = default; // 私有构造，防止外部创建
    ~Database() { if (db.isOpen()) db.close(); } // 析构时关闭数据库
    QSqlDatabase db;
};

#endif // DATABASE_H

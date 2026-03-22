#include "database.h"
#include <QDebug>
#include <QCoreApplication>
#include <QSqlError>
#include <QStandardPaths>
#include <QFile>
#include <QSqlDatabase>
#include <QSqlQuery>
#include <QDir>
Database& Database::instance() {
    static Database instance;
    return instance;
}

bool Database::init() {
    // 1. 定义安卓可写目录的数据库路径
    QString writableDbPath = QStandardPaths::writableLocation(
                                 QStandardPaths::AppLocalDataLocation) + "/giftbook.db";
    QDir().mkpath(QStandardPaths::writableLocation(QStandardPaths::AppLocalDataLocation));

    // 2. 从资源复制带数据的数据库（仅首次无文件时复制）
    if (!QFile::exists(writableDbPath)) {
      QFile resourceDb(":/resources/giftbook.db"); // 资源中数据库的路径（与resources.qrc匹配）
        QFile targetDb(writableDbPath);    // 目标可写路径的数据库

        if (resourceDb.open(QIODevice::ReadOnly) && targetDb.open(QIODevice::WriteOnly)) {
            targetDb.write(resourceDb.readAll()); // 复制数据库内容
            resourceDb.close();
            targetDb.close();
            qDebug() << "[Database] 已从资源复制数据库到可写目录:" << writableDbPath;
        } else {
            qDebug() << "[Database] 数据库复制失败！资源错误:" << resourceDb.errorString()
                << "目标错误:" << targetDb.errorString();
            return false;
        }
    }

    // 3. 连接到可写目录的数据库
    db = QSqlDatabase::addDatabase("QSQLITE");
    db.setDatabaseName(writableDbPath);
    if (!db.open()) {
        qDebug() << "[Database] 数据库打开失败:" << db.lastError().text();
        return false;
    }

    // 4. 确保表结构存在（防止资源数据库表结构缺失）
    QSqlQuery query;
    QString createTableSql = "CREATE TABLE IF NOT EXISTS gift_records ("
                             "id INTEGER PRIMARY KEY AUTOINCREMENT,"
                             "name TEXT,"
                             "reason TEXT,"
                             "date TEXT,"
                             "money REAL)";
    if (!query.exec(createTableSql)) {
        qDebug() << "[Database] 创建表失败:" << query.lastError().text();
        return false;
    }

    qDebug() << "[Database] 数据库初始化成功（已加载资源数据）";
    return true;
}

bool Database::insertRecord(const GiftRecord& record) {
    if (!db.isOpen()) {
        qDebug() << "数据库未打开";
        return false;
    }

    QSqlQuery query;
    query.prepare("INSERT INTO gift_records (name, reason, date, money) "
                  "VALUES (:name, :reason, :date, :money)");
    query.bindValue(":name", record.name);
    query.bindValue(":reason", record.reason);
    query.bindValue(":date", record.date);
    query.bindValue(":money", record.money);

    if (!query.exec()) {
        qDebug() << "插入记录失败：" << query.lastError().text();
        return false;
    }
    return true;
}

QList<GiftRecord> Database::queryRecords(const QString& name,
                                         const QString& reason,
                                         const QDate& date,
                                         double money) {
    QList<GiftRecord> records;
    if (!db.isOpen()) return records;

    QString querySql = "SELECT id, name, reason, date, money FROM gift_records WHERE 1=1";
    QSqlQuery query;
    QMap<QString, QVariant> bindValues;

    if (!name.isEmpty()) {
        querySql += " AND name LIKE :name";
        bindValues[":name"] = "%" + name + "%";
    }
    if (!reason.isEmpty()) {
        querySql += " AND reason LIKE :reason";
        bindValues[":reason"] = "%" + reason + "%";
    }
    if (date.isValid()) {
        querySql += " AND date = :date";
        bindValues[":date"] = date.toString("yyyy-MM-dd");
    }
    if (money > 0) {
        querySql += " AND money = :money";
        bindValues[":money"] = money;
    }

    query.prepare(querySql);
    for (auto it = bindValues.begin(); it != bindValues.end(); ++it) {
        query.bindValue(it.key(), it.value());
    }

    if (!query.exec()) {
        qDebug() << "查询失败：" << query.lastError().text();
        return records;
    }

    while (query.next()) {
        GiftRecord rec;
        rec.id = query.value(0).toInt();
        rec.name = query.value(1).toString();
        rec.reason = query.value(2).toString();
        rec.date = query.value(3).toString();
        rec.money = query.value(4).toDouble();
        records.append(rec);
    }
    return records;
}

bool Database::updateRecord(int id, const GiftRecord& record) {
    if (!db.isOpen()) return false;

    QSqlQuery query;
    query.prepare("UPDATE gift_records "
                  "SET name = :name, reason = :reason, date = :date, money = :money "
                  "WHERE id = :id");
    query.bindValue(":id", id);
    query.bindValue(":name", record.name);
    query.bindValue(":reason", record.reason);
    query.bindValue(":date", record.date);
    query.bindValue(":money", record.money);

    if (!query.exec()) {
        qDebug() << "更新失败：" << query.lastError().text();
        return false;
    }
    return true;
}

bool Database::deleteRecord(int id) {
    if (!db.isOpen()) return false;

    QSqlQuery query;
    query.prepare("DELETE FROM gift_records WHERE id = :id");
    query.bindValue(":id", id);

    if (!query.exec()) {
        qDebug() << "删除失败：" << query.lastError().text();
        return false;
    }
    return true;
}

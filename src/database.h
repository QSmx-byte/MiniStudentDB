#ifndef DATABASE_H
#define DATABASE_H

#include <string>
#include <sqlite3.h>

class Database {
private:
    sqlite3* db;          // SQLite 数据库连接句柄
    std::string filename; // 数据库文件路径

public:
    bool query(const std::string& sql, int(*callback)(void*, int, char**, char**),void* data);
    // 构造函数：打开数据库文件，并初始化 student 表
    Database(const std::string& filename);

    // 析构函数：关闭数据库连接
    ~Database();

    // 执行 SQL 语句（不返回结果集），返回 true 表示成功，false 表示失败
    bool execute(const std::string& sql);

    // 可选：获取数据库连接（供后续复杂查询使用）
    sqlite3* getConnection() const;
};

#endif

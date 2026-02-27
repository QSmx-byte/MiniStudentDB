#include "database.h"
#include <iostream>
//构造函数：打开数据库连接，如果成功则自动创建student表（若不存在）
Database::Database(const std::string& filename) : db(nullptr), filename(filename) {
    // 打开数据库文件
    int rc = sqlite3_open(filename.c_str(), &db);
    if (rc != SQLITE_OK) {
        std::cerr << "Can't open database: " << sqlite3_errmsg(db) << std::endl;
        // 这里我们选择不抛出异常，但后续 execute 调用会失败
    } else {
        std::cout << "Opened database successfully: " << filename << std::endl;

        // 初始化 student 表（如果不存在）
        std::string createTableSQL = 
            "CREATE TABLE IF NOT EXISTS student ("
            "id INTEGER PRIMARY KEY AUTOINCREMENT, "
            "name TEXT NOT NULL, "
            "age INTEGER, "
            "score REAL);";
        execute(createTableSQL);
    }
}

Database::~Database() {
    if (db) {
        sqlite3_close(db);
        std::cout << "Closed database." << std::endl;
    }
}
//执行SQL语句，返回true表示成功
bool Database::execute(const std::string& sql) {
    if (!db) {
        std::cerr << "Database not open." << std::endl;
        return false;
    }

    char* errMsg = nullptr;
    int rc = sqlite3_exec(db, sql.c_str(), nullptr, nullptr, &errMsg);
    if (rc != SQLITE_OK) {
        std::cerr << "SQL error: " << errMsg << std::endl;
        sqlite3_free(errMsg);
        return false;
    }
    return true;
}

sqlite3* Database::getConnection() const {
    return db;
}


//执行查询语句，使用回调函数处理结果集
bool Database::query(const std::string& sql, int (*callback)(void*, int, char**, char**), void* data) {
    if (!db) {
        std::cerr << "Database not open." << std::endl;
        return false;
    }
    char* errMsg = nullptr;
    int rc = sqlite3_exec(db, sql.c_str(), callback, data, &errMsg);
    if (rc != SQLITE_OK) {
        std::cerr << "SQL error: " << errMsg << std::endl;
        sqlite3_free(errMsg);
        return false;
    }
    return true;
}

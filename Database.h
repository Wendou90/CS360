#pragma once
#include <sqlite3.h>
#include <string>
#include <vector>
using Row = std::vector<std::string>;
class Database {
 sqlite3* db=nullptr;
public:
 explicit Database(const std::string& path);
 ~Database();
 Database(const Database&)=delete;
 Database& operator=(const Database&)=delete;
 std::vector<Row> run(const std::string& sql,const Row& args={});
};
void schema(Database& d);

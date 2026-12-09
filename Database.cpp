#include "Database.h"
#include <iostream>
#include <stdexcept>
#include <fstream>
using namespace std;
Database::Database(const string& path){if(sqlite3_open(path.c_str(),&db)!=SQLITE_OK){string e=sqlite3_errmsg(db);sqlite3_close(db);throw runtime_error(e);} run("PRAGMA foreign_keys=ON");}
Database::~Database(){sqlite3_close(db);}

vector<Row> Database::run(const string& sql,const Row& args){
 sqlite3_stmt* s=nullptr; if(sqlite3_prepare_v2(db,sql.c_str(),-1,&s,nullptr)!=SQLITE_OK) throw runtime_error(sqlite3_errmsg(db));
 struct Guard{sqlite3_stmt* s;~Guard(){sqlite3_finalize(s);}} guard{s};
 if(sqlite3_bind_parameter_count(s)!=int(args.size())) throw runtime_error("Parameter count mismatch");
 for(size_t i=0;i<args.size();++i) if(sqlite3_bind_text(s,int(i+1),args[i].c_str(),-1,SQLITE_TRANSIENT)!=SQLITE_OK) throw runtime_error(sqlite3_errmsg(db));
 vector<Row> rows; int rc; while((rc=sqlite3_step(s))==SQLITE_ROW){Row r;for(int i=0;i<sqlite3_column_count(s);++i){auto p=sqlite3_column_text(s,i);r.push_back(p?reinterpret_cast<const char*>(p):"");}rows.push_back(r);}if(rc!=SQLITE_DONE)throw runtime_error(sqlite3_errmsg(db));return rows;
 }
void schema(Database& d){
 d.run("CREATE TABLE IF NOT EXISTS employees(id INTEGER PRIMARY KEY CHECK(id>0),name TEXT NOT NULL CHECK(length(trim(name))>0),skill TEXT NOT NULL CHECK(length(trim(skill))>0),shift_start INTEGER NOT NULL CHECK(shift_start>=0),shift_end INTEGER NOT NULL CHECK(shift_end<=24 AND shift_end>shift_start),hours INTEGER NOT NULL CHECK(hours>0 AND hours<=shift_end-shift_start))");
 d.run("CREATE TABLE IF NOT EXISTS jobs(id INTEGER PRIMARY KEY CHECK(id>0),title TEXT NOT NULL CHECK(length(trim(title))>0),skill TEXT NOT NULL CHECK(length(trim(skill))>0),hours INTEGER NOT NULL CHECK(hours>0),priority INTEGER NOT NULL CHECK(priority BETWEEN 1 AND 3),due TEXT NOT NULL,status TEXT NOT NULL CHECK(status IN ('Open','In progress','Done')))");
 d.run("CREATE TABLE IF NOT EXISTS assignments(id INTEGER PRIMARY KEY,employee_id INTEGER NOT NULL REFERENCES employees(id) ON DELETE RESTRICT,job_id INTEGER NOT NULL REFERENCES jobs(id) ON DELETE RESTRICT,day TEXT NOT NULL,start INTEGER NOT NULL CHECK(start>=0),finish INTEGER NOT NULL CHECK(finish<=24 AND finish>start))");
 for (const string table : {"employees", "jobs"}) {
  bool found=false; for(auto r:d.run("PRAGMA table_info("+table+")")) if(r[1]=="department") found=true;
  if(!found){ d.run("ALTER TABLE "+table+" ADD COLUMN department TEXT NOT NULL DEFAULT 'General'"); d.run("UPDATE "+table+" SET department=skill WHERE skill IN ('Mechanical','Electrical')"); }
 }
 d.run("CREATE INDEX IF NOT EXISTS schedule_idx ON assignments(employee_id,day,start)");
}


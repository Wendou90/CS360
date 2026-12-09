#include "Tests.h"
#include "Scheduler.h"
#include "Reports.h"
#include <iostream>
#include <stdexcept>
#include <fstream>
using namespace std;
void require(bool ok){if(!ok)throw runtime_error("Test failed");}
void tests(){
 Database d(":memory:");schema(d);seed(d);seed(d);
 require(d.run("SELECT count(*) FROM employees")[0][0]=="50");
 require(d.run("SELECT count(*) FROM jobs")[0][0]=="200");
 require(d.run("SELECT count(DISTINCT department) FROM employees")[0][0]=="5");
 require(validDate("2028-02-29")&&!validDate("2026-02-29"));
 require(overlaps(8,10,9,11)&&!overlaps(8,10,10,12));
 d.run("INSERT INTO employees VALUES(1,'Test employee','Test skill',8,17,8,'Test department')");
 d.run("INSERT INTO jobs VALUES(1,'Test job','Test skill',4,1,'2099-12-31','Open','Test department')");
 d.run("INSERT INTO jobs VALUES(2,'Other job','Test skill',4,1,'2099-12-31','Open','Other department')");
 assign(d,{"1","1","2026-12-01","8","10"});
 bool rejected=false;try{assign(d,{"1","1","2026-12-01","9","11"});}catch(...){rejected=true;}require(rejected);
 rejected=false;try{assign(d,{"1","2","2026-12-01","10","12"});}catch(...){rejected=true;}require(rejected);
 require(d.run(workload,{"2026-12-01"})[0][3]=="2");
 cout<<"PASS: seed counts, repeat seeding, departments, dates, overlap, department rejection, workload\n";
}

#include "Menu.h"
#include "Scheduler.h"
#include "Reports.h"
#include <iostream>
#include <iomanip>
#include <algorithm>
#include <stdexcept>
#include <fstream>
using namespace std;
string ask(const string& prompt){cout<<prompt<<": ";string s;if(!getline(cin,s))throw runtime_error("Input closed");return s;}
string num(const string& p,int lo,int hi){return to_string(number(ask(p),lo,hi));}
string date(const string& p){auto s=ask(p+" (YYYY-MM-DD)");if(!validDate(s))throw runtime_error("Invalid date");return s;}
void show(vector<Row> rows, const Row& headers, const string& title,
          vector<size_t> timeColumns = {}, vector<size_t> hourColumns = {},
          int priorityColumn = -1) {
    cout << "\n=== " << title << " ===\n";
    if (rows.empty()) { cout << "No records\n"; return; }
    vector<size_t> widths;
    for (const auto& h : headers) widths.push_back(h.size());
    for (auto& r : rows) {
        for (auto i : timeColumns) {
            if (r[i].size() == 1) r[i] = "0" + r[i];
            r[i] += ":00";
        }
        for (auto i : hourColumns) r[i] += " hrs";
        if (priorityColumn >= 0) {
            auto& v = r[priorityColumn];
            v = v == "1" ? "High" : v == "2" ? "Medium" : "Low";
        }
        for (size_t i = 0; i < headers.size(); ++i)
            widths[i] = max(widths[i], r[i].size());
    }
    auto print = [&](const Row& r) {
        for (size_t i = 0; i < headers.size(); ++i) {
            if (i) cout << " | ";
            cout << left << setw(static_cast<int>(widths[i])) << r[i];
        }
        cout << '\n';
    };
    print(headers);
    for (size_t i = 0; i < widths.size(); ++i) {
        if (i) cout << "-+-";
        cout << string(widths[i], '-');
    }
    cout << '\n';
    for (const auto& r : rows) print(r);
    cout << rows.size() << " record(s)\n";
}
void showJobs(vector<Row> rows) {
    show(rows, {"ID", "Job title", "Required skill", "Estimated hours", "Priority", "Due date", "Status", "Department"}, "JOB DIRECTORY", {}, {3}, 4);
}
void menu(Database& d){while(cin){cout<<"\nWORKSHOP SCHEDULER\n1 Add employee  2 List employees  3 Add job  4 List jobs\n5 Assign  6 Schedule  7 Daily workload  8 Forecast  9 Filter jobs\n10 Export CSV  11 Seed data  12 Update employee name  13 Update job status\n14 Remove assignment  0 Exit\n";try{auto c=ask("Choice");if(c=="0")break;
 if(c=="1"){Row r={num("ID",1,1000000),ask("Name"),ask("Skill"),num("Shift start (24-hour clock)",0,23),num("Shift end (24-hour clock)",1,24),num("Available hours",1,24),ask("Department")};d.run("INSERT INTO employees(id,name,skill,shift_start,shift_end,hours,department) VALUES(?,?,?,?,?,?,?)",r);}
 else if(c=="2")show(d.run("SELECT id,name,department,skill,shift_start,shift_end,hours FROM employees ORDER BY id"), {"ID","Employee name","Department","Skill","Shift start","Shift end","Daily capacity"}, "EMPLOYEE DIRECTORY", {4,5}, {6});
 else if(c=="3"){Row r={num("ID",1,1000000),ask("Title"),ask("Skill"),num("Estimated hours",1,100000),num("Priority (1 high, 3 low)",1,3),date("Due date"),"Open",ask("Department")};d.run("INSERT INTO jobs(id,title,skill,hours,priority,due,status,department) VALUES(?,?,?,?,?,?,?,?)",r);}
 else if(c=="4")showJobs(d.run("SELECT id,title,skill,hours,priority,due,status,department FROM jobs ORDER BY priority,id"));
 else if(c=="5")assign(d,{num("Employee ID",1,1000000),num("Job ID",1,1000000),date("Day"),num("Start hour",0,23),num("End hour",1,24)});
 else if(c=="6"){auto id=ask("Employee ID (blank for all)");auto from=date("From"),to=date("To");if(from>to)throw runtime_error("Invalid range");show(d.run(schedule+" WHERE a.day BETWEEN ? AND ? AND (?='' OR e.id=?) ORDER BY a.day,a.start",{from,to,id,id}), {"Assignment ID","Employee","Job","Date","Start","End"}, "WORK SCHEDULE", {4,5});}
 else if(c=="7")show(d.run(workload,{date("Day")}), {"ID","Employee","Daily capacity","Assigned hours","Remaining hours","Utilization"}, "DAILY WORKLOAD", {}, {2,3,4});
 else if(c=="8")show(forecast(d), {"Job ID","Job title","Remaining hours","Daily skill capacity","Estimated workdays"}, "CAPACITY FORECAST", {}, {2,3});
 else if(c=="9"){auto s=ask("Status (blank for all)"),p=ask("Priority (blank for all)"),e=ask("Employee ID (blank for all)");showJobs(d.run("SELECT j.id,j.title,j.skill,j.hours,j.priority,j.due,j.status,j.department FROM jobs j WHERE (?='' OR status=?) AND (?='' OR priority=?) AND (?='' OR EXISTS(SELECT 1 FROM assignments a WHERE a.job_id=j.id AND a.employee_id=?))",{s,s,p,p,e,e}));}
 else if(c=="10"){csv(d.run(schedule+" ORDER BY a.day,a.start"));cout<<"Saved schedule.csv\n";}
 else if(c=="11")seed(d);
 else if(c=="12"){auto id=num("Employee ID",1,1000000);d.run("UPDATE employees SET name=? WHERE id=?",{ask("New name"),id});}
 else if(c=="13"){auto id=num("Job ID",1,1000000);d.run("UPDATE jobs SET status=? WHERE id=?",{ask("Open / In progress / Done"),id});}
 else if(c=="14")d.run("DELETE FROM assignments WHERE id=?",{num("Assignment ID",1,1000000)});
 else cout<<"Unknown choice\n";
 }catch(const exception& e){cout<<"Error: "<<e.what()<<'\n';}}}


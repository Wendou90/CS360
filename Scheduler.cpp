#include "Scheduler.h"
#include <iostream>
#include <stdexcept>
#include <fstream>
#include <random>
using namespace std;
int number(const string& s,int lo,int hi){size_t n=0;int x=stoi(s,&n);if(n!=s.size()||x<lo||x>hi)throw runtime_error("Invalid number");return x;}
bool validDate(const string& s){if(s.size()!=10||s[4]!='-'||s[7]!='-')return false;for(int i:{0,1,2,3,5,6,8,9})if(s[i]<'0'||s[i]>'9')return false;int y=stoi(s.substr(0,4)),m=stoi(s.substr(5,2)),d=stoi(s.substr(8,2));int days[]={31,28,31,30,31,30,31,31,30,31,30,31};return y>0&&m>=1&&m<=12&&d>=1&&d<=days[m-1]+(m==2&&y%4==0&&(y%100!=0||y%400==0));}
bool overlaps(int a,int b,int c,int d){return a<d&&c<b;}
void assign(Database& d,const Row& a){ // employee, job, date, start, finish
 if(a.size()!=5||!validDate(a[2]))throw runtime_error("Invalid assignment date");int start=number(a[3],0,23),end=number(a[4],1,24);if(end<=start)throw runtime_error("End must follow start");
 auto e=d.run("SELECT skill,shift_start,shift_end,hours,department FROM employees WHERE id=?",{a[0]});auto j=d.run("SELECT skill,status,due,hours,department FROM jobs WHERE id=?",{a[1]});if(e.empty()||j.empty())throw runtime_error("Employee or job not found");
 if(e[0][4]!=j[0][4]||e[0][0]!=j[0][0]||j[0][1]=="Done"||a[2]>j[0][2])throw runtime_error("Skill, status or due date conflict");
 if(start<stoi(e[0][1])||end>stoi(e[0][2]))throw runtime_error("Outside shift");int total=end-start;
 for(auto r:d.run("SELECT start,finish FROM assignments WHERE employee_id=? AND day=?",{a[0],a[2]})){if(overlaps(start,end,stoi(r[0]),stoi(r[1])))throw runtime_error("Overlapping assignment");total+=stoi(r[1])-stoi(r[0]);}
 if(total>stoi(e[0][3]))throw runtime_error("Daily capacity exceeded");
 auto booked=d.run("SELECT COALESCE(SUM(finish-start),0) FROM assignments WHERE job_id=?",{a[1]});if(stoi(booked[0][0])+end-start>stoi(j[0][3]))throw runtime_error("Job hours exceeded");
 d.run("INSERT INTO assignments(employee_id,job_id,day,start,finish) VALUES(?,?,?,?,?)",a);
}
void seed(Database& d){
    struct Specialty { const char* department; const char* skill; const char* task; };
    const Specialty specialties[] = {
        {"Mechanical","Engine repair","Engine overhaul"},
        {"Mechanical","Hydraulics","Hydraulic pump replacement"},
        {"Electrical","Generator repair","Generator repair"},
        {"Electrical","Wiring","Wiring harness replacement"},
        {"Diagnostics","Troubleshooting","Fault diagnosis"},
        {"Diagnostics","Inspection","Equipment inspection"},
        {"Welding","Fabrication","Frame fabrication"},
        {"Welding","Arc welding","Cracked bracket repair"},
        {"Maintenance","Preventive maintenance","Oil and filter change"},
        {"Maintenance","Lubrication","Bearing lubrication"}
    };
    const string first[]={"James","Sarah","David","Emily","Michael","Amina","Daniel","Fatima","Robert","Grace"};
    const string last[]={"Miller","Johnson","Diallo","Williams","Brown"};
    mt19937 rng(360);
    auto pick=[&](int a,int b){return uniform_int_distribution<int>(a,b)(rng);};
    // Reserved sample IDs avoid overwriting manually entered records.
    d.run("BEGIN");
    try {
        // Rename only legacy sample records, preserving IDs and assignments.
        for(int i=1;i<=10;++i){
            d.run("UPDATE employees SET name=? WHERE id=? AND name=?",
                {first[i-1]+" "+last[0],to_string(i),"Employee "+to_string(i)});
        }
        for(int i=0;i<50;++i){
            auto sp=specialties[i%10]; int start=pick(7,10), length=pick(7,9);
            d.run("INSERT OR IGNORE INTO employees(id,name,skill,shift_start,shift_end,hours,department) VALUES(?,?,?,?,?,?,?)",
                {to_string(900001+i),first[i%10]+" "+last[(i/10+1)%5],sp.skill,to_string(start),to_string(start+length),to_string(length-1),sp.department});
        }
        for(int i=0;i<200;++i){
            auto sp=specialties[pick(0,9)];
            auto due=d.run("SELECT date('now','localtime',?)",{"+"+to_string(pick(3,60))+" days"})[0][0];
            d.run("INSERT OR IGNORE INTO jobs(id,title,skill,hours,priority,due,status,department) VALUES(?,?,?,?,?,?,?,?)",
                {to_string(900001+i),string(sp.task)+" - Unit "+to_string(i+1),sp.skill,to_string(pick(1,16)),to_string(pick(1,3)),due,"Open",sp.department});
        }
        d.run("COMMIT");
    } catch (...) { d.run("ROLLBACK"); throw; }
    cout<<"Sample data ready (50 employees, 200 jobs on a fresh database).\n";
}

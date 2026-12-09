#include "Reports.h"
#include <iostream>
#include <stdexcept>
#include <fstream>
using namespace std;
const string schedule="SELECT a.id,e.name,j.title,a.day,a.start,a.finish FROM assignments a JOIN employees e ON e.id=a.employee_id JOIN jobs j ON j.id=a.job_id";
const string workload="SELECT e.id,e.name,e.hours,COALESCE(SUM(a.finish-a.start),0),e.hours-COALESCE(SUM(a.finish-a.start),0),CASE WHEN COALESCE(SUM(a.finish-a.start),0)>e.hours THEN 'Overloaded' WHEN COALESCE(SUM(a.finish-a.start),0)<e.hours THEN 'Under-utilized' ELSE 'Full' END FROM employees e LEFT JOIN assignments a ON a.employee_id=e.id AND a.day=? GROUP BY e.id";
void csv(const vector<Row>& rows){ofstream f("schedule.csv");if(!f)throw runtime_error("Cannot open CSV");f<<"ID,Employee,Job,Date,Start,End\n";for(auto& r:rows){for(size_t i=0;i<r.size();++i){if(i)f<<',';f<<'"';for(char c:r[i]){if(c=='"')f<<'"';f<<c;}f<<'"';}f<<'\n';}if(!f)throw runtime_error("CSV write failed");}
vector<Row> forecast(Database& d){return d.run("SELECT j.id,j.title,MAX(0,j.hours-COALESCE((SELECT SUM(finish-start) FROM assignments WHERE job_id=j.id),0)),COALESCE((SELECT SUM(hours) FROM employees WHERE skill=j.skill AND department=j.department),0),CASE WHEN COALESCE((SELECT SUM(hours) FROM employees WHERE skill=j.skill AND department=j.department),0)=0 THEN 'No capacity' ELSE printf('%.2f',1.0*MAX(0,j.hours-COALESCE((SELECT SUM(finish-start) FROM assignments WHERE job_id=j.id),0))/(SELECT SUM(hours) FROM employees WHERE skill=j.skill AND department=j.department)) END FROM jobs j WHERE status!='Done'");}

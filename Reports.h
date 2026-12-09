#pragma once
#include "Database.h"
extern const std::string schedule;
extern const std::string workload;
void csv(const std::vector<Row>& rows);
std::vector<Row> forecast(Database& d);

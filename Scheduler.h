#pragma once
#include "Database.h"
int number(const std::string& s,int lo,int hi);
bool validDate(const std::string& s);
bool overlaps(int a,int b,int c,int d);
void assign(Database& d,const Row& a);
void seed(Database& d);

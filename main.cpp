#include "Menu.h"
#include "Tests.h"
#include <iostream>
#include <stdexcept>
#include <fstream>
using namespace std;
int main(int argc,char** argv){try{if(argc>1&&string(argv[1])=="--test"){tests();return 0;}Database d("workshop.db");schema(d);menu(d);return 0;}catch(const exception& e){cerr<<e.what()<<"\n";return 1;}}

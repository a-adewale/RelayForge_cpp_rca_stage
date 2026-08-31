#pragma once
#include <cstdlib>
#include <iostream>
#define RF_CHECK(x) do{if(!(x)){std::cerr<<"CHECK failed: " #x " at "<<__FILE__<<":"<<__LINE__<<"\n";return 1;}}while(0)

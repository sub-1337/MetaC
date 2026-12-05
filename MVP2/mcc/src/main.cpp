#include <iostream>
//#include <spdlog/spdlog.h>
#include "lexer.h"

using namespace std;

int main()
{
    //spdlog::set_level(spdlog::level::debug);
    //spdlog::warn("fuck");
    
    mc::lexer l;
    l.parse("let abc = 10;");

    return 0;
}

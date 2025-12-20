#include "server.h"
#include <iostream>
int main()
{
    std::cout << "Main started" << std::endl;
    Server server(6379);
    server.start();
    return 0;
}

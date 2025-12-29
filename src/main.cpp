#include "server.h"
#include "event_loop.h"
#include <iostream>
int main()
{
    std::cout << "Main started" << std::endl;
    Server server(6379);
    EventLoop loop(server);
    loop.run();
    return 0;
}

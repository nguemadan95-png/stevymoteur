#ifndef SERVER_H
#define SERVER_H

#include <string>


class Server
{

public:

    Server();

    void start();

    void sendMessage(std::string message);

};


#endif
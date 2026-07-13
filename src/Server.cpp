#include "Server.h"
#include <iostream>

Server::Server()
{

}

void Server::start()
{
    std::cout << "==================================" << std::endl;
    std::cout << "     STV FOOTBALL ENGINE" << std::endl;
    std::cout << "==================================" << std::endl;
    std::cout << "Serveur démarré." << std::endl;
    std::cout << "En attente de STV FOOTBALL..." << std::endl;
}

void Server::sendMessage(std::string message)
{
    std::cout << "[STV FOOTBALL] " << message << std::endl;
}
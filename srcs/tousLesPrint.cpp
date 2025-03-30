#include "Server.hpp"

#define BROWN "\033[38;5;94m"
#define RESET "\033[0m"

void printChannels(Server& server)
{
    if (server.getMapChannel().empty())
	{
        std::cout << BROWN << "Aucun channel existant." << RESET << std::endl;
        return;
    }

    std::cout << BROWN << "Liste des channels :" << RESET << std::endl;

    for (std::map<std::string, channel>::iterator it = server.getMapChannel().begin();
         it != server.getMapChannel().end(); ++it)
		 { 
        std::cout << BROWN << "-------- " << it->first << " --------" << RESET << std::endl;

        std::cout << BROWN << "list Client : " << RESET;
        std::set<int>::iterator itSet;
        for (itSet = it->second.listClient.begin(); itSet != it->second.listClient.end(); ++itSet)
            std::cout << BROWN << *itSet << " " << RESET;
        std::cout << std::endl;

        std::cout << BROWN << "list Admin : " << RESET;
        for (itSet = it->second.listAdmin.begin(); itSet != it->second.listAdmin.end(); ++itSet)
            std::cout << BROWN << *itSet << " " << RESET;
        std::cout << std::endl;

        std::cout << BROWN << "createur =  " << it->second.creator << RESET << std::endl;
    }
}
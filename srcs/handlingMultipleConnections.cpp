#include "Server.hpp"

#include <stdio.h>

int	connectClientToServer(Server &server);

#include <iostream>
#include <vector>
#include <poll.h>
#include <sys/socket.h>
#include <unistd.h>

int handlingMultipleConnections(Server &server)
{
    std::vector<pollfd> fds;

    // Ajouter stdin (entrée utilisateur)
    pollfd stdinPoll;
    stdinPoll.fd = STDIN_FILENO;
    stdinPoll.events = POLLIN;
    fds.push_back(stdinPoll);

    // Ajouter le socket serveur
    pollfd serverPoll;
    serverPoll.fd = server.getFdServer();
    serverPoll.events = POLLIN;
    fds.push_back(serverPoll);

    while (true)
    {
        if (poll(fds.data(), fds.size(), -1) < 0)
        {
            perror("poll");
            return -1;
        }

        // Vérifier si l'utilisateur tape une commande
        if (fds[0].revents & POLLIN)
        {
            std::string input;
            std::getline(std::cin, input);
            if (input == "EXIT")
                break;
        }

        // Vérifier si une nouvelle connexion arrive
        if (fds[1].revents & POLLIN)
        {
            int newClient = accept(server.getFdServer(), 0, 0);
            if (newClient < 0)
            {
                perror("accept");
                continue;
            }

            std::cout << "Nouveau client connecté: " << newClient << std::endl;
            
            pollfd clientPoll;
            clientPoll.fd = newClient;
            clientPoll.events = POLLIN;
            fds.push_back(clientPoll);
        }

        // Vérifier les clients connectés
        for (size_t i = 2; i < fds.size(); i++)
        {
            if (fds[i].revents & POLLIN)
            {
                char buffer[1024];
                int bytesRead = recv(fds[i].fd, buffer, sizeof(buffer) - 1, 0);

                if (bytesRead > 0)
                {
                    buffer[bytesRead] = '\0';
                    std::cout << "Client " << fds[i].fd << " dit: " << buffer << std::endl;
                }
                else
                {
                    std::cout << "Client " << fds[i].fd << " déconnecté." << std::endl;
                    close(fds[i].fd);
                    fds.erase(fds.begin() + i);
                    i--; // Ajuster l’index après suppression
                }
            }
        }
    }

    return 0;
}



int	connectClientToServer(Server &server)
{
	struct sockaddr_in	addrClient; // va permettre d'avoir l'adresse ip pas besoin de stocker a long terme
	int					fdClient;

	fdClient = server.createSocketClientServer((struct sockaddr*)&addrClient);
	if (fdClient == -1)
	{
		std::cerr << "Error : Client socket cant be created" << std::endl;
		//return (-1);
		//creer client et ajouter au serveur
	}
	else
		server.addClient(fdClient);     //add une autentification
	//creer client et ajouter au container
	server.printVecClient();

	//close(fdClient); //pas close dans irc, stocker
	return (0);
}
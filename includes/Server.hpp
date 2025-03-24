#ifndef SERVER_HPP
#define SERVER_HPP

#include <sys/socket.h>
#include <sys/types.h>
#include <iostream>
#include <unistd.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <cstring> // strlen
#include <cstdlib>
#include <poll.h>
#include <vector>
#include <cstdio>
#include <string>
#include "Client.hpp"
#include "channel.hpp"

int parsing(int ac, char **av);

typedef struct
{
	std::string PASS;
	std::string NICK;
	std::string USER;
} Info;

#define BACKLOG 5 // noombre de connexions en attentes

class Server
{
private:
	struct sockaddr_in _addrServer;
	int _fdServer;
	int _port;
	std::string _password;

public:
	std::vector<Client> _vecClient;
	std::vector<channel> _vecChannel;

	Server();
	Server(int port, const std::string &password);
	Server(const Server &other);
	Server &operator=(const Server &other);
	~Server();

	// method
	int getFdServer(void);
	Client *createClientServer(struct sockaddr *client);
	int fillClientInformations(int fdClient, Info &clientInfo);
	std::string getInfo(const std::string &message, const std::string &str);
	int checkPassword(int socketClient);
	void addClient(Client &client);
	void printVecClient();
};

int handlingMultipleConnections(Server &server);

#endif

/*int handlingMultipleConnections(Server &server)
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
			struct sockaddr_in	addrClient;
			//int newClient = accept(server.getFdServer(), 0, 0);
			int newClient = server.createSocketClientServer((struct sockaddr*)&addrClient);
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
}*/
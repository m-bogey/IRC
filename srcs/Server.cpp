#include "Server.hpp"

Server::Server() : _password("default")
{
	_addrServer.sin_family = AF_INET;
	_addrServer.sin_addr.s_addr = INADDR_ANY;
	_addrServer.sin_port = htons(8080); // port par default;
	_socketServer = socket(AF_INET, SOCK_STREAM, 0);
	if (_socketServer == -1)
	{
		close(_socketServer);
		throw std::runtime_error("Error : creation socket failed");
	}
	if (bind(_socketServer, (struct sockaddr *)&_addrServer, sizeof(_addrServer)) == -1)
	{
		close(_socketServer);
		throw std::runtime_error("Error : socket can't be bind with server address");
	}
	if (listen(_socketServer, BACKLOG) == -1)
	{
		close(_socketServer);
		throw std::runtime_error("Error : socket can't be in listen mode");
	}
	std::cout << "Listening on port : " << 8080 << std::endl;
}

Server::Server(int port, const std::string &password): _password(password)
{
	_addrServer.sin_family = AF_INET;
	_addrServer.sin_addr.s_addr = INADDR_ANY;
	_addrServer.sin_port = htons(port); // port personnaliser;
	_socketServer = socket(AF_INET, SOCK_STREAM, 0);
	if (_socketServer == -1)
	{
		close(_socketServer);
		throw std::runtime_error("Error : creation socket failed");
	}
	if (bind(_socketServer, (struct sockaddr *)&_addrServer, sizeof(_addrServer)) == -1)
	{
		close(_socketServer);
		throw std::runtime_error("Error : socket can't be bind with server address");
	}
	if (listen(_socketServer, BACKLOG) == -1)
	{
		close(_socketServer);
		throw std::runtime_error("Error : socket can't be in listen mode");
	}
	std::cout << "Listening on port : " << port << std::endl;
}

Server::~Server()
{
	close(_socketServer);
}

Server::Server(const Server &other)
{
	*this = other;
}

Server	&Server::operator=(const Server &other)
{
	(void)other;
	return (*this);
	//copier toutes les valeurs
	//lancer le serveur aussi ??
}

#include <cstring>

int	Server::acceptClientConnexion(struct sockaddr *client)
{
	socklen_t client_len = sizeof(client);
	int	socketClient = accept(_socketServer, client, &client_len);
	std::cout << "Connexion établie" << std::endl;

	char message[18] = "Bonjour jeune ami";
	if (send(socketClient, message, strlen(message), 0) == -1)
	{
		std::cerr << "message can't be send" << std::endl;
		return (-1);
	}
	return (socketClient);
}

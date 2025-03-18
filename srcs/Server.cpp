#include "Server.hpp"

Server::Server() : _password("default")
{
	_addrServer.sin_family = AF_INET;
	_addrServer.sin_addr.s_addr = INADDR_ANY;
	_addrServer.sin_port = htons(8080); // port par default;
	_fdServer = socket(AF_INET, SOCK_STREAM, 0);
	if (_fdServer == -1)
	{
		close(_fdServer);
		throw std::runtime_error("Error : creation socket failed");
	}
	if (bind(_fdServer, (struct sockaddr *)&_addrServer, sizeof(_addrServer)) == -1)
	{
		close(_fdServer);
		throw std::runtime_error("Error : socket can't be bind with server address");
	}
	if (listen(_fdServer, BACKLOG) == -1)
	{
		close(_fdServer);
		throw std::runtime_error("Error : socket can't be in listen mode");
	}
	std::cout << "Listening on port : " << 8080 << std::endl;
}

Server::Server(int port, const std::string &password): _port(port) , _password(password)
{
	_addrServer.sin_family = AF_INET;
	_addrServer.sin_addr.s_addr = INADDR_ANY;
	_addrServer.sin_port = htons(_port); // port personnaliser;
	_fdServer = socket(AF_INET, SOCK_STREAM, 0);
	if (_fdServer == -1)
	{
		close(_fdServer);
		throw std::runtime_error("Error : creation socket failed");
	}
	int opt = 1;
	if (setsockopt(_fdServer, SOL_SOCKET, SO_REUSEADDR, &opt, sizeof(opt)) < 0)
	{
		;
	}
	if (fcntl(_fdServer, F_SETFL, O_NONBLOCK) < 0)
	{
		;
	}
	if (bind(_fdServer, (struct sockaddr *)&_addrServer, sizeof(_addrServer)) == -1)
	{
		close(_fdServer);
		throw std::runtime_error("Error : socket can't be bind with server address");
	}
	if (listen(_fdServer, BACKLOG) == -1)
	{
		close(_fdServer);
		throw std::runtime_error("Error : socket can't be in listen mode");
	}
	std::cout << "Listening on port : " << _port << std::endl;
}

Server::~Server()
{
	close(_fdServer);
}

Server::Server(const Server &other)
{
	*this = other;
}

int	Server::getFdServer(void)
{
	return (_fdServer);
}

Server	&Server::operator=(const Server &other)
{
	(void)other;
	return (*this);
	//copier toutes les valeurs
	//lancer le serveur aussi ??
}

int Server::checkPassword(int socketClient)
{
	const char *askPassword = "Password : ";
	if (send(socketClient, askPassword, strlen(askPassword), 0) == -1)
	{
		std::cerr << "Impossible d'envoyer la demande de mot de passe" << std::endl;
        close(socketClient);
        return (-1);
    }

	char buffer[256] = {0}; // stock reponse
	int bytesReceived = recv(socketClient, buffer, sizeof(buffer) - 1, 0);
	if (bytesReceived <= 0)
	{
        std::cerr << "Erreur lors de la réception du mot de passe" << std::endl;
        close(socketClient);
        return (-1);
    }

	buffer[bytesReceived - 1] = '\0';

	if (strcmp(buffer, _password.c_str()) != 0)
	{
		std::cerr << "Bad password" << std::endl;
		const char *errMsg = "Acces refused.";
		send(socketClient, errMsg, strlen(errMsg), 0);
		close(socketClient);
		return (-1);
	}
	return (0);
}

int	Server::createSocketClientServer(struct sockaddr *client)
{
	socklen_t client_len = sizeof(client);
	int	fdClient = accept(_fdServer, client, &client_len); // A Proteger ?
	std::cout << "Login attempt by a user..." << std::endl;

	// if (checkPassword(fdClient) == -1)
	// {
	// 	std::cout << "Login failed." << std::endl;
	// 	return (-1);
	// }
	std::cout << "Login established." << std::endl;
	char message[20] = "Hello new friend !\n";
	if (send(fdClient, message, strlen(message), 0) == -1)
	{
		std::cerr << "Message can't be send" << std::endl;
		return (-1);
	}
	return (fdClient);
}

void Server::addClient(int fdClient)
{
	_vecClient.push_back(createNewClient(fdClient));
}

void Server::printVecClient()
{
	for(size_t i = 0; i < _vecClient.size(); i++)
	{
		_vecClient[i].printInfoClient();
	}
}
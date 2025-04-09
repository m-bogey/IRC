#include "Server.hpp"

Server::Server() : _name("IRC_serv"), _password("default")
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

Server::Server(int port, const std::string &password): _name("IRC_serv"), _port(port) , _password(password)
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

	//rendre le socker reutilisable sans delai
	int opt = 1;
	if (setsockopt(_fdServer, SOL_SOCKET, SO_REUSEADDR, &opt, sizeof(opt)) != 0)
	{
		close(_fdServer);
		throw std::runtime_error("Error : setsockopt(SO_REUSEADDR) failed");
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

std::vector<Client>& Server::getVecClient()
{
	return (_vecClient);
}

std::map<std::string, channel>&	Server::getMapChannel()
{
	return (_mapChannel);
}

Server	&Server::operator=(const Server &other)
{
	(void)other;
	return (*this);
	//copier toutes les valeurs
	//lancer le serveur aussi ??
}

Client	*Server::createClientServer(struct sockaddr *client)
{
	Client	*newClient;
	Info	clientInfo;	
	
	socklen_t client_len = sizeof(client);
	int	fdClient = accept(_fdServer, client, &client_len); // A Proteger ?
	std::cout << "New user connected" << std::endl;

	newClient = new Client(fdClient);
	char message[20] = "Hello new friend !\n"; // a enlever
	if (send(fdClient, message, strlen(message), 0) == -1)
	{
		std::cerr << "Message can't be send" << std::endl;
		return (NULL);
	}
	return (newClient);
}

void Server::addClient(Client &client)
{
	_vecClient.push_back(client);
}

void Server::deleteClient(int fdClient)
{
	for (size_t i = 0; i < _vecClient.size(); ++i)
	{
		if (_vecClient[i].getFdClient() == fdClient)
		{
			//close(_vecClient[i].getFdClient()); -->mettre la plus tard ?
			_vecClient.erase(_vecClient.begin() + i); //efface le client du fd passer en parametre
		}
	}
}

Client &Server::getClient(int fdClient)
{
	size_t i = 0;

	while (i < _vecClient.size())
	{
		if (_vecClient[i].getFdClient() == fdClient)
			break ;
		++i;
	}
	return (_vecClient[i]);
}




void Server::printVecClient() //a enlever --> CREER DES SEGFAULT AU MOMENT DE LA DECONNEXIOON
{
	for(size_t i = 0; i < _vecClient.size(); i++)
	{
		_vecClient[i].printInfoClient();
	}
}

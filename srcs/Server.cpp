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

Server	&Server::operator=(const Server &other)
{
	(void)other;
	return (*this);
	//copier toutes les valeurs
	//lancer le serveur aussi ??
}

std::string	Server::getInfo(const std::string &message, const std::string &str)
{
	std::string	info;
	int pos;

	if (message.find(str) != std::string::npos)
	{
		pos = message.find(str);
		pos += 5;
		info = message.substr(pos, message.find('\r', pos) - pos);
	}
	return (info);
}

Client	*Server::createClientServer(struct sockaddr *client)
{
	
	Client	*newClient;
	Info	clientInfo;	
	
	socklen_t client_len = sizeof(client);
	int	fdClient = accept(_fdServer, client, &client_len); // A Proteger ?
	std::cout << "Login attempt by a user..." << std::endl;

	this->fillClientInformations(fdClient, clientInfo);
	if (clientInfo.PASS != _password)
	{
		std::cout << "Error : Wrong password" << std::endl;
		return (NULL);
	}
	newClient = new Client(fdClient, clientInfo.NICK, clientInfo.USER);

/*	if (checkPassword(fdClient) == -1)
	{
		std::cout << "Login failed." << std::endl;
		return (-1);
	}*/
	std::cout << "Login established." << std::endl;
	char message[20] = "Hello new friend !\n";
	if (send(fdClient, message, strlen(message), 0) == -1)
	{
		std::cerr << "Message can't be send" << std::endl;
		return (NULL);
	}
	return (newClient);
}

int Server::fillClientInformations(int fdClient, Info &clientInfo)
{
	char		str[256];
	bool		pass = false;
	bool		nick = false;
	bool		user = false;

	while (true)
	{
		if (pass == true && nick == true && user == true)
			break ;
		memset(str, 0, sizeof(str));
		if (recv(fdClient, str, sizeof(str), 0) == -1)
		{
			std::cout << "Error : recv" << std::endl;
			return (-1);
		}
		std::string	clientMessage(str);
		std::cout << "str = " << clientMessage << " *END*"<< std::endl;
		if (pass == false)
		{
			clientInfo.PASS = getInfo(clientMessage, "PASS");
			pass = true;
		}
		if (nick == false)
		{
			clientInfo.NICK = getInfo(clientMessage, "NICK");
			nick = true;
		}
		if (user == false)
		{
			clientInfo.USER = getInfo(clientMessage, "USER");
			user = true;
		}
	}
	return (0);
}

void Server::addClient(Client &client)
{
	_vecClient.push_back(client);
}

void Server::printVecClient()
{
	for(size_t i = 0; i < _vecClient.size(); i++)
	{
		_vecClient[i].printInfoClient();
	}
}

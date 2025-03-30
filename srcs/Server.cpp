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

Client	*Server::createClientServer(struct sockaddr *client)
{
	Client	*newClient;
	Info	clientInfo;	
	
	socklen_t client_len = sizeof(client);
	int	fdClient = accept(_fdServer, client, &client_len); // A Proteger ?
	std::cout << "Login attempt by a user..." << std::endl;

	// this->fillClientInformations(fdClient, clientInfo);
	// std::cout << "mdp entre par client :_" << clientInfo.PASS << "_" << std::endl;
	// std::cout << "mdp du serveur :_" << _password << "_" << std::endl;
	// if (clientInfo.PASS != _password)
	// {
	// 	std::cout << "Error : Wrong password" << std::endl;
	// 	return (NULL);
	// }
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
		std::cout << clientMessage << "\n";
		if (pass == false)
		{
			clientInfo.PASS = getInfo(clientMessage, "PASS", pass);
			std::cout << "pass = " << pass << std::endl;
		}
		if (nick == false)
		{
			clientInfo.NICK = getInfo(clientMessage, "NICK", nick);
			std::cout << "nick = " << nick << std::endl;
		}
		if (user == false)
		{
			clientInfo.USER = getInfo(clientMessage, "USER", user);
			std::cout << "user = " << user << std::endl;
		}
	}
std::cout << "hello" << "\n";
	return (0);
}

std::string	Server::getInfo(const std::string &message, const std::string &str, bool &status)
{
	std::string	info;
	int pos;

	if (message.find(str) != std::string::npos)
	{
		pos = message.find(str);
		pos += 5;
		if (message.find("\r") != std::string::npos)
			info = message.substr(pos, message.find('\r', pos) - pos); //hexchat
		else
			info = message.substr(pos, message.find('\n', pos) - pos); //nc
		status = true;
	}
	return (info);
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
			_vecClient.erase(_vecClient.begin() + i); //efface le client du fd passer en parametre
	}
}

void Server::printVecClient()
{
	for(size_t i = 0; i < _vecClient.size(); i++)
	{
		_vecClient[i].printInfoClient();
	}
}

std::vector<Client>& Server::getVecClient()
{
	return (_vecClient);
}

std::map<std::string, channel>&	Server::getMapChannel()
{
	return (_mapChannel);
}
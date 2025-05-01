#include "Server.hpp"

Server::Server() : _name("IRC_serv"), _password("default"), _fdBot(-2)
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

Server::Server(int port, const std::string &password): _name("IRC_serv"), _port(port) , _password(password), _fdBot(-2)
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
	/*int fd;
	  for (size_t i = 0; i < _vecClient.size(); ++i)
	  {
	  fd = _vecClient[i].getFdClient();
	  if (fd != -1)
	  close(fd);
	  }
	  _vecClient.clear();*/

	std::vector<Client>::iterator					it_vec = _vecClient.begin();

	for (; it_vec != _vecClient.end(); ++it_vec)
	{
		this->deleteClient(_vecClient[i].getFdClient());
	}
	close(_fdServer);

	for (size_t i = 0; i < _vecClient.size(); ++i)
	{
		this->deleteClient(_vecClient[i].getFdClient());
	}
	close(_fdServer);
}

std::vector<Client>& Server::getVecClient()
{
	return (_vecClient);
}

std::map<std::string, channel>&	Server::getMapChannel()
{
	return (_mapChannel);
}

void	Server::erasePollFd(int fdClient)
{
	for (size_t i = 0; i < _fds.size(); ++i)
	{
		if (_fds[i].fd == fdClient)
		{
			_fds.erase(_fds.begin() + i);
		}
	}
}
void	Server::initBot(void)
{
	Client bot(_fdBot, _name.c_str());

	bot.setNickname("Patrick");
	bot.setUsername("bot");
	bot.nickIsValid();
	bot.userIsValid();
	_vecClient.push_back(bot);
}

void	Server::deleteClient(int fdClient)
{
	std::map<std::string, channel>::iterator	it = _mapChannel.begin();
	std::vector<Client>::iterator					it_vec = _vecClient.begin();

	for (; it != _mapChannel.end(); it++)
	{
		if (it->second.listClient.find(fdClient) != it->second.listClient.end())
		{
			it->second.listClient.erase(fdClient);
			channelSend(it->second, fdClient, "QUIT", it->first, getClient(fdClient).getNickname());
		}
	}
	it = _mapChannel.begin();
	for (; it != _mapChannel.end(); it++)
	{
		if (it->second.listAdmin.find(fdClient) != it->second.listAdmin.end())
		{
			it->second.listAdmin.erase(fdClient);
		}
	}
	for (; it_vec != _vecClient.end(); ++it_vec)
	{
		if (it_vec->getFdClient() == fdClient)
		{
			std::cout << "fd = " << it_vec->getFdClient() << std::endl;
			//	if (fdClient != -2)
			close(it_vec->getFdClient());
			//		_vecClient.erase(it_vec);
		}
	}
	_vecClient.clear();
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

void	Server::validRegistration(int fdClient)
{
	Client &client = this->getClient(fdClient);

	if (client.getRegistration() == true)
		return ;
	if (client.isNickValid() == true && client.isUserValid() == true)
		client.setRegistration();
}

void	Server::welcomeUser(Client &client)
{
	std::string	prefix = ":" + client.getNickname() + "!" + client.getUsername() + "@" + client.getIp();
	std::string response = "Welcome to the Internet Relay Network" + prefix + "\n" +
		"Your host is " + _name + ", running version 1.42\n" +
		"This server was created 01/04/2025" +
		_name + " 1.42 itkol";
	//	if (send(fdClient, response.c_str(), response.size(), 0) == -1)
}

int	Server::getFdClientByNickName(std::string nickName)
{
	std::vector<Client>::iterator it = _vecClient.begin();

	for(; it != _vecClient.end(); it++)
	{
		if (it->getNickname() == nickName)
			return (it->getFdClient());
	}
	return (-1);
}

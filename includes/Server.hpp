#ifndef SERVER_HPP
# define SERVER_HPP

# include <sys/socket.h>
# include <sys/types.h>
# include <iostream>
# include <unistd.h>
# include <netinet/in.h>
# include <arpa/inet.h>
#include <cstring> // strlen
#include <cstdlib>
#include <poll.h>
#include <vector>
#include "Client.hpp"
#include "Channel.hpp"
#include <fcntl.h>

int parsing(int ac, char** av);

# define BACKLOG 5 //noombre de connexions en attentes

class	Server
{
	private : 
		struct sockaddr_in		_addrServer;
		int						_fdServer;
		int						_port;
		std::string				_password;
		std::vector<Client>		_vecClient;
		std::vector<Channel>	_vecChannel;

	public :

		Server();
		Server(int port, const std::string &password);
		Server(const Server &other);
		Server	&operator=(const Server &other);
		~Server();

		//method
		int	getFdServer(void);
		int	createSocketClientServer(struct sockaddr *client);
		int checkPassword(int socketClient);

		void addClient(int fdClient);
		void printVecClient();
};

int	handlingMultipleConnections(Server &server);

#endif
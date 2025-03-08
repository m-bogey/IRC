#ifndef SERVER_HPP
# define SERVER_HPP

# include <sys/socket.h>
# include <sys/types.h>
# include <iostream>
# include <unistd.h>
# include <netinet/in.h>
# include <arpa/inet.h>
#include <cstring> // strlen

# define BACKLOG 5 //noombre de connexions en attentes

class	Server
{
	private : 
		struct sockaddr_in	_addrServer;
	//	struct sockaddr_in	_client_addr; // a envoyer 
		int					_socketServer;
		int					_port;
		std::string			_password;

	public :

		Server();
		Server(int port, const std::string &password);
		Server(const Server &other);
		Server	&operator=(const Server &other);
		~Server();

		//method
		int	acceptClientConnexion(struct sockaddr *client);
		int checkPassword(int socketClient);
};

#endif

#ifndef	CLIENT_HPP
# define CLIENT_HPP

#include <netinet/in.h>
#include <string>
#include <iostream>
#include <cstring>

class	Client
{
	private :
		//struct sockaddr_in	_addrClient; //voir si besoin
		int					_fdClient;
		std::string			_username;
		std::string			_nickname;
		bool				_isOperator;
		bool				_isPass;
		bool				_isNick;
		bool				_isUser;
	
	public :
		Client();
		Client(int fdClient, std::string nickname, std::string username);
		~Client();
		Client(const Client &other);
		Client&	operator=(const Client &other);

		int&			getFdClient();
		std::string&	getUsername();
		std::string&	getNickname();
		bool&			getIsOperator();
		void			printInfoClient();

};
//Client createNewClient(int socketClient);

#endif

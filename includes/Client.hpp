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
		bool				_registered;
		std::string			_buffer;
		Client();

	public :

		std::string			_ipAddress;

		Client(int fdClient, char *ip);
		~Client();
		Client(const Client &other);
		Client&	operator=(const Client &other);

		int				getFdClient();
		std::string&	getUsername();
		std::string&	getNickname();
		std::string		getIp();
		std::string&	getBuffer();
		void			setNickname(const std::string &nick);
		void			nickisValid();
		bool			isNickValid();
		bool			getPass();
		void			setPass();
		bool			&getIsOperator();
		void			validRegistration();
		bool			isRegistered();
		void			printInfoClient();

};

#endif

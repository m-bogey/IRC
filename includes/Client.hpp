#ifndef	CLIENT_HPP
# define CLIENT_HPP

#include <netinet/in.h>
#include <string>
#include <iostream>
#include <cstring>

#define NBCHANNELMAX 10

class	Client
{
	private :
		//struct sockaddr_in	_addrClient; //voir si besoin
		int					_fdClient;
		std::string			_username;
		std::string			_nickname;
		bool				_isPass;
		bool				_isNick;
		bool				_isUser;
		std::string			_buffer;
		std::string			_ipAddress;
		int					_nbChannels;
		Client();

	public :

		Client(int fdClient, std::string ip);
		~Client();
		Client(const Client &other);
		Client&	operator=(const Client &other);

		int				getFdClient();
		std::string&	getUsername();
		std::string&	getNickname();
		std::string		getIp();
		std::string&	getBuffer();
		void			setNickname(const std::string &nick);
		void			setUsername(const std::string &user);
		void			nickIsValid();
		void			userIsValid();
		bool			isNickValid();
		bool			isUserValid();
		bool			getPass();
		void			setPass();
		bool			isRegistered();
		void			printInfoClient();
		int				getNbChannel();
		void			setNbChannel(int n);
};

#endif

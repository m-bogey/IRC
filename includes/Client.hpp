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
		bool				_isOperator;
		bool				_isPass;
		bool				_isNick;
		bool				_registered;
		int					_nbChannels;

	public :
		Client();
		Client(int fdClient);
		~Client();
		Client(const Client &other);
		Client&	operator=(const Client &other);

		int				getFdClient();
		std::string&	getUsername();
		std::string&	getNickname();
		void			setNickname(const std::string &nick);
		void			nickisValid();
		bool			isNickValid();
		bool			getPass();
		void			setPass();
		bool			getIsOperator();
		void			validRegistration();
		bool			isRegistered();
		void			printInfoClient();
		int				getNbChannel();
		void			setNbChannel(int n);

};
//Client createNewClient(int socketClient);

#endif

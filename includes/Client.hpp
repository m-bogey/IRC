#ifndef	CLIENT_HPP
# define CLIENT_HPP

class	Client
{
	private :
		struct sockaddr_in	_addrClient;
		int					_fdClient;
		std::string			_username;
		std::string			_nickname;
		bool				_isOperator;
	
	public :
		Client();
		Client(const std::string &username, )
		~Client();
		Client(const Client &other);
		Client	operator=(const Client &other);
};

#endif

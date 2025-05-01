#include "Client.hpp"

Client::Client() {}

Client::Client(int fdClient, std::string ip) : _fdClient(fdClient), _ipAddress(ip)
{
	_nbChannels = 0;
	_isPass = false;
	_isNick = false;
	_isUser = false;z
}

Client::~Client() {}

Client::Client(const Client &other)
{
    *this = other;
}

Client& Client::operator=(const Client &other)
{
	if (this != &other)
	{
		_nbChannels = other._nbChannels;
		_fdClient = other._fdClient;
		_username = other._username;
		_nickname = other._nickname;
		_isPass = other._isPass;
		_isNick = other._isNick;
		_isNick = other._isUser;
		_buffer = other._buffer;
		_ipAddress = other._ipAddress;
	}
	return *this;
}

int Client::getFdClient()
{
    return (_fdClient);
}

std::string&	Client::getUsername()
{
    return (_username);
}

std::string&	Client::getNickname()
{
    return (_nickname);
}

std::string		Client::getIp()
{
	return (_ipAddress);
}

std::string&	Client::getBuffer()
{
    return (_buffer);
}

bool Client::getPass()
{
    return (_isPass);
}

void Client::setPass()
{
	_isPass = true;
}

void	Client::setNickname(const std::string &nick)
{
	_nickname = nick;
}

void	Client::setUsername(const std::string &user)
{
	_username = user;
}

void	Client::nickIsValid()
{
	_isNick = true;
}

bool	Client::isNickValid()
{
	return (_isNick);
}

bool	Client::isUserValid()
{
	return (_isUser);
}

void	Client::userIsValid()
{
	_isUser = true;
}

bool	Client::isRegistered()
{
	if (_isNick == true && _isUser == true)
		return (true);
	return (false);
}

void Client::printInfoClient() // ENLEVERRRR
{
    std::cout << "fd client = [" << getFdClient()
    << "] username = [" << getUsername()
    << "] nickname = [" << getNickname()
    << "]" << std::endl;
}

int		Client::getNbChannel()
{
    return (_nbChannels);
}

void    Client::setNbChannel(int n)
{
    this->_nbChannels = n;
}

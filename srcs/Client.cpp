#include "Client.hpp"

Client::Client() {}

Client::Client(int fdClient, std::string ip) : _fdClient(fdClient), _ipAddress(ip)
{
	_nbChannels = 0;
	_isPass = false;
	_isNick = false;
	_isUser = false;
	_isRegistered = false;
}

Client::~Client() {}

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
	std::cout << "Username validated" << std::endl;
	_isUser = true;
}

bool	Client::isRegistered()
{
	return (_isRegistered == true);
}

bool	Client::getRegistration()
{
	return (_isRegistered);
}

void	Client::setRegistration()
{
	_isRegistered = true;
}

int		Client::getNbChannel()
{
    return (_nbChannels);
}

void    Client::setNbChannel(int n)
{
    this->_nbChannels = n;
}

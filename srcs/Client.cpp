#include "Client.hpp"

Client::Client() {}

Client::Client(int fdClient) : _fdClient(fdClient), _username ("") , _nickname("")
{
	_isPass = false;
	_isNick = false;
	_registered = false;
}

Client::~Client() {}

Client::Client(const Client &other)
{
    *this = other;
}

Client &Client::operator=(const Client &other) // a revoir
{
    if (this != &other) {
        //this->_addrClient = other._addrClient;
        this->_fdClient = other._fdClient;
        this->_username = other._username;
        this->_nickname = other._nickname;
        this->_isOperator = other._isOperator;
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
bool	Client::getIsOperator()
{
    return (_isOperator);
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

void	Client::nickisValid()
{
	_isNick = true;
}

bool	Client::isNickValid()
{
	return (_isNick);
}

void	Client::validRegistration()
{
	_registered = true;
}

bool	Client::isRegistered()
{
	return (_registered);
}

void Client::printInfoClient()
{
    std::cout << "fd client = [" << getFdClient()
    << "] username = [" << getUsername()
    << "] nickname = [" << getNickname()
    << "] operator ? = [" << getIsOperator()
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
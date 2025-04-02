#include "Client.hpp"

Client::Client() {}

Client::Client(int fdClient) : _fdClient(fdClient) {}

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
void    Client::printInfoClient()
{
    std::cout << "fd client = [" << getFdClient()
    << "] username = [" << getUsername()
    << "] nickname = [" << getNickname()
    << "] operator ? = [" << getIsOperator()
    << "]" << std::endl;
}
int&    Client::getNbChannel()
{
     return (_nbChannel);
}

void    Client::setNbChannel(int nb)
{
    _nbChannel = nb;
}
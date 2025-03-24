#include "Client.hpp"

Client::Client() {}

Client::Client(int fdClient, std::string nickname, std::string username)
{
    //this->_addrClient = addrClient;
    this->_fdClient = fdClient;
    this->_nickname = nickname;
    this->_username = username;
    this->_isOperator = false;
}

Client::~Client() {}

Client::Client(const Client &other)
{
    *this = other;
}

Client &Client::operator=(const Client &other)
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

int& Client::getFdClient()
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
bool&	Client::getIsOperator()
{
    return (_isOperator);
}
void Client::printInfoClient()
{
    std::cout << "fd client = [" << getFdClient()
    << "] username = [" << getUsername()
    << "] nickname = [" << getNickname()
    << "] operator ? = [" << getIsOperator()
    << "]" << std::endl;
}

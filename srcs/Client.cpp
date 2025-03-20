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

Client createNewClient(int socketClient) //plus besoin, client deja creer 
{
    //----------------------- Nickname -------------------------------
    const char *askNickname = "Nickname : ";
    if (send(socketClient, askNickname, strlen(askNickname), 0) == -1)
	{
		std::cerr << "Impossible d'envoyer la demande nickname" << std::endl;
        //TODO: gestion derreur
    }

    char bufferNickname[256] = {0}; // stock reponse
	int bytesReceived = recv(socketClient, bufferNickname, sizeof(bufferNickname) - 1, 0);
	if (bytesReceived <= 0)
	{
        std::cerr << "Erreur lors de la réception du nickname" << std::endl;
        //TODO: gestion derreur
    }
    bufferNickname[bytesReceived - 1] = '\0';
    std::cout << "Le nickname du socketClient " << socketClient << " est " << bufferNickname << std::endl;
    //-------------------- Fin Nickname -------------------------------
    
    //----------------------- Username -------------------------------
    const char *askUsername = "Username : ";
    if (send(socketClient, askUsername, strlen(askUsername), 0) == -1)
	{
		std::cerr << "Impossible d'envoyer la demande username" << std::endl;
        //TODO: gestion derreur
    }

    char bufferUsername[256] = {0}; // stock reponse
	int bytesReceived2 = recv(socketClient, bufferUsername, sizeof(bufferUsername) - 1, 0);
	if (bytesReceived2 <= 0)
	{
        std::cerr << "Erreur lors de la réception du username" << std::endl;
        //TODO: gestion derreur
    }
    bufferUsername[bytesReceived2 - 1] = '\0';
    std::cout << "Le username du socketClient " << socketClient << " est " << bufferUsername << std::endl;
    //-------------------- Fin Username -------------------------------

    
    return (Client(socketClient, bufferNickname, bufferUsername));
}

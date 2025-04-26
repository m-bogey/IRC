#include "Server.hpp"

std::vector<std::string> splitCommandIfNecessary(std::string clientInput);

//ENLEVER
void	printStr(std::string str);

int	Server::handlingMultipleConnections()
{
	std::string			input;
	//std::vector<pollfd>	_fds;
	size_t				i;

	//Ajouter entree standard pour EXIT
	pollfd stdinPoll;
	stdinPoll.fd = STDIN_FILENO;
	stdinPoll.events = POLLIN;
	stdinPoll.revents = 0;
	_fds.push_back(stdinPoll);

	// Ajouter le socket serveur pour les connexions clients
	pollfd serverPoll;
	serverPoll.fd = _fdServer;
	serverPoll.events = POLLIN;
	serverPoll.revents = 0;
	_fds.push_back(serverPoll);

	char	ip[20] = "hello";
	Client newClient(4, ip);
	newClient.setNickname("bot");
	newClient.validRegistration();
	_vecClient.push_back(newClient);

	i = 0;
	while (true)
	{
		if (i >= _fds.size())
			i = 0;
		poll(_fds.data(), _fds.size(), -1); // a protéger ?
		if (_fds[0].revents & POLLIN) 
		{
			std::getline(std::cin, input);
			if (input == "EXIT") //a enlever ?
				break;
		}
		if (_fds[1].revents & POLLIN) //socket serveur
		{
			if (this->addNewClient() == -1)
				return (-1);
		}
		if (i >= 2)
		{
			if (_fds[i].revents & POLLIN) //sockets client
			{
				if (this->getDataFromClient(_fds[i].fd, i) == -1) // catch l'erreur ? -1 ?
					return (-1);
			}
		}
		++i;
	}
	return (0);
}

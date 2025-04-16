#include "Server.hpp"

std::vector<std::string> splitCommandIfNecessary(std::string clientInput);

//ENLEVER
void	printStr(std::string str);

int	handlingMultipleConnections(Server &server)
{
	std::string			input;
	std::vector<pollfd>	fds;
//	sdt::string			clientBuffers[fds.size - 2];
	size_t				i;

	//Ajouter entree standard pour EXIT
	pollfd stdinPoll;
	stdinPoll.fd = STDIN_FILENO;
	stdinPoll.events = POLLIN;
	stdinPoll.revents = 0;
	fds.push_back(stdinPoll);

	// Ajouter le socket serveur pour les connexions clients
	pollfd serverPoll;
	serverPoll.fd = server.getFdServer();
	serverPoll.events = POLLIN;
	serverPoll.revents = 0;
	fds.push_back(serverPoll);

	i = 0;
	while (true)
	{
		if (i >= fds.size())
			i = 0;
		poll(fds.data(), fds.size(), -1); // a protéger ?
		if (fds[0].revents & POLLIN) 
		{
			std::getline(std::cin, input);
			if (input == "EXIT") //a enlever ?
				break;
		}
		if (fds[1].revents & POLLIN) //socket serveur
		{
			if (server.addNewClient(fds) == -1)
				return (-1);
		}
		if (i >= 2)
		{
			if (fds[i].revents & POLLIN) //sockets client
			{
				if (server.getDataFromClient(fds[i].fd, fds, i) == -1) // catch l'erreur ? -1 ?
					return (-1);
			}
		}
		++i;
	}
	return (0);
}

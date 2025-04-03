#include "Server.hpp"

int	connectClientToServer(Server &server);
int	getUsersInput(Server &server, std::vector<pollfd> &fds);

int	handlingMultipleConnections(Server &server)
{
	std::string	input;
	std::vector<pollfd>	fds;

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

	while (true)
	{
		poll(fds.data(), fds.size(), -1); // a protéger ?

		if (fds[0].revents & POLLIN) 
		{
			std::getline(std::cin, input);
			if (input == "EXIT")
				break;
			else
			{
				for (size_t i = 2; i < fds.size(); ++i)
				{
					send(fds[i].fd, input.c_str(), input.length(), 0);
				}
			}	
		}
		if (fds[1].revents & POLLIN)
		{
			int fdNewClient = connectClientToServer(server);
			if (fdNewClient == -1)
				return (-1);

			pollfd clientPoll;
			clientPoll.fd = fdNewClient;
			clientPoll.events = POLLIN;
			clientPoll.revents = 0;
			fds.push_back(clientPoll); //ajout du fd client a poll
			std::cout << "New client connected" << std::endl;
		}
		if (getUsersInput(server, fds) == -1)
			return (-1);
	}
	return (0);
}

int	connectClientToServer(Server &server)
{
	struct sockaddr_in	addrClient; // va permettre d'avoir l'adresse ip pas besoin de stocker a long terme
	Client				*client;

	client = server.createClientServer((struct sockaddr*)&addrClient);
	if (client == NULL)
	{
		std::cerr << "Error : Client socket cant be created" << std::endl;
		return (-1);
		//creer client et ajouter au serveur
	}
	//creer client et ajouter au container du serveur
	server.addClient(*client);
//	server.printVecClient(); // cree des conditional jump
	return (client->getFdClient());
}

int	getUsersInput(Server &server, std::vector<pollfd> &fds)
{
	int		bytesRead;
	char	clientInput[1024];

	for (size_t i = 2; i < fds.size(); ++i)
	{
		if (fds[i].revents & POLLIN)
		{
			memset(clientInput, 0, sizeof(clientInput));
			bytesRead = recv(fds[i].fd, clientInput, sizeof(clientInput), 0);
			if (bytesRead == -1)
			{
				std::cerr << "Error : recv" << std::endl;
				return (-1);
			}
			if (bytesRead == 0)
			{
				std::cout << "Client disconnected" << std::endl;
				close(fds[i].fd); //--> A rajouter dans delete client
				fds.erase(fds.begin() + i);
				server.deleteClient(fds[i].fd);
//				server.printVecClient();
				//supprimer le client dans le serveur;
				--i; //ajuster l'index apres suppression, pourquoi ? A REVOIR
			}
			//	if (bytesRead > 0) //PROBLEME ICI
			std::cout << "fdclient = " << fds[i].fd << " said : " << clientInput << std::endl;
			std::string input(clientInput);
			if (read_client(server, input, fds[i].fd) == -1)
				return (-1);
		}
	}
	return (0);
}

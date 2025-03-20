#include "Server.hpp"

int	connectClientToServer(Server &server);

int	handlingMultipleConnections(Server &server)
{
	std::string	input;
	struct pollfd	fds[2];

	fds[0].fd = STDIN_FILENO;
	fds[0].events = POLLIN;
	fds[0].revents = 0;

	fds[1].fd = server.getFdServer();
	fds[1].events = POLLIN;
	fds[1].revents = 0;

	while (true)
	{
		poll(fds, 2, -1); // a protéger ?

		if (fds[0].revents & POLLIN) 
		{
			std::string input;
			std::getline(std::cin, input);
			if (input == "EXIT")
				break;
		}
		if (fds[1].revents & POLLIN)
		{
			if (connectClientToServer(server) == -1)
				return (-1);
		}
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
	std::cout << "PAR LA " << std::endl;
	//creer client et ajouter au container
	server.addClient(*client);
	server.printVecClient();

//	close(fdClient); //pas close dans irc, stocker
	return (0);
}

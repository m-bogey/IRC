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
			if (input == "PRVMSG")
			{
				send(4, "hello", 5, 0);
			}
			std::cout << "ca marche " << std::endl;
		}
		if (fds[1].revents & POLLIN)
		{
			if (connectClientToServer(server) == -1)
				return (-1);
		}
		
		// std::getline(std::cin, input);
		// 	if (input == "EXIT")
		// 		break;
		char buffer[1024];
		int bytesRead = recv(4, buffer, sizeof(buffer) - 1, 0);
		buffer[bytesRead] = '\0';
		std::cout << "message: " << buffer << std::endl;
	}
	return (0);
}

int	connectClientToServer(Server &server)
{
	struct sockaddr_in	addrClient; // va permettre d'avoir l'adresse ip pas besoin de stocker a long terme
	int					fdClient;

	fdClient = server.createSocketClientServer((struct sockaddr*)&addrClient);
	if (fdClient == -1)
	{
		std::cerr << "Error : Client socket cant be created" << std::endl;
		//return (-1);
		//creer client et ajouter au serveur
	}
	else
		server.addClient(fdClient);     //add une autentification
	//creer client et ajouter au container
	server.printVecClient();

	//close(fdClient); //pas close dans irc, stocker
	return (0);
}
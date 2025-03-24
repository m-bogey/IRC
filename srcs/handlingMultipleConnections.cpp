#include "Server.hpp"

int connectClientToServer(Server &server);

int handlingMultipleConnections(Server &server)
{
	std::string input;
	std::vector<pollfd> fds;

	// Ajouter stdin (entrée utilisateur)
	pollfd stdinPoll;
	stdinPoll.fd = STDIN_FILENO;
	stdinPoll.events = POLLIN;
	fds.push_back(stdinPoll);

	// Ajouter le socket serveur
	pollfd serverPoll;
	serverPoll.fd = server.getFdServer();
	serverPoll.events = POLLIN;
	fds.push_back(serverPoll);

	while (true)
	{
		poll(fds.data(), fds.size(), -1);

		if (fds[0].revents & POLLIN)
		{
			std::getline(std::cin, input);
			if (input == "EXIT")
				break;
			if (input == "JOIN")
			{
				channel newchannel;

				newchannel.name = "1";
				newchannel.listUser.insert("bernard");
				server._vecChannel.push_back(newchannel);

				std::string nickname = "User123"; // Remplace par le bon pseudo
				std::string msg = ":" + nickname + " JOIN #nouveauChannel\r\n";

				for (size_t i = 2; i < fds.size(); i++) // Envoyer à tous les clients connectés
				{
					send(fds[i].fd, msg.c_str(), msg.length(), 0);
				}

			}
			else
			{
				std::string salut = "salut";
				input = ": JOIN #" + input + "\r\n";
				for (size_t i = 2; i < fds.size(); i++) // Envoi aux clients
				{
					send(fds[i].fd, input.c_str(), input.length(), 0);
				}
			}
		}
		if (fds[1].revents & POLLIN)
		{
			// if (connectClientToServer(server) == -1)
			// 	return (-1);

			int newClient = accept(server.getFdServer(), 0, 0);
			if (newClient < 0)
			{
				perror("accept");
				continue;
			}

			std::cout << "Nouveau client connecté: " << newClient << std::endl;

			pollfd clientPoll;
			clientPoll.fd = newClient;
			clientPoll.events = POLLIN;
			fds.push_back(clientPoll);
		}
		// Vérifier les clients connectés
		for (size_t i = 2; i < fds.size(); i++)
		{
			if (fds[i].revents & POLLIN)
			{
				char buffer[1024];
				int bytesRead = recv(fds[i].fd, buffer, sizeof(buffer) - 1, 0);

				if (bytesRead > 0)
				{
					buffer[bytesRead] = '\0';
					std::cout << "Client " << fds[i].fd << " dit: " << buffer << std::endl;
				}
				else
				{
					std::cout << "Client " << fds[i].fd << " déconnecté." << std::endl;
					close(fds[i].fd);
					fds.erase(fds.begin() + i);
					i--; // Ajuster l’index après suppression
				}
			}
		}
	}
	return (0);
}

int connectClientToServer(Server &server)
{
	struct sockaddr_in addrClient; // va permettre d'avoir l'adresse ip pas besoin de stocker a long terme
	Client *client;

	client = server.createClientServer((struct sockaddr *)&addrClient);
	if (client == NULL)
	{
		std::cerr << "Error : Client socket cant be created" << std::endl;
		return (-1);
		// creer client et ajouter au serveur
	}
	std::cout << "PAR LA " << std::endl;
	// creer client et ajouter au container
	server.addClient(*client);
	server.printVecClient();

	//	close(fdClient); //pas close dans irc, stocker
	return (0);
}

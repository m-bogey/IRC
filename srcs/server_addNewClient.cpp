 #include "Server.hpp"

int Server::addNewClient()
{
	int		fdClient;
	pollfd	clientPoll;
	struct sockaddr_in	addrClient; // va permettre d'avoir l'adresse ip pas besoin de stocker a long terme

	fdClient = this->connectClientToServer(addrClient);
	if (fdClient == -1)
		return (-1);
	if (fdClient == -2)
		return (0);
	clientPoll.fd = fdClient;
	clientPoll.events = POLLIN;
	clientPoll.revents = 0;
	_fds.push_back(clientPoll); //ajout du fd client a poll
	std::cout << "New client connected" << std::endl; // a enlever 
	return (0);
}

int	Server::connectClientToServer(struct sockaddr_in client)
{
	int					fdClient;
	char				ip[INET_ADDRSTRLEN];

	socklen_t client_len = sizeof(client);
	fdClient = accept(_fdServer, (struct sockaddr*)&client, &client_len);
	if (fdClient == -1)
	{
		if (errno == EMFILE || errno == ENFILE || errno == ENOMEM)
		{
			perror("Error");
			return (-1);
		}
		else
			return (-2);
    } 
	inet_ntop(AF_INET, &(client.sin_addr), ip, sizeof(ip)); //pas besoin de proteger erreur humaine
	Client newClient(fdClient, ip);
	_vecClient.push_back(newClient);
	return (fdClient);
}

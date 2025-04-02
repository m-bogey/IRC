#include "commande.hpp"

Client* getClientByFd(Server &server, int fd) {
    std::vector<Client>& clients = server.getVecClient();

    for (size_t i = 0; i < clients.size(); i++)
	{
        if (clients[i].getFdClient() == fd) 
            return &clients[i];
    }
    return NULL;
}

int	parsing_join(std::vector<std::string>& cmd)
{
	if (cmd[1].size() <= 1)
	{
		std::cout << "doit contenir au moins un caractere hors #" << std::endl;
		return (1);
	}
	if (cmd[1][0] != '#' && cmd[1][0] != '&')
	{
		std::cout << "doit commencer par # ou & pour le channel" << std::endl;
		return (1);
	}
	for (size_t i = 0; i < cmd[1].size(); i++)
	{
		if (cmd[1][i] == ' ' || cmd[1][i] == ':' || cmd[1][i] == ',' || cmd[1][i] == 7)
		{
			std::cout << "pas de ' ' ou : ou de , pour le channel" << std::endl;
            return (1);
		}
	}
	return (0);
}

void ft_join(Server &server, std::vector<std::string>& cmd, int clientSpeak)
{
	std::string	password;

	if (cmd.size() < 2)
	{
		std::cout << "need more arg" << std::endl;
		return ;
	}
	if (parsing_join(cmd) == 1)
		return ;


	std::string channelName = cmd[1];
	Client* client = getClientByFd(server, clientSpeak);

	if (client == NULL)
	{
		std::cout << "le client nas pas ete trouver" << std::endl;
		return ;
	}
	if (client->getNbChannel() >= 10)
	{
		std::cout << "Le client est deja dans 10 channels" << std::endl;
		return;
	}

	if (cmd.size() >= 3)
		password = cmd[2];
	else
		password = "";

	std::string mdpDuChannel;
	std::map<std::string, channel>::iterator it = server.getMapChannel().find(channelName);

	if (it != server.getMapChannel().end())
    	mdpDuChannel = it->second.password;

	if (mdpDuChannel != password && !password.empty())
	{
		std::cout << "Wrong password for this channel" << std::endl;
		return ;
	}
	// gerer mdp ?
	channel	newChannel;
	//si existe rejoindre channel
	if (server.getMapChannel().find(channelName) != server.getMapChannel().end())
	{
		server.getMapChannel().find(channelName)->second.listClient.insert(clientSpeak);
		client->setNbChannel(client->getNbChannel() + 1);
	}
	//sinon creer channel
	else
	{
		server.getMapChannel()[channelName] = newChannel;
		server.getMapChannel().find(channelName)->second.listClient.insert(clientSpeak);
		server.getMapChannel().find(channelName)->second.listAdmin.insert(clientSpeak);
		server.getMapChannel().find(channelName)->second.creator = clientSpeak;
		server.getMapChannel().find(channelName)->second.password = password;
		client->setNbChannel(client->getNbChannel() + 1);
	}
	printChannels(server);
}

#include "commande.hpp"

void ft_join(Server &server, std::string channelName, int clientSpeak)
{
	// gerer mdp ?
	channel	newChannel;
	//si existe rejoindre channel
	if (server.getMapChannel().find(channelName) != server.getMapChannel().end())
	{
		server.getMapChannel().find(channelName)->second.listClient.insert(clientSpeak);
	}
	//sinon creer channel
	else
	{
		server.getMapChannel()[channelName] = newChannel;
		server.getMapChannel().find(channelName)->second.listClient.insert(clientSpeak);
		server.getMapChannel().find(channelName)->second.listAdmin.insert(clientSpeak);
		server.getMapChannel().find(channelName)->second.creator = clientSpeak;
	}
	printChannels(server);
}

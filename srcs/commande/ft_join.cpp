#include "commande.hpp"

void ft_join(Server &server, std::string channelName, int clientSpeak)
{
	// gerer mdp ?
	channel	newChannel;
	//si existe rejoindre channel
	if (server._mapChannel.find(channelName) != server._mapChannel.end())
	{
		server._mapChannel.find(channelName)->second.listClient.insert(clientSpeak);
	}
	//sinon creer channel
	else
	{
		server._mapChannel[channelName] = newChannel;
		server._mapChannel.find(channelName)->second.listClient.insert(clientSpeak);
		server._mapChannel.find(channelName)->second.listAdmin.insert(clientSpeak);
		server._mapChannel.find(channelName)->second.creator = clientSpeak;
	}
	printChannels(server);
}
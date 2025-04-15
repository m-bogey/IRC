#include "commande.hpp"

void Server::joinChannel(std::string channelName, int clientSpeak)
{
	// gerer mdp ?
	channel	newChannel;
	//si existe rejoindre channel
	if (this->getMapChannel().find(channelName) != this->getMapChannel().end()) // getter a enlever
	{
		this->getMapChannel().find(channelName)->second.listClient.insert(clientSpeak);
	}
	//sinon creer channel
	else
	{
		this->getMapChannel()[channelName] = newChannel;
		this->getMapChannel().find(channelName)->second.listClient.insert(clientSpeak);
		this->getMapChannel().find(channelName)->second.listAdmin.insert(clientSpeak);
		this->getMapChannel().find(channelName)->second.creator = clientSpeak;
		this->getClient(clientSpeak).getIsOperator() = true;
	}
//	sendClientMessage(this->getClient(clientSpeak), "333", " :Not enough parameters", channelName);
	printChannels(*this);
}

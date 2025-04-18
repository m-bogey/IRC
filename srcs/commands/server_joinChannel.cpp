#include "commande.hpp"

int Server::joinChannel(std::vector<std::string> &cmd, int clientSpeak)
{
	Client &client = this->getClient(clientSpeak);

	channel	newChannel;


	//ERR_NEEDMOREPARAMS
	if (cmd.size() < 2)
	{
		sendClientError(client, "461", " :Not enough parameters", "JOIN");
		return (-1);
	}
	if (cmd[1][0] != '#')
	{
		sendClientError(client, "", " :No #", "");
		return (-1);
	}
	//ERR_INVITEONLYCHAN
	if (this->getMapChannel().find(cmd[1]) != this->getMapChannel().end()
			&& this->getMapChannel().find(cmd[1])->second.inviteOnly == true)
	{
		sendClientError(client, "473", " :Cannot join channel ", cmd[1]);
		return (-1);
	}
	// ERR_CHANNELISFULL 
	if (this->getMapChannel().find(cmd[1]) != this->getMapChannel().end()
			&& (this->getMapChannel().find(cmd[1])->second.limitNbClients != -1
			&& this->getMapChannel().find(cmd[1])->second.limitNbClients >= static_cast<int>(this->getMapChannel().find(cmd[1])->second.listClient.size())))
	{
		sendClientError(client, "471", " :Cannot join channel ", cmd[1]);
		return (-1);
	}
	//ERR_BADCHANNELKEY
	if (this->getMapChannel().find(cmd[1]) != this->getMapChannel().end()
		&& (this->getMapChannel().find(cmd[1])->second.password != ""
		&& this->getMapChannel().find(cmd[1])->second.password != cmd[2]))
	{
		sendClientError(client, "475", " :Channel list is full ", cmd[1]);
		return (-1);
	}
	//ERR_TOOMANYCHANNELS
	if (client.getNbChannel() >= NBCHANNELMAX)
	{
		sendClientError(client, "405", " :You have joined too many channels ", cmd[1]);
		return (-1);
	}
	

	//no such channel ?
	//toomanytargets ?
	//bad channel key == cmd[2]
	// ERR_TOOMANYCHANNELS


	

	
	
	
	// gerer mdp ?
	//si existe rejoindre channel
	if (this->getMapChannel().find(cmd[1]) != this->getMapChannel().end()) // getter a enlever
	{
		this->getMapChannel().find(cmd[1])->second.listClient.insert(clientSpeak);
		client.setNbChannel(client.getNbChannel() + 1);
	}
	//sinon creer channel
	else
	{
		this->getMapChannel()[cmd[1]] = newChannel;
		this->getMapChannel().find(cmd[1])->second.listClient.insert(clientSpeak);
		this->getMapChannel().find(cmd[1])->second.listAdmin.insert(clientSpeak);
		this->getMapChannel().find(cmd[1])->second.creator = clientSpeak;
		this->getMapChannel().find(cmd[1])->second.inviteOnly = false;
		this->getMapChannel().find(cmd[1])->second.limitNbClients = -1;
		if (cmd.size() > 2)
			this->getMapChannel().find(cmd[1])->second.password = cmd[2];
		client.setNbChannel(client.getNbChannel() + 1);
	}
std::cout << " clt " << clientSpeak << std::endl;
	std::string response = ":mbogey!mbogey@localhost JOIN " + cmd[1] + "\n\r";
	if (send(clientSpeak, response.c_str(), response.size(), 0) == -1)
		std::cout << "11111111111111111111111111111" << std::endl;
//	sendClientMessage(this->getClient(clientSpeak), "333", " :Not enough parameters", "#hello");
	printChannels(*this);
	return (0);
}

// quand qq1 connect 001 002



// 2type de confirmation

// envoyer a toute les personne dans le channel
// NICKNAME!USRNAME@host JOIN #channel





// :nickname!username@host 



// pour celui qui vient de rejoindre 

// envoyer rpl topic 332 ou  no topic 331

// :nomdusrveur 331 lapersonnequademander #channel :No topic is set

// :nomserveur 332 "la personne qui vient de rejoindre ou topic" #channel :TOPIC


// 353
// :nomserveur 353 nicknam = #channel : @sarah @morgan
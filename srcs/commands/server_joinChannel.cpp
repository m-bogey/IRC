#include "commande.hpp"


//TODO: gerer si ban ? ERR_BANNEDFROMCHAN (474)

int Server::joinChannel(std::vector<std::string> &cmd, int fdClient)
{
	Client &client = this->getClient(fdClient);

	channel	newChannel;


	//ERR_NEEDMOREPARAMS (461)
	if (cmd.size() < 2)
	{
		sendToClient(fdClient, "461", " :Not enough parameters", "JOIN");
		return (-1);
	}
	// ERR_BADCHANMASK (476)
	if (cmd[1][0] != '#')
	{
		sendToClient(fdClient, "476", " :Bad Channel Mask", cmd[1]);
		return (-1);
	}
	//ERR_INVITEONLYCHAN (473)
	if (this->getMapChannel().find(cmd[1]) != this->getMapChannel().end()
			&& this->getMapChannel().find(cmd[1])->second.inviteOnly == true)
	{
		if (this->getMapChannel().find(cmd[1])->second.listInvite.find(fdClient) != this->getMapChannel().find(cmd[1])->second.listInvite.end())
			;
		else
		{
			sendToClient(fdClient, "473", " :Cannot join channel (+i)", cmd[1]);
			return (-1);
		}
	}
	// ERR_CHANNELISFULL (471)
	if (this->getMapChannel().find(cmd[1]) != this->getMapChannel().end()
			&& (this->getMapChannel().find(cmd[1])->second.limitNbClients != -1
			&& this->getMapChannel().find(cmd[1])->second.limitNbClients >= static_cast<int>(this->getMapChannel().find(cmd[1])->second.listClient.size())))
	{
		sendToClient(fdClient, "471", " :Cannot join channel (+l)", cmd[1]);
		return (-1);
	}
	//ERR_BADCHANNELKEY (475)
	if (this->getMapChannel().find(cmd[1]) != this->getMapChannel().end()
		&& (this->getMapChannel().find(cmd[1])->second.password != ""
		&& this->getMapChannel().find(cmd[1])->second.password != cmd[2]))
	{
		sendToClient(fdClient, "475", " :Channel list is full ", cmd[1]);
		return (-1);
	}
	//ERR_TOOMANYCHANNELS (405)
	if (client.getNbChannel() >= NBCHANNELMAX)
	{
		sendToClient(fdClient, "405", " :You have joined too many channels ", cmd[1]);
		return (-1);
	}
	
//gerer si client deja present ????????
	//no such channel ?
	//toomanytargets ?
	//bad channel key == cmd[2]
	// ERR_TOOMANYCHANNELS

	
	// gerer mdp ?
	//si existe rejoindre channel
	if (this->getMapChannel().find(cmd[1]) != this->getMapChannel().end()) // getter a enlever
	{
		this->getMapChannel().find(cmd[1])->second.listClient.insert(fdClient);
		client.setNbChannel(client.getNbChannel() + 1);
		channelSend(this->getMapChannel().find(cmd[1])->second, fdClient, "JOIN", this->getMapChannel().find(cmd[1])->first, "");
		if (this->getMapChannel().find(cmd[1])->second.listInvite.find(fdClient) != this->getMapChannel().find(cmd[1])->second.listInvite.end())
			this->getMapChannel().find(cmd[1])->second.listClient.erase(fdClient);
		// TODO: ve ligne du dessus
	}
	//sinon creer channel
	else
	{
		this->getMapChannel()[cmd[1]] = newChannel;
		this->getMapChannel().find(cmd[1])->second.listClient.insert(fdClient);
		this->getMapChannel().find(cmd[1])->second.listAdmin.insert(fdClient);
		this->getMapChannel().find(cmd[1])->second.creator = fdClient;
		this->getMapChannel().find(cmd[1])->second.inviteOnly = false;
		this->getMapChannel().find(cmd[1])->second.limitNbClients = -1;
		this->getMapChannel().find(cmd[1])->second.restrict_topic = true;
		if (cmd.size() > 2)
			this->getMapChannel().find(cmd[1])->second.password = cmd[2];
		client.setNbChannel(client.getNbChannel() + 1);
		this->relayClientMessage(fdClient, fdClient, cmd[0], cmd[1]);
	}
	if (newChannel.topic.empty() == false)
	{
		sendToClient(fdClient, "332", " :" + newChannel.topic, cmd[1]);
	}
	else
	{
		sendToClient(fdClient, "331", " :No topic is set", cmd[1]);
	}
	//std::string response = ":mbogey!mbogey@localhost JOIN " + cmd[1] + "\n\r";
//	if (send(fdClient, response.c_str(), response.size(), 0) == -1)
//		std::cout << "11111111111111111111111111111" << std::endl;

	printChannels(*this);

	// RPL_NAMREPLY (353) + RPL_ENDOFNAMES (366)
	channel &chan = this->getMapChannel().find(cmd[1])->second;

	std::string nickList = "";
	for (std::set<int>::iterator it = chan.listClient.begin(); it != chan.listClient.end(); ++it)
	{
		Client &c = this->getClient(*it);
		// Si le mec est op dans le chan, on met @
		if (chan.listAdmin.find(*it) != chan.listAdmin.end())
			nickList += "@" + c.getNickname() + " ";
		else
			nickList += c.getNickname() + " ";
	}
	if (!nickList.empty() && nickList[nickList.size() - 1] == ' ')
		nickList.erase(nickList.size() - 1);

	// Type de chan : = public (par défaut ici)
	std::string prefix = "=";
	std::string channelName = cmd[1];
	std::string rplNamReply = " :" + prefix + " " + channelName + " :" + nickList;

//TODO:
	//sendToClient(fdClient, "353", rplNamReply, this->getClient(fdClient).getNickname());
	//sendToClient(fdClient, "366", " " + channelName + " :End of /NAMES list", this->getClient(fdClient).getNickname());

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

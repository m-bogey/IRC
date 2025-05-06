#include "commande.hpp"

int Server::joinChannel(std::vector<std::string> &cmd, int fdClient)
{
	Client &client = this->getClient(fdClient);
	channel	newChannel;
	std::map<std::string, channel>::iterator it;


	//ERR_NEEDMOREPARAMS (461)
	if (cmd.size() < 2)
	{
		sendToClient(fdClient, "461", " :Not enough parameters", "JOIN");
		return (-1);
	}
	it = this->getMapChannel().find(cmd[1]);
	// ERR_BADCHANMASK (476)
	if (cmd[1][0] != '#')
	{
		sendToClient(fdClient, "476", " :Bad Channel Mask", cmd[1]);
		return (-1);
	}
	//ERR_INVITEONLYCHAN (473)
	if (it != this->getMapChannel().end()
			&& it->second.inviteOnly == true)
	{
		if (it->second.listInvite.find(fdClient) != it->second.listInvite.end())
			;
		else
		{
			sendToClient(fdClient, "473", " :Cannot join channel (+i)", cmd[1]);
			return (-1);
		}
	}
	// ERR_CHANNELISFULL (471)
	if (it != this->getMapChannel().end()
			&& (it->second.limitNbClients != -1
				&& it->second.limitNbClients <= static_cast<int>(it->second.listClient.size())))
	{
		sendToClient(fdClient, "471", " :Cannot join channel (+l)", cmd[1]);
		return (-1);
	}
	//ERR_BADCHANNELKEY (475)
	if (it != this->getMapChannel().end()
			&& (it->second.password != ""
				&& it->second.password != cmd[2]))
	{
		sendToClient(fdClient, "475", " :Cannot join channel (+k) ", cmd[1]);
		return (-1);
	}
	//ERR_TOOMANYCHANNELS (405)
	if (client.getNbChannel() >= NBCHANNELMAX)
	{
		sendToClient(fdClient, "405", " :You have joined too many channels ", cmd[1]);
		return (-1);
	}
	//si existe rejoindre channel
	if (it != this->getMapChannel().end()) // getter a enlever
	{
		for (std::set<int>::iterator itClient = it->second.listClient.begin(); 
    	itClient != it->second.listClient.end(); ++itClient)
		{
    		std::cout << "nick = " << *itClient << " name chan = " << it->first << std::endl;
		}

		it->second.listClient.insert(fdClient);
		client.setNbChannel(client.getNbChannel() + 1);
		channelSend(it->second, fdClient, "JOIN", it->first, "");
		if (it->second.listInvite.find(fdClient) != it->second.listInvite.end())
			it->second.listInvite.erase(fdClient);
		// TODO: ve ligne du dessus
		if (it->second.topic.empty() == false)
		{
			sendToClient2(fdClient, "332", " :" + it->second.topic, cmd[1]);
		}
		else
		{
			sendToClient2(fdClient, "331", " :No topic is set", cmd[1]);
		}
		std::string param = getParam(this->getMapChannel().find(cmd[1])->second);
			std::string projetdemerde = getClient(fdClient).getNickname()
			+ " " + this->getMapChannel().find(cmd[1])->first + " " + param;
			sendToClient(fdClient, "324", projetdemerde, "");
	}
	//sinon creer channel
	else
	{
		this->getMapChannel()[cmd[1]] = newChannel;
		this->getMapChannel().find(cmd[1])->second.listClient.insert(fdClient);
		this->getMapChannel().find(cmd[1])->second.listAdmin.insert(fdClient);
		this->getMapChannel().find(cmd[1])->second.creator = fdClient;
		this->getMapChannel().find(cmd[1])->second.inviteOnly = false;
		this->getMapChannel().find(cmd[1])->second.limitNbClients = 10;
		this->getMapChannel().find(cmd[1])->second.restrict_topic = true;
		this->getMapChannel().find(cmd[1])->second.password = "";
		client.setNbChannel(client.getNbChannel() + 1);
		this->relayClientMessage(fdClient, fdClient, cmd[0], cmd[1]);
		std::string param = getParam(this->getMapChannel().find(cmd[1])->second);
			std::string projetdemerde = getClient(fdClient).getNickname()
			+ " " + this->getMapChannel().find(cmd[1])->first + " " + param;
			sendToClient(fdClient, "324", projetdemerde, "");
	}

	this->relayClientMessage(fdClient, fdClient, cmd[0], cmd[1]);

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
	std::string channelName = cmd[1];
	std::string rplNamReply = " := " + channelName + " :" + nickList;

	std::cout << "-----------------------------------------> nicklist : " << nickList << std::endl;
	//TODO:
	sendToClient(fdClient, "353", rplNamReply, this->getClient(fdClient).getNickname());
	sendToClient(fdClient, "366", " " + channelName + " :End of /NAMES list", this->getClient(fdClient).getNickname());

	return (0);
}

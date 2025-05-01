#include "Server.hpp"

bool	isClientOp(int fdClient, channel &chan)
{
	std::set<int>::iterator it;

	for (it = chan.listAdmin.begin(); it != chan.listAdmin.end() ; ++it)
	{
		if (*it == fdClient)
		{
			std::cout << "Client is op" << std::endl;
			return (true);
		}
	}
	return (false);
}

int	Server::setChannelTopic(const std::vector<std::string> &cmd, int fdClient)
{

	if (cmd.size() < 2)
	{
		sendToClient(fdClient, "461", " :Not enough parameters", cmd[0]);
		return (-1);
	}
	if (this->_mapChannel.find(cmd[1]) == this->_mapChannel.end())
	{
		sendToClient(fdClient, "403", " :No such channel", cmd[1]);
		return (-1);
	}
	channel &chan = this->_mapChannel.find(cmd[1])->second;
	if (chan.listClient.find(fdClient) == chan.listClient.end())
	{
		sendToClient(fdClient, "442", " :You're not on that channel", cmd[1]);
		return (-1);
	}
	if (cmd.size() == 3 && (isClientOp(fdClient, chan) == true || chan.restrict_topic == false))
	{
		if (cmd[2] == ":\r\n" || cmd[2] == ":\n")
		{
			chan.topic.clear();
		}
		else
		{
			std::string tmp = cmd[2];
			if (tmp[0] == ':')
				tmp.erase(0, 1);
			/*for (size_t i = 0; i < tmp.size(); ++i)
			{
				if (tmp[i] == '\r')
					tmp.resize(tmp.size() - 1);
			}
			tmp.resize(tmp.size() - 1);*/
			chan.topic = tmp;
		}
		this->channelSend(chan, fdClient, cmd[0], cmd[1], cmd[2]); //mettre les 2 points ? 
		return (0);
		//envoyer a tous les fdClients du chan le changement de topic
	}
	else if (cmd.size() == 3)
	{	
		sendToClient(fdClient, "482", " :You're not channel operator", cmd[1]);
		return (-1);
	}
	if (cmd.size() > 3)
	{
		sendToClient(fdClient, "ERROR", " :Too much parameters", cmd[0]);
		return (-1);
	}
	if (chan.topic.empty() == false)
	{
		sendToClient(fdClient, "332", " :" + chan.topic, cmd[1]); //pas un message d'erreur
	}
	else
	{
		sendToClient(fdClient, "331", " :No topic is set", cmd[1]); // pas un message d'erreur
	}
	return (0);
}

//que le chan existe
//checker fdClient fait parti du chan,
//si pas de 3eme arg --> veut juste lire le topic
//si 3eme arg, changer le topic seulement si operator si 3 est vide, clear le topic
//qu'il est operateur pour pouvoir modidier 

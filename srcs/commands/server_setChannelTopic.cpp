#include "Server.hpp"

bool	isClientOp(int fdClient, channel &chan)
{
	std::set<int>::iterator it;

	for (it = chan.listAdmin.begin(); it != chan.listAdmin.end() ; ++it)
	{
		if (*it == fdClient)
		{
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
		std::string tmp;
		if (cmd[2] == ":\r\n" || cmd[2] == ":\n")
		{
			chan.topic.clear();
		}
		else
		{
			tmp = cmd[2];
			if (tmp[0] == ':')
			{
				tmp.erase(0, 1);
				for (size_t i = 0; i < tmp.size(); ++i)
				{
					if (tmp[i] == '\r')
						tmp.resize(tmp.size() - 1);
				}
				tmp.resize(tmp.size() - 1);
			}
			chan.topic = tmp;
		}
		this->channelSend(chan, fdClient, cmd[0], cmd[1], tmp); 
		return (0);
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
		sendToClient(fdClient, "332", " :" + chan.topic, this->getClient(fdClient).getNickname() + " " + cmd[1]);
	}
	else
	{
		sendToClient(fdClient, "331", " :No topic is set", this->getClient(fdClient).getNickname() + " " + cmd[1]);
	}
	return (0);
}


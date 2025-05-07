#include "Server.hpp"

static bool	isNickValid(Server &server, std::string nickName);

int	Server::privmsg(std::vector<std::string> &cmd, int fdClient)
{
	//ERR_NOTEXTTOSEND
	//ERR_NORECIPIENT
	if (cmd.size() < 3)
	{
		if (cmd[1][0] == ':')
			sendToClient(fdClient, "411", " :Not recipient given", "PRIVMSG");
		else
			sendToClient(fdClient, "412", " :No text to send", "");
		return (-1);
	}
	if (cmd[1][0] == '#')
	{
		std::string channelName = cmd[1];
		std::map<std::string, channel>& chanMap = getMapChannel();
		std::set<int>::iterator it;

		if (chanMap.find(channelName) == chanMap.end())
		{
			// ERR_CANNOTSENDTOCHAN
			sendToClient(fdClient, "404", " :Cannot send to channel", channelName);
			return (-1);
		}
		if (chanMap.find(channelName)->second.listClient.find(fdClient) == chanMap.find(channelName)->second.listClient.end())
		{
			sendToClient2(fdClient, "441", " :They aren't on that channel", cmd[1]);
			return (-1);
		}
		if (cmd[2][0] == '!' || (cmd[2][0] == ':' && cmd[2][1] == '!'))
		{
			if (this->callPatrick(fdClient, cmd[2], channelName) == -1)
			{
				return (-2);
			}
			return (0);
		}
		for (it = chanMap[channelName].listClient.begin(); it != chanMap[channelName].listClient.end(); ++it)
		{
			if (*it != fdClient)
			{
				std::string tmp = cmd[2];
				if (tmp[0] == ':')
				{
					for (size_t i = 0; i < tmp.size(); ++i)
					{
						if (tmp[i] == '\r')
							tmp.resize(tmp.size() - 1);
					}
					tmp.resize(tmp.size() - 1);
				}
				relayClientMessage(fdClient, *it, cmd[0], channelName + " " + tmp);
			}
		}
		return (0);
	}
	if (cmd[1] == "Patrick")
	{
		relayClientMessage(_fdBot, fdClient, cmd[0], this->getClient(fdClient).getNickname() + 
				" : Your Amazing BOT does not reply to private message");
	}
	else
	{
		if (isNickValid(*this, cmd[1]) == true)
		{
			std::string	nickName = cmd[1];
			relayClientMessage(fdClient, this->getFdClientByNickName(nickName), cmd[0], cmd[1] + " " + cmd[2]);
		}
		else //ERR_NOSUCHNICK
		{
			sendToClient2(fdClient, "401", " :No such nick/channel", cmd[1]);
			return (-1);
		}
	}
	return (0);
}

bool	isNickValid(Server &server, std::string nickName)
{
	for (size_t i = 0; i < server.getVecClient().size(); ++i)
	{
		if (server.getVecClient()[i].getNickname() == nickName)
			return (true);
	}
	return (false);
}

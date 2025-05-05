#include "Server.hpp"

int	Server::privmsg(std::vector<std::string> &cmd, int fdClient)
{
	//ERR_TOOMANYTARGETS
	if (cmd.size() > 3)
	{
		sendToClient(fdClient, "407", " :407 recipients", cmd[1]);
		return (-1);
	} 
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
	std::cout << "check la = " << cmd[1][0] << std::endl;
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
			sendToClient(fdClient, "441", " :They aren't on that channel", cmd[1]);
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
				relayClientMessage(fdClient, *it, cmd[0], channelName + " " + cmd[2]);
			}
		}
		return (0);
	}
	else
	{
		if (cmd[1] == "Patrick")
			sendToClient(fdClient, "ERROR", " :You cannot send private message to Patrick", "");
		else
		{
			std::string	nickName = cmd[1];
			relayClientMessage(fdClient, this->getFdClientByNickName(nickName), cmd[0], nickName + " " + cmd[2]);
			return (0);
		}
	}
	//ERR_NOSUCHNICK
	sendToClient(fdClient, "401", " :No such nick/channel", cmd[1]);
	return (-1);
}

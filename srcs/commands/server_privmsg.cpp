#include "Server.hpp"
// voir :
// ERR_WILDTOPLEVEL
// RPL_AWAY
// ERR_NOTOPLEVEL
int	Server::privmsg(std::vector<std::string> &cmd, int fdClient)
{
	//Client &client = this->getClient(fdClient);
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
		std::string test = cmd[2] + "\n\r";
		for (it = chanMap[channelName].listClient.begin(); it != chanMap[channelName].listClient.end(); ++it)
		{
			if (*it != fdClient)
			{
				relayClientMessage(fdClient, *it, cmd[0], channelName + " " + cmd[2]);
			//	send(*it, test.c_str(), test.length(), 0);
				//return (0);
			}
		}		
	}
	else
	{
		std::string	nickName = cmd[1];
		std::vector<Client>& clientVec = getVecClient();
		std::string test = cmd[2] + "\n\r";
		for (size_t i = 0; i < clientVec.size(); i++)
		{
			if (clientVec[i].getNickname() == nickName)
			{
				relayClientMessage(fdClient, fdClient, cmd[0], nickName + " " + cmd[2]);
				//send(clientVec[i].getFdClient(), test.c_str(), test.length(), 0);
				return (0);
			}
		}
	}
	//ERR_NOSUCHNICK
	sendToClient(fdClient, "401", " :No such nick/channel", cmd[1]);
	return (-1);
}



/*
	for (size_t j = 0; j < server.getVecClient().size(); j++)
		{
			if (server.getVecClient()[j].getFdClient() != fdClient)  
				send(server.getVecClient()[j].getFdClient(), (*cmd)[0].c_str(), sizeof((*cmd)[0].c_str()), 0);
		}
*/

#include "Server.hpp"

int	Server::invite(std::vector<std::string> &cmd, int fdClient)
{
	//ERR_NEEDMOREPARAMS (461)
	if (cmd.size() < 3)
	{
		sendToClient(fdClient, "461", " :Not enough parameters", "INVITE");
		return (-1);
	}
	std::string	channelName = cmd[2];
	std::map<std::string, channel>& mapChannel = getMapChannel();
	std::map<std::string, channel>::iterator itmap = mapChannel.begin();
	std::string	nickName = cmd[1];
	std::vector<Client>& clientVec = getVecClient();
	std::vector<Client>::iterator it = clientVec.begin();

	// ERR_NOSUCHCHANNEL (403)
	for (; itmap != mapChannel.end(); itmap++)
	{
		if (itmap->first == channelName)
			break ;
	}
	if (itmap == mapChannel.end())
	{
		sendToClient(fdClient, "403", " :No such channel", cmd[2]);
		return (-1);
	}
	// ERR_NOSUCHNICK (401)
	for (; it != clientVec.end(); it++)
	{
		if (it->getNickname() == nickName)
			break ;
	}
	if (it == clientVec.end())
	{
		sendToClient(fdClient, "401", " :No such nick", cmd[1] + " " + cmd[2]);
		return (-1);
	}
	// ERR_NOTONCHANNEL (442)
	if (itmap->second.listClient.find(fdClient) == itmap->second.listClient.end())
	{
		sendToClient(fdClient, "442", " :You're not on that channel ", cmd[1]);
		return (-1);
	}
	// ERR_USERONCHANNEL (443)
	if (itmap->second.listClient.find(getFdClientByNickName(nickName)) != itmap->second.listClient.end())
	{
		sendToClient(fdClient, "443", " :is already on channel ", cmd[1] + " " + cmd[2]);
		return (-1);
	}

	// ERR_CHANOPRIVSNEEDED (482)
	if (itmap->second.listAdmin.find(fdClient) == itmap->second.listAdmin.end() && itmap->second.inviteOnly == true)
	{
		sendToClient(fdClient, "482", " :You're not channel operator ", cmd[1]);
		return (-1);
	}
	if (nickName != "Patrick")
	{
		itmap->second.listInvite.insert(getFdClientByNickName(nickName));
		relayClientMessage(fdClient, getFdClientByNickName(nickName), cmd[0], nickName + " " + channelName);
	}
	relayClientMessage(fdClient, fdClient, cmd[0], nickName + " " + channelName);
	if (nickName == "Patrick")
	{
		itmap->second.listInvite.insert(_fdBot);
		itmap->second.listClient.insert(_fdBot);
		this->sendInfoToChannels(itmap->second, _fdBot, "JOIN", channelName);
	}	
	return (0);
}

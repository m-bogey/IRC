#include "Server.hpp"

int	Server::kick(std::vector<std::string> &cmd, int fdClient)
{
	// la personne qui kick doit etre admin
	// le channel doit exister
	// le nickname doit exister

	//ERR_NEEDMOREPARAMS (461)
	if (cmd.size() < 3)
	{
		sendToClient2(fdClient, "461", " :Not enough parameters", "KICK");
		return (-1);
	}
	std::string	channelName = cmd[1];
	std::map<std::string, channel>& mapChannel = getMapChannel();
	std::map<std::string, channel>::iterator itmap = mapChannel.begin();
	std::string	nickName = cmd[2];
	std::vector<Client>& clientVec = getVecClient();
	std::vector<Client>::iterator it = clientVec.begin();

	// ERR_BADCHANMASK (476)
	if (channelName[0] != '#')
	{
		sendToClient(fdClient, "476", " :Bad channel mask", cmd[2]);
		return (-1);
	}
	// ERR_NOSUCHCHANNEL (403)
	for (; itmap != mapChannel.end(); itmap++)
	{
		if (itmap->first == channelName)
			break ;
	}
	if (itmap == mapChannel.end())
	{
		sendToClient2(fdClient, "403", " :No such channel", cmd[2]);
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
		sendToClient2(fdClient, "401", " :No such nick", cmd[2]);
		return (-1);
	}
	// ERR_NOTONCHANNEL (442)
	if (itmap->second.listClient.find(fdClient) == itmap->second.listClient.end())
	{
		sendToClient2(fdClient, "442", " :You're not on that channel ", cmd[1]);
		return (-1);
	}
	// ERR_CHANOPRIVSNEEDED (482)
	if (itmap->second.listAdmin.find(fdClient) == itmap->second.listAdmin.end())
	{
		sendToClient2(fdClient, "482", " :You're not channel operator ", cmd[1]);
		return (-1);
	}
	// ERR_USERNOTINCHANNEL (441)
	if (itmap->second.listClient.find(getFdClientByNickName(nickName)) == itmap->second.listClient.end())
	{
		std::cout << getFdClientByNickName(nickName) << std::endl;
		sendToClient2(fdClient, "441", " :They aren't on that channel ", cmd[2] + " " + cmd[1]);
		return (-1);
	}
	channelSend(itmap->second, fdClient, "KICK", itmap->first, nickName);
	itmap->second.listClient.erase(getFdClientByNickName(nickName));

	//this->relayClientMessage(fdClient, getFdClientByNickName(nickName), cmd[0], cmd[1]);

	return (0);
}

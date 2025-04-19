#include "Server.hpp"

int	Server::invite(std::vector<std::string> &cmd, int fdClient)
{
	// la personne qui invite doit etre admin
	// le channel doit exister
	// le nickname doit exister
	if (cmd.size() < 3)
	{
		return (-1);
	}
	std::string	channelName = cmd[2];
	std::map<std::string, channel>& mapChannel = getMapChannel();
	std::map<std::string, channel>::iterator itmap = mapChannel.begin();
	std::string	nickName = cmd[1];
	std::vector<Client>& clientVec = getVecClient();
	std::vector<Client>::iterator it = clientVec.begin();

	for (; itmap != mapChannel.end(); itmap++)
	{
		if (itmap->first == channelName)
			break ;
	}
	if (itmap == mapChannel.end())
	{
		//voir error
		return (-1);
	}

	for (; it != clientVec.end(); it++)
	{
		if (it->getNickname() == nickName)
			break ;
	}
	if (it == clientVec.end())
	{
		//voir error
		return (-1);
	}
	//verifier limite user dans channel
	//verifier limite channel dans user
	itmap->second.listClient.insert(fdClient);
	it->setNbChannel(it->getNbChannel() + 1);
	channelSend(itmap->second, fdClient, "JOIN", channelName, "");
	this->relayClientMessage(fdClient, fdClient, "JOIN", channelName);
	return (0);
}
#include "Server.hpp"

int		Server::isBotInChan(const std::string channelName)
{
	std::set<int>::iterator it;
	std::map<std::string, channel>& chanMap = this->getMapChannel();

	for (it = chanMap[channelName].listClient.begin(); it != chanMap[channelName].listClient.end(); ++it)
	{
		if (*it == _fdBot)
		{
			return (_fdBot);
		}
	}
	return (-1);
}

int	Server::callPatrick(int fdClient, const std::string &cmd, const std::string &channelName)
{
	//parser dans le vecteur
	if (this->isBotInChan(channelName) == -1)
	{	
		sendToClient(fdClient, "ERROR", " :Patrick is not in this channel", "");
		return (-1);
	}
	std::cout << "Patrick is here" << std::endl;
	return (0);
}

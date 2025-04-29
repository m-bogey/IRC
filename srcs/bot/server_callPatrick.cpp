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
	if (cmd == ":!draw\r\n")
	{
		draw(fdClient, channelName);
	}
	return (0);
}

void	Server::draw(int fdClient, const std::string &channelName)
{
	channel chan = findChannelByName(channelName);

	std::string content = "$$$_____$$$$$$$_$$$$$$$_$$$_______$$$_$$$$$$$$$$\n"
							"$$$____$$$____$$$____$$$_$$$_____$$$__$$$_______\n"
							"$$$____$$$_____$_____$$$_$$$_____$$$__$$$_______\n"
							"$$$_____$$$_________$$$___$$$___$$$___$$$$$$$$__\n"
							"$$$______$$$_______$$$_____$$$_$$$____$$$_______\n"
							"$$$_______$$$_____$$$______$$$_$$$____$$$_______\n"
							"$$$$$$$$$___$$$$$$$_________$$$$$_____$$$$$$$$$$\n";
	sendInfoToChannel(chan, _fdBot, "", content);

}

channel&	Server::findChannelByName(const std::string &channelName)
{
	std::map<std::string, channel>::iterator it = _mapChannel.find(channelName);
		return (it->second);
}
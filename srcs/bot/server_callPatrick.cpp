#include "Server.hpp"

bool checkCmdBotValid(std::string &command);

int	Server::callPatrick(int fdClient, const std::string &cmd, const std::string &channelName)
{
	//parser dans le vecteur
	std::vector<std::string> cmds;

	if (this->isBotInChan(channelName) == -1)
	{	
		sendToClient(fdClient, "ERROR", " :Patrick is not in this channel", "");
		return (-1);
	}
	if (parseCmdBot(cmd, cmds) == -1)
	{
		sendToClient(fdClient, "ERROR", " :invalid cmd", "");
		return (-1);
	}
	std::cout << "Patrick is here" << std::endl;
	return (0);
}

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

int		Server::parseCmdBot(const std::string &cmd, std::vector<std::string> &cmds)
{
	std::string			word;
	std::string			tmp(cmd);

	if (tmp[0] == ':')
		tmp.erase(tmp.begin(), tmp.begin() + 1);
	if (tmp[0] == '!')
		tmp.erase(tmp.begin(), tmp.begin() + 1);

	std::istringstream	stream(tmp);
	while (stream >> word)
	{
		std::cout << "WORD = " << word << std::endl;
		if (checkCmdBotValid(word) == false)
			return (-1);
		cmds.push_back(word);
	}
	return (0);
}

bool checkCmdBotValid(std::string &command)
{
	bool		isValid = false;
	std::string usableCmd[] = {"help", "draw"};
	int			size = sizeof(usableCmd) / sizeof (usableCmd[0]);

	for (int i = 0; i < size; ++i)
	{
		if (command == usableCmd[i])
			isValid = true;
	}
	return (isValid);
}

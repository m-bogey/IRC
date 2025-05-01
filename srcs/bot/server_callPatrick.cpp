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
	/*if (parseCmdBot(cmd, cmds) == -1)
	{
		sendToClient(fdClient, "ERROR", " :invalid cmd", "");
		return (-1);
	}*/
	if (cmd == ":!draw\r\n")
	{
		draw(fdClient, channelName);
	}
	if (cmd == ":!play\r\n")
	{
		play(fdClient, channelName);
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

void	Server::draw(int fdClient, const std::string &channelName)
{
	channel chan = findChannelByName(channelName);

	std::string content = "=) (: 0_o ;p\n";

	channelSend(findChannelByName(channelName), _fdBot, "PRIVMSG", channelName, content);
}

void	Server::play(int fdClient, const std::string &channelName)
{
	pid_t pid = fork();

	if (pid == -1)
	{
		perror("fork fail fréro");
		exit(1);
	}
	else if (pid == 0)
	{
		const char* home = getenv("HOME"); // ~/ = $HOME
		if (!home)
		{
			std::cerr << "Pas trouvé $HOME, t’as cassé l’environnement gros" << std::endl;
			exit(1);
		}
		// PROCESSUS ENFANT
		std::string path = std::string(home) + "/Downloads/BUILD_LINUX/Build_linux.x86_64";
		char *args[] = { (char*)path.c_str(), NULL };

		// Exécute ton binaire
		std::cout << "ERRRREUUR : " << path.c_str() << std::endl;
		execv(path.c_str(), args);

		// Si execvp échoue
		perror("exec fail le sang");
		this->getClient(fdClient)._cmds.clear();
		this->~Server();
		exit(1);
	}
	else
	{
		std::cout << "le petit est mort avec le status : " << std::endl;
	}

}

channel&	Server::findChannelByName(const std::string &channelName)
{
	std::map<std::string, channel>::iterator it = _mapChannel.find(channelName);
		return (it->second);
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

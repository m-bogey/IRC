#include "Server.hpp"
#include <unistd.h>
#include <sys/types.h>
#include <sys/wait.h>
#include <iostream>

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
		channelSend(findChannelByName(channelName), _fdBot, "PRIVMSG", channelName, "ERROR : You'r Amazing BOT is not in this channel");
		//sendToClient(fdClient, "ERROR", " :Patrick is not in this channel", "PRIVMSG");
		return (-1);
	}
	std::cout << "Patrick is here" << std::endl;
	if (cmd == ":!draw\r\n")
	{
		draw(fdClient, channelName);
	}
	if (cmd == ":!play\r\n")
	{
		play(fdClient, channelName);
	}
	return (0);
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
		execv(path.c_str(), args);

		// Si execvp échoue
		perror("exec fail le sang");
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
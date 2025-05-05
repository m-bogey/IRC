#include "Server.hpp"

bool checkCmdBotValid(std::string &command);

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
	std::vector<std::string>	cmds;
	//parser dans le vecteur
	if (this->isBotInChan(channelName) == -1)
	{
		channelSend(findChannelByName(channelName), _fdBot, "PRIVMSG", channelName, "ERROR : You'r Amazing BOT is not in this channel");
		return (-1);
	}
	std::cout << "Patrick is here" << std::endl;
	if (this->parseCmdBot(cmd, cmds) == -1)
	{
		channelSend(findChannelByName(channelName), _fdBot, "PRIVMSG", channelName, "I don't recognize this command");
	}
	if (cmds[0] == "draw") //else if 
	{
		draw(fdClient, channelName);
	}
	if (cmds[0] == "ping")
	{
		ping(fdClient, channelName);
	}
	if (cmds[0] == "play")
	{
		if (play(channelName, cmds) == -1)
			return (-1);
	}
	return (0);
}

void	Server::draw(int fdClient, const std::string &channelName)
{
	channel chan = findChannelByName(channelName);

	std::string content = "=) (: 0_o ;p\n";

	channelSend(findChannelByName(channelName), _fdBot, "PRIVMSG", channelName, content);
}

void	Server::ping(int fdClient, const std::string &channelName)
{
	std::string content = "Pong!\n";

	channelSend(findChannelByName(channelName), _fdBot, "PRIVMSG", channelName, content);
}

int Server::play(const std::string &channelName, std::vector<std::string>& cmds)
{
    pid_t pid = fork();
    if (pid == -1)
    {
        perror("fork fail");
        exit(1);
    }
    else if (pid == 0)
    {
        const char *home = getenv("HOME"); // ~/ = $HOME
        if (!home)
        {
            std::cerr << "Pas trouvé $HOME" << std::endl;
            exit(1);
        }
        std::string path = std::string(home) + "/Downloads/BUILD_LINUX/Build_linux.x86_6";
        char *args[] = {(char *)path.c_str(), NULL};
        // Exécute ton binaire
        if (execv(path.c_str(), args) == -1)
		{
			std::cerr << "ERRREUR EXE" << std::endl;
			return (-1);
		}
        perror("exec fail le sang");
        // Si execvp échoue
        this->~Server();
        cmds.clear();
        std::exit(1);
    }
    else
        std::cout << "mort du petit : " << std::endl;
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
		cmds.push_back(word);
	}
	if (checkCmdBotValid(cmds[0]) == false)
		return (-1);
	return (0);
}

bool checkCmdBotValid(std::string &command)
{
	bool		isValid = false;
	std::string usableCmd[] = {"help", "ping", "play"};
	int			size = sizeof(usableCmd) / sizeof (usableCmd[0]);

	for (int i = 0; i < size; ++i)
	{
		if (command == usableCmd[i])
			isValid = true;
	}
	return (isValid);
}

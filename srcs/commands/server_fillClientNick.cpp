#include "Server.hpp"

static bool		isCharValid(char c, int nbr);
static int		parseNick(const std::string &nick);
static int		checkNickAlreadyExist(Server &server, const std::string &nick);


int Server::fillClientNick(const std::vector<std::string> &cmd, int fdClient)
{
	Client &client = this->getClient(fdClient);
	std::string		oldNickname;


	std::cout << "nick = " << this->getClient(fdClient).getNickname() << std::endl;

	if (cmd.size() < 2)
	{
		sendToClient(fdClient, "431", " :No nickname given", "");
		return (-1);
	}
	if (cmd.size() > 2)
	{
		sendToClient(fdClient, "ERROR", " :Too much parameters", "NICK"); //error perso
		return (-1);
	}
	if (client.isNickValid() == true) //conditionnal jump
	{	
		oldNickname = client.getNickname();
	}
	if (parseNick(cmd[1]) == -1)
	{
		sendToClient(fdClient, "432", " :Erroneous nickname", cmd[1]);
		if (oldNickname.empty() == false)
			client.setNickname(oldNickname);
		return (-1);
	}
	if (checkNickAlreadyExist(*this, cmd[1]) == -1)
	{
		std::cout << "cmd[0] = " << cmd[0] << std::endl;
		std::cout << "cmd[1] = " << cmd[1] << std::endl;
		client.setNickname(cmd[1]);
		sendToClient(fdClient, "433", " :Nickname is already in use", cmd[1]);
		if (oldNickname.empty() == false)
			client.setNickname(oldNickname);
		return (-1);
	}
	else
	{
		if (this->getClient(fdClient).getNickname().empty() == false)
			this->reportNickchange(fdClient, cmd[0], cmd[1]);
		client.setNickname(cmd[1]);
		client.nickIsValid();
	}
	std::cout << "nickname validated" << std::endl;
	return (0);
}

static int parseNick(const std::string &nick)
{
	if (nick.size() > 9)
		return (-1);
	if (isCharValid(nick[0], 0) == false)
		return (-1);
	for (size_t i = 1; i < nick.size(); ++i)
	{
		if (isCharValid(nick[i], 1) == false)
			return (-1);
	}
	return (0);
}

static bool	isCharValid(char c, int nbr)
{
	if ((c >= 'A' && c <= 'Z') || (c >= 'a' && c <= 'z'))
		return (true);
	if (nbr == 1)
	{
		if (std::isalnum(c))
			return (true);
	}
    if (c == '[' || c == ']' || c == '\\' || c == '_' || c == '^' || c == '{' || c == '|' || c == '}' || c == '-')
        return (true);
    return (false);
}

static int		checkNickAlreadyExist(Server &server, const std::string &nick)
{
	for (size_t i = 0; i < server.getVecClient().size(); ++i)
	{
		if (server.getVecClient()[i].getNickname().empty() == false)
		{
			if (server.getVecClient()[i].getNickname() == nick)
				return (-1);
		}
	}
	return (0);
}

void	Server::reportNickchange(int fdClient, std::string cmd, std::string newNick)
{
	std::map<std::string, channel>::iterator	chan;
	std::set<int>::iterator						it;
	
	this->relayClientMessage(fdClient, fdClient, cmd, newNick);
	for (chan = _mapChannel.begin(); chan != _mapChannel.end(); ++chan)
	{
		for (it = chan->second.listClient.begin(); it != chan->second.listClient.end(); ++it)
		{
			if (*it == fdClient)
				this->sendInfoToChannels(chan->second, fdClient, cmd, newNick);
		}
	}
}

void	Server::sendInfoToChannels(channel &chan, int fdClient, std::string cmd, std::string newNick)
{
	std::set<int>::iterator it;

	for (it = chan.listClient.begin(); it != chan.listClient.end() ; ++it)
	{
		if (*it != fdClient)
		{
			this->relayClientMessage(fdClient, *it, cmd, newNick);
		}
	}
}

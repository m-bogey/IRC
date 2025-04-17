#include "Server.hpp"

static bool		isCharValid(char c, int nbr);
static int		parseNick(const std::string &nick);
static int		checkNickAlreadyExist(Server &server, const std::string &nick);

int Server::fillClientNick(const std::vector<std::string> &cmd, int fdClient)
{
	Client &client = this->getClient(fdClient);
	std::string		oldNickname;

	if (cmd.size() < 2)
	{
		sendClientError(client, "431", " :No nickname given", "");
		return (-1);
	}
	if (cmd.size() > 2)
	{
		sendClientError(client, "ERROR", " :Too much parameters", "NICK"); //error perso
		return (-1);
	}
	if (client.isNickValid() == true) //conditionnal jump
	{	
		oldNickname = client.getNickname();
	}
	client.setNickname(cmd[1]);
	if (parseNick(cmd[1]) == -1)
	{
		sendClientError(client, "432", " :Erroneous nickname", "");
		if (oldNickname.empty() == false)
			client.setNickname(oldNickname);
		return (-1);
	}
	client.getNickname().clear();
	std::cout << client.getNickname() << std::endl;
	if (checkNickAlreadyExist(*this, cmd[1]) == -1)
	{
		client.setNickname(cmd[1]);
		sendClientError(client, "433", " :Nickname is already in use", "");
		client.getNickname().clear();
		if (oldNickname.empty() == false)
			client.setNickname(oldNickname);
		return (-1);
	}
	else
	{
		client.setNickname(cmd[1]);
		client.nickisValid();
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




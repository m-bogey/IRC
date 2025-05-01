#include "Server.hpp"

static bool	isUserValid(const std::string &username);
static bool	isCharValid(char c);

int	Server::fillClientUser(const std::vector<std::string> &cmd, int fdClient)
{
	Client &client = this->getClient(fdClient);

	std::cout << "USER = " << client.getUsername() << std::endl;
	std::cout << "fdclient = " << fdClient << std::endl;
	if (client.getUsername().empty() == false)
	{
		sendToClient(fdClient, "462", " :Unauthorized command (already registered)", "");
		return (-1);
	}
	if (cmd.size() < 2)
	{
		sendToClient(fdClient, "461", " :Not enough parameters", cmd[0]);
		return (-1);
	}
	// if (isUserValid(cmd[1]) == false)
	// {
	// 	sendToClient(fdClient, "468", " :Syntax incorrect", cmd[0]);
	// }
	// if (cmd[1].size() > 20)
	// {
	// 	sendToClient(fdClient, "468", " :Username can't exceed 20 characters", cmd[0]);
	// 	return (-1);
	// }
	client.getUsername() = cmd[1];
	client.userIsValid();
	return (0);
}

static bool	isUserValid(const std::string &username)
{
	for (size_t i = 0; i < username.size(); ++i)
	{
		if (isCharValid(username[i]) == false)
			return (false);
	}
	return (true);
}

static bool isCharValid(char c)
{
    if (c == ':' || c == '\0' || c == ' ' || c == '\r' || c == '\n' || c == '@')
        return (false);
    return (true);
}

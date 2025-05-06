#include "Server.hpp"

int	Server::fillClientUser(const std::vector<std::string> &cmd, int fdClient)
{
	Client &client = this->getClient(fdClient);

	if (client.getUsername().empty() == false)
	{
		sendToClient(fdClient, "462", " :You may not reregister", "");
		return (-1);
	}
	if (cmd.size() < 2)
	{
		sendToClient(fdClient, "461", " :Not enough parameters", cmd[0]);
		return (-1);
	}
	if (cmd[1].size() > 20)
	{
		client.getUsername() = cmd[1].substr(0, 20);
	}
	else
		client.getUsername() = cmd[1];
	client.userIsValid();
	return (0);
}

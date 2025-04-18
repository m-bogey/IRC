#include "Server.hpp"

int	Server::fillClientPass(const std::vector<std::string> &cmd, int fdClient)
{
	Client &client = this->getClient(fdClient);

	if (cmd.size() < 2)
	{
		sendToClient(fdClient, "461", " :Not enough parameters", cmd[0]);
		return (-1);
	}
	if (cmd.size() > 2)
	{
		sendToClient(fdClient, "ERROR", " :Too much parameters", cmd[0]);
		return (-1);
	}
	if (client.getPass() == true)
	{
		sendToClient(fdClient, "462", " :Unauthorized command (already registered)", "");
		return (-1);
	}
	std::cout << "cmd[1] = _" << cmd[1] << "_"<< std::endl;
	std::cout << " _pass = _" << _password << "_" << std::endl;
	if (cmd[1] == _password)
		client.setPass();
	else
	{
		sendToClient(fdClient, "464", " :Password incorrect", "");
		return (-1);
	}
	return (0);
}



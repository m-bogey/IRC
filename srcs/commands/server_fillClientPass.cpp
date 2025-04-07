#include "Server.hpp"

int	Server::fillClientPass(const std::vector<std::string> &cmd, int fdClient)
{
	Client &client = this->getClient(fdClient);

	if (cmd.size() < 2)
	{
		sendClientError(client, "461", " :Not enough parameters", "PASS");
		return (-1);
	}
	if (cmd.size() > 2)
	{
		sendClientError(client, "ERROR", " :Too much parameters", "PASS");
		return (-1);
	}
	std::cout << "PAR LA " <<std::endl;
	if (client.getPass() == true)
	{
		sendClientError(client, "462", " :Unauthorized command (already registered)", "");
		return (-1);
	}
	if (cmd[1] == _password)
		client.setPass();
	else
		sendClientError(client, "ERROR", " :Bad password", "");
	return (0);
}



#include "Server.hpp"

int	Server::fillClientPass(const std::vector<std::string> &cmd, int fdClient)
{
	Client &client = this->getClient(fdClient);

	if (cmd.size() < 2)
	{
		sendClientError(client, "461", "PASS :Not enough parameters");
		return (-1);
	}
	if (cmd.size() > 2)
	{
		sendClientError(client, "ERROR", "PASS :Too much parameters"); // cette erreur n'existe pas dans le IRC
		return (-1);
	}
	std::cout << "PAR LA " <<std::endl;
	if (client.getPass() == true)
	{
		sendClientError(client, "462", " :Unauthorized command (already registered)");
		return (-1);
	}
	if (cmd[1] == _password)
		client.setPass();
	else
		sendClientError(client, "ERROR", " :Bad password"); // cette erreur n'existe pas dans le IRC
	return (0);
}



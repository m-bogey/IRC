#include "Server.hpp"

int Server::fillClientNick(const std::vector<std::string> &cmd, int fdClient)
{
	Client &client = this->getClient(fdClient);

	if (cmd.size() < 2)
	{
		sendClientError(client, "431", " :No nickname given");
		return (-1);
	}
	std::cout << "PAS FINI" << std::endl;
	return (0);
}

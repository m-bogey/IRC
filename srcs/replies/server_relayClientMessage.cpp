#include "Server.hpp"

int	Server::relayClientMessage(int fdClient, int target, const std::string &cmd, const std::string &content)
{
	std::string prefix;
	std::string response;
	Client	&client = this->getClient(fdClient);

	prefix = ":" + client.getNickname() + "!" + client.getUsername() + "@" + client.getIp();
	response = prefix + " " + cmd + " " + content + "\r\n";
	if (target != _fdBot)
	{
		std::cout << "target = " << target << std::endl;
		if (send(target, response.c_str(), response.size(), 0) == -1)
		{
			std::cerr << "Error : send, client has been disconnected" << std::endl;
			this->erasePollFd(fdClient);
			this->deleteClient(fdClient);
		}
	}
	return (0);
}

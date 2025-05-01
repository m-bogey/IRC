#include "Server.hpp"

int	Server::channelSend(channel &channel, int fdClient, std::string cmd, std::string channelName, std::string content)
{
	std::string				response;
	std::set<int>::iterator	it;
	std::string				prefix;

	Client	&client = this->getClient(fdClient);

	prefix = ":" + client.getNickname() + "!" + client.getUsername() + "@" + client.getIp();

	response = prefix + " " + cmd + " " + channelName + " " + content + "\r\n";
	it = channel.listClient.begin();
	for (; it != channel.listClient.end(); it++)
	{
		if (*it != _fdBot)
		{
			if (send(*it, response.c_str(), response.size(), 0) == -1)
			{
				std::cerr << "Error : send, client has been disconnected" << std::endl;
				this->erasePollFd(fdClient);
				this->deleteClient(fdClient);
				return (-1);
			}
		}
	}
	return (0);
}

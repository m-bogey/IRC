#include "Server.hpp"

int	Server::sendToClient2(int fdClient, const std::string &error, const std::string &message, const std::string &content)
{
 	std::string target;
	std::string response;

	if (content == "")
		response = ":" + _name + " " + error + " " + message + "\r\n";
	else
		response = ":" + _name + " " + error + " " +  this->getClient(fdClient).getNickname() + " " +content + message + "\r\n";
	if (fdClient != _fdBot)
	{
		if (send(fdClient, response.c_str(), response.size(), 0) == -1)
		{
			std::cerr << "Error : send, client has been disconnected" << std::endl;
			this->erasePollFd(fdClient);
			this->deleteClient(fdClient);
			return (-1);
		}
	}
	return (0);
}

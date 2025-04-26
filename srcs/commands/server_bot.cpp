#include "Server.hpp"

int	Server::bot(std::vector<std::string> &cmd, int fdClient)
{
	if (cmd.size() < 2)
	{
		sendToClient(fdClient, "461", " :Not enough parameters", cmd[0]);
		return (-1);
	}
	if (this->_mapChannel.find(cmd[1]) == this->_mapChannel.end())
	{
		sendToClient(fdClient, "403", " :No such channel", cmd[1]);
		return (-1);
	}
	channel &chan = this->_mapChannel.find(cmd[1])->second;
	if (chan.listClient.find(fdClient) == chan.listClient.end())
	{
		sendToClient(fdClient, "442", " :You're not on that channel", cmd[1]);
		return (-1);
	}
	joinChannel(cmd, fdClient);
	return (0);
}
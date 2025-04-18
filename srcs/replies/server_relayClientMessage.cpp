#include "Server.hpp"

int	Server::relayClientMessage(int fdClient, int target, const std::string &cmd, const std::string &content)
{
	std::string prefix;
	std::string response;
	Client	&client = this->getClient(fdClient);

	prefix = ":" + client.getNickname() + "!" + client.getUsername() + "@" + client.getIp();
	response = prefix + " " + cmd + " " + content + "\r\n";
	std::cout << "RESPONSE = " << response << std::endl;
	if (send(target, response.c_str(), response.size(), 0) == -1)
	{
		std::cerr << "Error : send" <<std::endl;
		close(fdClient);
		deleteClient(fdClient);
		//Il faut supprimer le fd dans le vector de fd de poll, comment faire ?
		std::cerr << "Client disconnected" << std::endl;
	}
	return (0);
}

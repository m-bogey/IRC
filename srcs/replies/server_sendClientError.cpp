#include "Server.hpp"

int	Server::sendClientError(Client &client, const std::string &error, const std::string &message, const std::string &command)
{
 	std::string target;
	std::string response;

	if (client.getNickname().empty() == true)
		target = "*";
	else
		target = client.getNickname();

	if (command == "")
		response = ":" + _name + " " + error + " " + target + message + "\n\r";
	else
		response = ":" + _name + " " + error + " " + target + " " + command + message + "\n\r";
	if (send(client.getFdClient(), response.c_str(), response.size(), 0) == -1)
	{
		std::cerr << "Error : send" <<std::endl;
		close(client.getFdClient());
		deleteClient(client.getFdClient());
		//Il faut supprimer le fd dans le vector de fd de poll, comment faire ?
		std::cerr << "Client disconnected" << std::endl;
		return (-1);
	}
	return (0);
}

#include "Server.hpp"

int	Server::sendToClient(int fdClient, const std::string &error, const std::string &message, const std::string &content)
{
 	std::string target;
	std::string response;

/*	if (client.getNickname().empty() == true)
		target = "*";
	else
		target = client.getNickname();
*/
	if (content == "")
		response = ":" + _name + " " + error + " " + message + "\n\r";
	else
		response = ":" + _name + " " + error + " " + content + message + "\n\r";
	if (send(fdClient, response.c_str(), response.size(), 0) == -1)
	{
		std::cerr << "Error : send" <<std::endl;
		close(fdClient);
		deleteClient(fdClient);
		//Il faut supprimer le fd dans le vector de fd de poll, comment faire ?
		std::cerr << "Client disconnected" << std::endl;
		return (-1);
	}
	return (0);
}

//	response = ":" + _name + " " + error + " " + target + message + "\n\r";
//response = ":" + _name + " " + error + " " + target + " " + content + message + "\n\r";

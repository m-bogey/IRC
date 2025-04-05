#include "Server.hpp"
#include "Client.hpp"

int read_client(Server &server, std::string input, int fdClient) //passer en void ?
{
	std::vector<std::string> *cmd;

	if (input.empty() == true)
		return (0);
	cmd = parseCommand(input);
	if (cmd == NULL)
	{
		send(fdClient, "Error : command is not valid\n", 29, 0);
		return (0); //fait quitter le serveur a changer
	}
	if ((*cmd)[0] == "PASS")
	{
		server.fillClientPass(*cmd, fdClient);
	}
	if ((*cmd)[0] == "NICK")
	{
		server.fillClientNick(*cmd, fdClient);
	}

	else if ((*cmd)[0] == "JOIN")
	{
		ft_join(server, (*cmd)[1], fdClient);
	}
/*	for (size_t j = 0; j < server.getVecClient().size(); j++)
	{
		if (server.getVecClient()[j].getFdClient() != fdClient)  
			send(server.getVecClient()[j].getFdClient(), (*cmd)[0].c_str(), sizeof((*cmd)[0].c_str()), 0);
	}*/
	return (0);
}


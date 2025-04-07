#include "Server.hpp"
#include "Client.hpp"

int read_client(Server &server, std::string input, int fdClient) //passer en void ?
{
	std::vector<std::string> cmd;

	if (input.empty() == true)
		return (0);
	if (parseCommand(input, cmd) == -1)
	{
		server.sendClientError(server.getClient(fdClient), "421", " :Unknown command", cmd[0]);
		return (0);
	}
	if (cmd[0] == "PASS")
	{
		server.fillClientPass(cmd, fdClient);
	}
	else if (cmd[0] == "NICK" && server.getClient(fdClient).getPass() == true)
	{
		server.fillClientNick(cmd, fdClient);
		//envoyer aux autre clients l'info ?
	}
	else if (cmd[0] == "USER") //&& server.getClient(fdClient).isNickValid() == true)
	{
		std::cout << "COMMANDE USER EN EXECUTION" << std::endl;
		server.fillClientUser(cmd, fdClient);
	}

	else if (cmd[0] == "JOIN")
	{
		ft_join(server, cmd[1], fdClient);
	}
/*	for (size_t j = 0; j < server.getVecClient().size(); j++)
	{
		if (server.getVecClient()[j].getFdClient() != fdClient)  
			send(server.getVecClient()[j].getFdClient(), (*cmd)[0].c_str(), sizeof((*cmd)[0].c_str()), 0);
	}*/
	return (0);
}


#include "Server.hpp"
#include "Client.hpp"

int	onlySpaces(std::string &input)
{
	for (size_t i = 0; i < input.size(); ++i)
	{
		if (isspace(input[i]) == false)
			return (false);
	}
	return (true);
}

int read_client(Server &server, std::string input, int fdClient) //passer en void ?
{
	std::vector<std::string>	cmd;
	int							value;

	std::cout << "INPUT = " << input << std::endl;
	if (input.empty() == true || onlySpaces(input) == true) // erreur si que espace ?
		return (0);
	value = parseCommand(input, cmd);
	if (value == -1)
	{
		server.sendClientError(server.getClient(fdClient), "Error", " :Invalid syntax", "");
		return (0);
	}
	if (value == -2)
	{
		server.sendClientError(server.getClient(fdClient), "421", " :Unknown command", cmd[0]);
		return (0);
	}
	std::cout << "is registered = " << server.getClient(fdClient).isRegistered() << std::endl;
	std::cout << "fdClient = " << fdClient << std::endl;
	// if (cmd[0] == "PASS")
	// {
	// 	server.fillClientPass(cmd, fdClient);
	// }
	// else if (cmd[0] == "NICK" && server.getClient(fdClient).getPass() == true)
	// {
	// 	server.fillClientNick(cmd, fdClient);
	// 	//envoyer aux autre clients l'info ?
	// }
	// else if (cmd[0] == "USER" )//&& server.getClient(fdClient).isNickValid() == true)
	// {
	// 	server.fillClientUser(cmd, fdClient);
	// }
	// else if (server.getClient(fdClient).isRegistered() == true)
	// {
		if (cmd[0] == "JOIN")
		{
			server.joinChannel(cmd, fdClient);
		}
		if (cmd[0] == "PRIVMSG")
		{
			server.privmsg(cmd, fdClient);
		}
		/*	for (size_t j = 0; j < server.getVecClient().size(); j++)
			{
			if (server.getVecClient()[j].getFdClient() != fdClient)  
			send(server.getVecClient()[j].getFdClient(), (*cmd)[0].c_str(), sizeof((*cmd)[0].c_str()), 0);
			}*/
	//}
	//else
	//	server.sendClientMessage(fdClient, "ERROR", "You must be registered to enter basic command", "");
	return (0);
}


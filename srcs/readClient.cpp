#include "Server.hpp"
#include "Client.hpp"

int	onlySpaces(std::string &input);
int	checkInputValid(Server &server, std::vector<std::string> &cmd, std::string input, int fdClient);

void read_client(Server &server, std::string input, int fdClient) //passer en void ?
{
	std::vector<std::string>	cmd;

	if (checkInputValid(server, cmd, input, fdClient) == -1)
		return ;
	
	if (cmd[0] == "PASS")
	{
		server.fillClientPass(cmd, fdClient);
	}
	else if (cmd[0] == "NICK" && server.getClient(fdClient).getPass() == true)
	{
		server.fillClientNick(cmd, fdClient);
		//envoyer aux autre clients l'info ?
	}
	else if (cmd[0] == "USER")// && server.getClient(fdClient).isNickValid() == true)
	{
		server.fillClientUser(cmd, fdClient);
	}
	std::cout << "is client registered = "<< server.getClient(fdClient).isRegistered() << std::endl;
	 if (server.getClient(fdClient).isRegistered() == true) //mettre else if
	{
		if (cmd[0] == "JOIN")
		{
			server.joinChannel(cmd[1], fdClient);
		}
		if (cmd[0] == "TOPIC")
		{
			server.setChannelTopic(cmd, fdClient);
		}
		/*	for (size_t j = 0; j < server.getVecClient().size(); j++)
			{
			if (server.getVecClient()[j].getFdClient() != fdClient)  
			send(server.getVecClient()[j].getFdClient(), (*cmd)[0].c_str(), sizeof((*cmd)[0].c_str()), 0);
			}*/
	}
	//else
	//	server.sendToClient(fdClient, "ERROR", " :You must be registered to enter basic command", "");
}

int	checkInputValid(Server &server, std::vector<std::string> &cmd, std::string input, int fdClient)
{
	int value;

	if (input.empty() == true || onlySpaces(input) == true) // erreur si que espace ?
		return (-1);
	value = parseCommand(input, cmd);
	if (value == -1)
	{
		server.sendToClient(fdClient, "Error", " :Invalid syntax", "");
		return (-1);
	}
	if (value == -2)
	{
		server.sendToClient(fdClient, "421", " :Unknown command", cmd[0]);
		return (-1);
	}
	return (0);
}

int	onlySpaces(std::string &input)
{
	for (size_t i = 0; i < input.size(); ++i)
	{
		if (isspace(input[i]) == false)
			return (false);
	}
	return (true);
}

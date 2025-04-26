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
	else if (cmd[0] == "USER" && server.getClient(fdClient).isNickValid() == true)
	{
		server.fillClientUser(cmd, fdClient);
	}
//	std::cout << "is client registered = "<< server.getClient(fdClient).isRegistered() << std::endl;
	if (server.getClient(fdClient).isRegistered() == true) //mettre else if
	{
		if (cmd[0] == "JOIN")
		{
			server.joinChannel(cmd, fdClient);
		}
		if (cmd[0] == "PRIVMSG")
		{
			server.privmsg(cmd, fdClient);
		}
		if (cmd[0] == "TOPIC")
		{
			server.setChannelTopic(cmd, fdClient);
		}
		if (cmd[0] == "MODE")
		{
			server.mode(cmd, fdClient);
		}
		if (cmd[0] == "INVITE")
		{
			server.invite(cmd, fdClient);
		}
		if (cmd[0] == "KICK")
		{
			server.kick(cmd, fdClient);
		}
		if (cmd[0] == "BOT")
		{
			server.bot(cmd, fdClient);
		}
		if (cmd[0] == "WHO")
			return ;
	}
	//else
	//	server.sendToClient(fdClient, "ERROR", " :You must be registered to enter basic command", "");
}

int	checkInputValid(Server &server, std::vector<std::string> &cmd, std::string input, int fdClient)
{
	int value;

	if (input == "CAP LS 302\r\n")
		return (-1);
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

#include "Server.hpp"
#include "Client.hpp"

int	onlySpaces(std::string &input);
int	checkInputValid(Server &server, std::vector<std::string> &cmd, std::string input, int fdClient);

int read_client(Server &server, std::string input, int fdClient)
{
	std::vector<std::string>	cmd;

	if (checkInputValid(server, cmd, input, fdClient) == -1)
		return (0);
	std::cout << "---------------READ CLIENT------------------------" << std::endl;
	printVector(cmd);
	std::cout << "--------------------------------------------------" << std::endl;
	if (cmd[0] == "PASS")
	{
		server.fillClientPass(cmd, fdClient);
	}
	else if (cmd[0] == "NICK" &&  server.getClient(fdClient).getPass() == true)
	{
		server.fillClientNick(cmd, fdClient);
	}
	else if (cmd[0] == "USER" && server.getClient(fdClient).getPass() == true)
	{
		server.fillClientUser(cmd, fdClient);
	}
	server.validRegistration(fdClient);
	if (server.getClient(fdClient).isRegistered() == true)
	{
		if (cmd[0] == "JOIN")
		{
			server.joinChannel(cmd, fdClient);
		}
		if (cmd[0] == "PRIVMSG")
		{
			if (server.privmsg(cmd, fdClient) == -2)
			{
				return (-1);
			}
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
		if (cmd[0] == "WHO")
			return (0);
	}
	return (0);
}

int	checkInputValid(Server &server, std::vector<std::string> &cmd, std::string input, int fdClient)
{
	int value;

	if (input == "CAP LS 302\r\n")
		return (-1);
	if (input.empty() == true || onlySpaces(input) == true)
		return (-1);
	value = parseCommand(input, cmd);
	if (value == -1)
	{
		server.sendToClient(fdClient, "421", " :Error Invalid syntax", "");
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

void	printStr(std::string str) //a enlever
{
	for (size_t i = 0; i < str.size(); ++i)
	{
		if (str[i] == '\r')
			std::cout << "\\" << "r";
		else if (str[i] == '\n')
			std::cout << "\\" << "n";
		else if (str[i] != '\r')
			std::cout << str[i];
	}
	std::cout << std::endl;
}

void	printVector(std::vector<std::string> cmd) // A ENLEVERRR
{
	for (size_t i = 0; i < cmd.size(); ++i)
	{
		std::cout << "_Vector = ";
		printStr(cmd[i]);
	}
}

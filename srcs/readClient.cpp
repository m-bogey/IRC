#include "Server.hpp"
#include "Client.hpp"

std::vector<std::string>	*parseCommand(std::string &input);
bool						checkCmdValid(std::string &word);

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
	if ((*cmd)[0] == "JOIN")
	{
		ft_join(server, *cmd, fdClient);
	}	
/*	for (size_t j = 0; j < server.getVecClient().size(); j++)
	{
		if (server.getVecClient()[j].getFdClient() != fdClient)  
			send(server.getVecClient()[j].getFdClient(), (*cmd)[0].c_str(), sizeof((*cmd)[0].c_str()), 0);
	}*/
	if ((*cmd)[0] == "PRIVMSG")
	{
		ft_privmsg(server, *cmd, fdClient);
	}
	return (0);
}

std::vector<std::string>	*parseCommand(std::string &input)
{
	if (isspace(input[0]))
		return (NULL);
	//effacer les white spaces a la fin ?
	
	std::vector<std::string> *cmd = new std::vector<std::string>(); //pas besoin de malloc avec une taille ?
	std::istringstream	words(input);
	std::string			word;

	while (words >> word)
	{
		std::cout << "word : " << word << std::endl;
		cmd->push_back(word);
	}
	if (checkCmdValid((*cmd)[0]) == false)
		return (NULL);
	return (cmd);
}

bool checkCmdValid(std::string &command)
{
	bool		isValid = false;
	std::string usableCmd[] = {"PASS", "NICK", "USER", "JOIN", "KICK", "INVITE", "TOPIC", "MODE", "PRIVMSG"}; // d'autres ?
	int			size = sizeof(usableCmd) / sizeof (usableCmd[0]);

	for (int i = 0; i < size; ++i)
	{
		if (command == usableCmd[i])
			isValid = true;
	}
	return (isValid);
}

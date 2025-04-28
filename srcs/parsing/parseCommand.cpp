#include "Server.hpp"

/*std::string trimEnd(std::string &str) 
{
    std::string::size_type i = str.length() - 1;
  
	while (std::isspace(str[i]))
	{
		if (str[i] != '\n')
			str.erase(i, 1);
      i--;
    }
  return (str);
}
*/
bool checkCmdValid(std::string &command);

int parseCommand(std::string &input, std::vector<std::string> &cmd)
{
	std::string		word;

	if (input[0] == ' ')
		return (-1); 
//	input = trimEnd(input);
	for (size_t i = 0; i < input.size(); ++i)
	{
		if (input[i] != ' ' && input[i] != '\n'  && input[i] != '\r' && isspace(input[i]) && word[0] != ':') //\n et word empty
			return (-1);
		if (input[i] == ' ' && input[i + 1] == ' ' && word[0] != ':') // sort de la memoire avec i + 1 ?
			return (-1);
		if (input[i] == ' ' && word.empty() == false && word[0] != ':')
		{
			cmd.push_back(word);
			word.clear();
		}
		if (input[i] != ' ' || word[0] == ':')
			word += input[i];
	}
	if (word.empty() == false && word != "\n")
	{
		if (word[0] != ':')
		{
			for (size_t i = 0; i < word.size(); ++i)
			{
				if (word[i] == '\r')
					word.resize(word.size() - 1); //enleve le /n si pas : dans le dernier parametre
			}
			word.resize(word.size() - 1); //enleve le /n si pas : dans le dernier parametre
		}
		cmd.push_back(word);
		word.clear();
	}
	if (checkCmdValid(cmd[0]) == false)
		return (-2);
//	printVector(cmd); // ENLEVER
	return (0);
}

bool checkCmdValid(std::string &command)
{
	bool		isValid = false;
	std::string usableCmd[] = {"PASS", "NICK", "USER", "JOIN", "KICK", "INVITE", "TOPIC", "MODE", "PRIVMSG", "WHO", "BOT"}; // d'autres ?
	int			size = sizeof(usableCmd) / sizeof (usableCmd[0]);

	for (int i = 0; i < size; ++i)
	{
		if (command == usableCmd[i])
			isValid = true;
	}
	return (isValid);
}

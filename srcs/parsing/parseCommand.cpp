#include "Server.hpp"

void	printVector(std::vector<std::string> cmd) // A ENLEVERRR
{
	for (size_t i = 0; i < cmd.size(); ++i)
	{
		std::cout << "VECTOR :_" << cmd[i] << "_" << std::endl;
	}
}

std::string trimEnd(std::string &str) 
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

bool checkCmdValid(std::string &command);

int parseCommand(std::string &input, std::vector<std::string> &cmd)
{
	if (input[0] == ' ')
		return (-1);
	//effacer les white spaces a la fin ?
	
	//cmd = new std::vector<std::string>(); //malloc avec taille ?
	std::string					word;

		std::cout << "PAR ICIIIII" << std::endl;
	std::cout << "_" << input << "_" <<std::endl;
	input = trimEnd(input);
	std::cout << "_" << input << "_" <<std::endl;
	for (size_t i = 0; i < input.size(); ++i)
	{
		if (input[i] != ' ' && input[i] != '\n' && isspace(input[i]) && word[0] != ':') //\n et word empty
		{
			std::cout << "NIAUE" <<std::endl;
			return (-1);
		}
		if (input[i] == ' ' && input[i + 1] == ' ' && word[0] != ':') // sort de la memoire avec i + 1 ?
		{

			std::cout << "CONNARD" <<std::endl;
			return (-1);
		}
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
			word.resize(word.size() - 1); //enleve le /n si pas : dans le denier parametre
		cmd.push_back(word);
		word.clear();
	}
	if (checkCmdValid(cmd[0]) == false)
	{
		std::cout << "PD" << std::endl;
		return (-1);
	}
	printVector(cmd);
	return (0);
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

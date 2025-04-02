#include "commande.hpp"

void ft_privmsg(Server &server, std::vector<std::string>& cmd, int clientSpeak)
{
	if (cmd.size() != 3)
	{
		std::cout << "privmsg need : cmd user/channel message" << std::endl;
		return ;
	}
	std::string	targetName = cmd[1];
	std::string	message = cmd[2];
	// size_t		pos;
	
	// pos = arg1.find(":");
	// targetName = arg1.substr(0, pos);
	// message = arg1.substr(pos + 2);

	// std::cout << " taget -> " << targetName << "-> message " << message << std::endl;
	// recuperer argument et parser user et message ?
	(void)clientSpeak;
	if (targetName[0] == '#')
	{
		if (server.getMapChannel().find(targetName.substr(1)) != server.getMapChannel().end())
		{
			for (size_t j = 0; j < server.getVecClient().size(); j++)
			{
				if (server.getVecClient()[j].getFdClient() != clientSpeak)
					send(server.getVecClient()[j].getFdClient(), message.c_str(), sizeof(message), 0);
			}
		}
	}
	// else : envoi a user cible si il existe
}


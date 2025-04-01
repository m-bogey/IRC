#include "commande.hpp"

void ft_privmsg(Server &server, std::string arg1, int clientSpeak)
{
	std::string	targetName;
	std::string	message;
	size_t		pos;
	
	pos = arg1.find(":");
	targetName = arg1.substr(0, pos);
	message = arg1.substr(pos + 2);

	std::cout << " taget -> " << targetName << "-> message " << message << std::endl;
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
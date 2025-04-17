#include "Server.hpp"

/*
	-i : definir/supprimer le canal sur invitation uniquement
	-t : definir/supprimer restrictions cmd TOPIC
	-k : definir/supprimer mdp
	-o : donner/retirer privilege op canal
	-l : definir/supprimer limite d'utilisateurs pour le canal
*/

// [MODE] [nom channel] [-x]

int	Server::mode(std::vector<std::string> &cmd, int clientSpeak)
{
	std::map<std::string, channel>::iterator it;

	it = this->getMapChannel().find(cmd[1]);
	if (it == this->getMapChannel().end())
    return 1;

	channel& channel = it->second;
	if (cmd[2] == "-i")
	{
		if (channel.inviteOnly == false)
			channel.inviteOnly = true;
		else
			channel.inviteOnly = false;
	}
	//TODO: -t
	if (cmd[2] == "-k")
	{
		if (cmd.size() > 3)
			channel.password = cmd[2];
		else
			channel.password = "";
	}
	if (cmd[2] == "-o")
	{
		std::string targetNickname = cmd[3];
		Client* clientPtr = NULL;

		for (std::vector<Client>::iterator it = getVecClient().begin(); it != getVecClient().end(); ++it)
		{
			if (it->getNickname() == targetNickname)
			{
				clientPtr = &(*it);
				break;
			}
		}

		if (clientPtr)
		{
			int adminFd = clientPtr->getFdClient();
			if (channel.listAdmin.find(adminFd) == channel.listAdmin.end())
				channel.listAdmin.insert(adminFd);
			else
				channel.listAdmin.erase(adminFd);
		}
		else
		{
			// Le client avec le nickname donné n’existe pas
			std::cerr << "Client " << targetNickname << " introuvable frérot." << std::endl;
		}
	}
		//TODO: -l

	return (0);
}

//gerer channel inviteOnly

//gerer chennal limit client


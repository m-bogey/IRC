#include "Server.hpp"
#include <sstream> // convert to int
/*
	-i : definir/supprimer le canal sur invitation uniquement
	-t : definir/supprimer restrictions cmd TOPIC
	-k : definir/supprimer mdp
	-o : donner/retirer privilege op canal
	-l : definir/supprimer limite d'utilisateurs pour le canal
*/

// [MODE] [nom channel] [-x]

// 324

#include <string>

std::string getParam(channel chan)
{
	std::string res;

	res = "+";
	if (chan.inviteOnly == true)
		res += "i";
	if (chan.restrict_topic == true)
		res += "t";
	if (chan.password != "")
		res += "k";
	if (chan.limitNbClients != -1)
		res += "l";
	return (res);
}

int	Server::mode(std::vector<std::string> &cmd, int fdClient)
{
	// ERR_NEEDMOREPARAMS (461)
	if (cmd.size() < 3)
	{
		if (cmd.size() == 2 && cmd[1][0] == '#')
		{
			std::string param = getParam(this->getMapChannel().find(cmd[1])->second);
			channelSend(this->getMapChannel().find(cmd[1])->second, fdClient, cmd[0], cmd[0], param);
			return (-1);
		}
		sendToClient(fdClient, "461", " :Not enough parameters ", cmd[1]);
		return (-1);
	}

	std::map<std::string, channel>::iterator it;

	it = this->getMapChannel().find(cmd[1]);
	//  ERR_NOSUCHCHANNEL (403)
	if (it == this->getMapChannel().end())
	{
		sendToClient(fdClient, "403", " :No such channel ", cmd[1]);
    	return (-1);
	}
	// ERR_CHANOPRIVSNEEDED (482)
	if (it->second.listAdmin.find(fdClient) == it->second.listAdmin.end())
	{
		sendToClient(fdClient, "482", " :You're not channel operator ", cmd[1]);
		return (-1);
	}
	std::cout << cmd[2] << std::endl;
	//RPL_CHANNELMDEIS
	if (cmd[2].length() != 2)
	{
		std::string param = getParam(this->getMapChannel().find(cmd[1])->second);
		channelSend(this->getMapChannel().find(cmd[1])->second, fdClient, cmd[0], cmd[0], "+t");
		//sendToClient(fdClient, "324", " :MODE arguments ", cmd[1]);
    	return (-1);
	}

	std::string	channelName = it->first;
	channel& 	channel = it->second;
	if (cmd[2][1] == 'i')
	{
		if (cmd[2][0] == '-')
			channel.inviteOnly = false;
		else if (cmd[2][0] == '+')
			channel.inviteOnly = true;
	}
	else if (cmd[2][1] == 't')
	{
		if (cmd[2][0] == '-')
			channel.restrict_topic = false;
		else if (cmd[2][0] == '+')
			channel.restrict_topic = true;
	}
	else if (cmd[2][1] == 'k')
	{
		if (cmd[2][0] == '+')
		{
			if (cmd.size() > 3)
				channel.password = cmd[3];
			else
			{
				sendToClient(fdClient, "461", " :Not enough parameters ", cmd[1]);
				return (-1);
			}
		}
		else if (cmd[2][0] == '-')
			channel.password = "";
	}
	else if (cmd[2][1] == 'o')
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
			if (channel.listAdmin.find(adminFd) == channel.listAdmin.end() && cmd[2][0] == '+')
				channel.listAdmin.insert(adminFd);
			else if (channel.listAdmin.find(adminFd) != channel.listAdmin.end() && cmd[2][0] == '-')
				channel.listAdmin.erase(adminFd);
		}
		else
		{
			// Le client avec le nickname donné n’existe pas
			std::cerr << "Client " << targetNickname << " introuvable." << std::endl;
		}
	}
	else if (cmd[2][1] == 'l')
	{
		if (cmd[2][0] == '+')
		{
			std::istringstream iss(cmd[3]);
			int limit;
			if (iss >> limit && limit > 0)
				channel.limitNbClients = limit;
			else
			{
				std::cerr << "Limite invalide : '" << cmd[3] << "'" << std::endl;
			}
		}
		else if (cmd[2][0] == '-')
			channel.limitNbClients = -1;
	}
	else
	{
		sendToClient(fdClient, "324", " :MODE arguments ", cmd[1]);
    	return (-1);
	}

	std::string	param;
	if (cmd.size() > 3)
		param = cmd[2] + " " + cmd[3];
	else
		param = cmd[2];
	channelSend(channel, fdClient, cmd[0], channelName, param);
	return (0);
}

//gerer channel inviteOnly

//gerer chennal limit client

/*
       353    RPL_NAMREPLY
              "( "=" / "*" / "@" ) <channel>
               :[ "@" / "+" ] <nick> *( " " [ "@" / "+" ] <nick> )
         - "@" is used for secret channels, "*" for private
           channels, and "=" for others (public channels).

*/
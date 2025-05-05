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

//message derreur mode +o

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
	{
		std::stringstream ss;
		ss << chan.limitNbClients;
		std::string str = ss.str();
		res += "l " + str;
	}
	return (res);
}

int	Server::mode(std::vector<std::string> &cmd, int fdClient)
{
	std::cout << "cmd size = " << cmd.size() << std::endl;
	// ERR_NEEDMOREPARAMS (461)
	if (cmd.size() < 3)
	{
		if (cmd.size() == 1)
		{
			sendToClient(fdClient, "461", " :Not enough parameters ", " ");
			return (-1);
		}
		if (cmd.size() == 2 && cmd[1][0] == '#')
		{
			std::string param = getParam(this->getMapChannel().find(cmd[1])->second);
			std::string projetdemerde = getClient(fdClient).getNickname()
			+ " " + this->getMapChannel().find(cmd[1])->first + " " + param;
			sendToClient(fdClient, "324", projetdemerde, "");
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
	//RPL_CHANNELMDEIS
	for (size_t i = 0; i < cmd[2].size(); ++i)
	{
		if (i == 0 && (cmd[2][i] != '+' && cmd[2][i] != '-'))
		{
			sendToClient(fdClient, "472", " :is unknown mode char to me " + std::string(1, cmd[2][i]), "");
			return (-1);
		}
		if (i > 0 && (cmd[2][i] != 'i' && cmd[2][i] != 't' && cmd[2][i] != 'k' && cmd[2][i] != 'o' && cmd[2][i] != 'l'))
		{
			sendToClient(fdClient, "472", " :is unknown mode char to me " + std::string(1, cmd[2][i]), "");
			return (-1);
		}
	}
	std::string	channelName = it->first;
	channel& 	channel = it->second;
	for (size_t i = 1; i < cmd[2].size(); ++i)
	{
		if (cmd[2][i] == 'i')
		{
			if (cmd[2][0] == '-')
				channel.inviteOnly = false;
			else if (cmd[2][0] == '+')
				channel.inviteOnly = true;
		}
		else if (cmd[2][i] == 't')
		{
			if (cmd[2][0] == '-')
				channel.restrict_topic = false;
			else if (cmd[2][0] == '+')
				channel.restrict_topic = true;
		}
		else if (cmd[2][i] == 'k') // marche pas avec operator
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
		else if (cmd[2][i] == 'o') // marche pas !
		{
			if (cmd.size() < 3)
			{
				sendToClient(fdClient, "461", " :Not enough parameters ", cmd[1]);
				return (-1);
			}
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
				sendToClient(fdClient, "441", " :They aren't on that channel", cmd[3] + " " + cmd[1]);
				return (-1);
			}
		}
		else if (cmd[2][i] == 'l')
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

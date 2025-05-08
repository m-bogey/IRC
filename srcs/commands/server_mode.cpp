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

static void	i_mode(std::vector<std::string> &cmd, channel& channel, size_t i);
static void	t_mode(std::vector<std::string> &cmd, channel& channel, size_t i);

std::string Server::getParam(channel chan)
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
			if (this->getMapChannel().find(cmd[1]) == this->getMapChannel().end())
			{
				sendToClient2(fdClient, "403", " :No such channel ", cmd[1]);
				return (-1);
			}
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
		sendToClient2(fdClient, "482", " :You're not channel operator ", cmd[1]);
		return (-1);
	}
	//RPL_CHANNELMDEIS
	for (size_t i = 0; i < cmd[2].size(); ++i)
	{
		if (i == 0 && (cmd[2][i] != '+' && cmd[2][i] != '-'))
		{
			sendToClient2(fdClient, "472", " :is unknown mode char to me for " + cmd[1], std::string(1, cmd[2][i]));
			return (-1);
		}
		if (i > 0 && (cmd[2][i] != 'i' && cmd[2][i] != 't' && cmd[2][i] != 'k' && cmd[2][i] != 'o' && cmd[2][i] != 'l'))
		{
			sendToClient2(fdClient, "472", " :is unknown mode char to me for " + cmd[1], std::string(1, cmd[2][i]));
			return (-1);
		}
	}
	size_t		argIndex = 3;
	std::string	channelName = it->first;
	channel& 	channel = it->second;
	for (size_t i = 1; i < cmd[2].size(); ++i)
	{
		i_mode(cmd, channel, i);
		t_mode(cmd, channel, i);
		if (cmd[2][i] == 'k') // marche pas avec operator
		{
			if (cmd[2][0] == '+')
			{
				if (cmd.size() > argIndex && argIndex != 0)
				{
					channel.password = cmd[argIndex];
					if (cmd.size() + 1 > argIndex)
						argIndex++;
					else
						argIndex = 0;
				}
				else
				{
					sendToClient2(fdClient, "461", " :Not enough parameters ", cmd[1]);
					continue;
				}
			}
			else if (cmd[2][0] == '-')
				channel.password = "";
		}
		else if (cmd[2][i] == 'o') // marche pas !
		{
			if (cmd.size() <= argIndex)
			{
				sendToClient2(fdClient, "461", " :Not enough parameters ", cmd[1]);
				continue;
			}
			std::string targetNickname = cmd[argIndex];
			Client* clientPtr = NULL;
			if (cmd.size() + 1 > argIndex)
				argIndex++;
			else
				argIndex = 0;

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
				sendToClient(fdClient, "441", " :They aren't on that channel", cmd[2] + " " + cmd[1]);
				continue;
			}
		}
		else if (cmd[2][i] == 'l')
		{
			if (cmd[2][0] == '+' && argIndex != 0)
			{
				std::istringstream iss(cmd[argIndex]);
				int limit;
				if (iss >> limit && limit > 0)
				{
					channel.limitNbClients = limit;
					if (cmd.size() + 1 > argIndex)
						argIndex++;
					else
						argIndex = 0;
				}
				else
				{
					sendToClient2(fdClient, "461", " :Not enough parameters ", cmd[0]);
					std::cerr << "Limite invalide : '" << cmd[argIndex] << "'" << std::endl;
					if (cmd.size() + 1 > argIndex)
						argIndex++;
					else
						argIndex = 0;
					continue ;
				}
			}
			else if (cmd[2][0] == '-')
				channel.limitNbClients = -1;
		}
		std::string	param;
		param += cmd[2][0];
		param += cmd[2][i];
		if (cmd.size() > 3 && argIndex != 0)
		{
			param += " ";
			param += cmd[argIndex - 1];
		}
		channelSend(channel, fdClient, cmd[0], channelName, param);
	}
	return (0);
}

static void	i_mode(std::vector<std::string> &cmd, channel& channel, size_t i)
{
	if (cmd[2][i] == 'i')
	{
		if (cmd[2][0] == '-')
			channel.inviteOnly = false;
		else if (cmd[2][0] == '+')
			channel.inviteOnly = true;
	}
}

static void	t_mode(std::vector<std::string> &cmd, channel& channel, size_t i)
{
	if (cmd[2][i] == 't')
	{
		if (cmd[2][0] == '-')
			channel.restrict_topic = false;
		else if (cmd[2][0] == '+')
			channel.restrict_topic = true;
	}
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

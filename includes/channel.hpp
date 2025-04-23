#ifndef CHANNEL_HPP
# define CHANNEL_HPP

#include "channel.hpp"
#include "Client.hpp"
#include "string"
#include <set>

struct channel
{
	std::set<int>	listClient; //voir si mettre client
	std::set<int>	listAdmin;  //voir si mettre client
	int				creator;
	std::string		topic;
	bool			inviteOnly;
	int				limitNbClients;
	std::string		password;
	std::set<int> 	listInvite;
	bool			restrict_topic;
};

#endif

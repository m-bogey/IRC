#ifndef CHANNEL_HPP
# define CHANNEL_HPP

#include <string>
#include <set>

struct channel
{
	std::string name;
	std::set<std::string> listUser;
};


#endif
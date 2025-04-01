#ifndef COMMANDE_HPP
# define COMMANDE_HPP

#include "Server.hpp"

class Server;

void ft_join(Server &server, std::string channelName, int clientSpeak);
void ft_privmsg(Server &server, std::string arg1, int clientSpeak);

#endif
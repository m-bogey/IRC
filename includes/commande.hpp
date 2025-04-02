#ifndef COMMANDE_HPP
# define COMMANDE_HPP

#include "Server.hpp"

class Server;

void ft_join(Server &server, std::vector<std::string>& cmd, int clientSpeak);
void ft_privmsg(Server &server, std::vector<std::string>& cmd, int clientSpeak);

#endif
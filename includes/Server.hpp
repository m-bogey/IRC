#ifndef SERVER_HPP
# define SERVER_HPP

# include <sys/socket.h>
# include <sys/types.h>
# include <iostream>
# include <unistd.h>
# include <netinet/in.h>
# include <arpa/inet.h>
#include <cstring> // strlen
#include <cstdlib>
#include <poll.h>
#include <vector>
#include <map>
#include <cstdio>
#include <string>
#include <cctype>
#include <sstream>
#include "Client.hpp"
#include "channel.hpp"
#include "commande.hpp"

int parsing(int ac, char** av);

typedef struct // inutile ?	
{
	std::string PASS;
	std::string	NICK;
	std::string	USER;
}Info;


# define BACKLOG 5 //noombre de connexions en attentes

class	Server
{
	private : 
		std::string				_name;
		struct sockaddr_in		_addrServer;
		int						_fdServer;
		int						_port;
		std::string				_password;
		std::vector<Client>		_vecClient;
		std::map<std::string, channel>	_mapChannel;

	public :
		Server();
		Server(int port, const std::string &password);
		Server(const Server &other);
		Server	&operator=(const Server &other);
		~Server();

		//method
		int			getFdServer(void);
		Client		*createClientServer(struct sockaddr *client);
		int			fillClientInformations(int fdClient, Info &clientInfo);
		std::string	getInfo(const std::string &message, const std::string &str, bool &status);
		int			checkPassword(int socketClient);
		void		addClient(Client &client);
		Client		&getClient(int fdClient);
		void		deleteClient(int fdclient);
		int			sendClientError(Client &client, const std::string &error, const std::string &message, 
				const std::string &command);
		int			sendClientMessage(Client &client, const std::string &code, const std::string &message, 
				const std::string &command);
		int			sendClientMessage(int fdClient, const std::string &message);
		int			fillClientPass(const std::vector<std::string> &cmd, int fdClient);
		int			fillClientNick(const std::vector<std::string> &cmd, int fdClient);
		int			fillClientUser(const std::vector<std::string> &cmd, int fdClient);
		int			joinChannel(std::vector<std::string> &cmd, int clientSpeak);
		int			mode(std::vector<std::string> &cmd, int clientSpeak);
		int			privmsg(std::vector<std::string> &cmd, int fdClient);
		void		printVecClient();

		std::vector<Client>&	getVecClient();
		std::map<std::string, channel>&	getMapChannel();
};

int	handlingMultipleConnections(Server &server);
int read_client(Server &server, std::string input, int fdClient);
int parseCommand(std::string &input, std::vector<std::string> &cmd);
//-------- les print -------
void printChannels(Server& server);
void	printVector(std::vector<std::string> cmd); // A ENLEVERRR

#endif

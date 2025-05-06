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
#include <cerrno>
#include <string>
#include <cctype>
#include <sstream>
#include "Client.hpp"
#include "channel.hpp"
#include "commande.hpp"

int parsing(int ac, char** av);

# define BACKLOG 5 

class	Server
{
	private : 
		std::string				_name;
		struct sockaddr_in		_addrServer;
		int						_fdServer;
		std::vector<pollfd>		_fds;
		int						_port;
		std::string				_password;
		int						_fdBot;
		std::vector<Client>		_vecClient;
		std::map<std::string, channel>	_mapChannel;


	public :

		Server();
		Server(int port, const std::string &password);
		~Server();

		//method
		int			handlingMultipleConnections(void);
		std::string	getInfo(const std::string &message, const std::string &str, bool &status);
		int			checkPassword(int socketClient);
		Client		&getClient(int fdClient);
		int			getFdClientByNickName(std::string nickName);
		void		deleteClient(int fdclient);
		void		erasePollFd(int fdClient);


		//add client
		int			addNewClient(void);
		int			connectClientToServer(struct sockaddr_in client);

		//readClient
		//
		void		validRegistration(int fdClient);
		int			getDataFromClient(int fdClient, size_t &i);
		int			storeClientData(int fdClient, char *clientInput);

		int			sendToClient(int fdClient, const std::string &error, const std::string &message, 
				const std::string &content);

		int			relayClientMessage(int fdClient, int target, const std::string &cmd, const std::string &content);
		int			sendClientMessage(int fdClient, const std::string &message);
		int			sendToClient2(int fdClient, const std::string &error, const std::string &message, const std::string &content);
		int			channelSend(channel &channel, int fdClient, std::string cmd, std::string channelName, std::string content);

		void		welcomeUser(Client &client);
		channel&	findChannelByName(const std::string &channelName);

		//COMMANDS
		int			fillClientPass(const std::vector<std::string> &cmd, int fdClient);
		int			fillClientNick(const std::vector<std::string> &cmd, int fdClient);
		int			fillClientUser(const std::vector<std::string> &cmd, int fdClient);
		int			setChannelTopic(const std::vector<std::string> &cmd, int fdClient);
		int			joinChannel(std::vector<std::string> &cmd, int clientSpeak);
		std::string getParam(channel chan);
		int			mode(std::vector<std::string> &cmd, int clientSpeak);
		int			privmsg(std::vector<std::string> &cmd, int fdClient);
		int			invite(std::vector<std::string> &cmd, int fdClient);
		int			kick(std::vector<std::string> &cmd, int fdClient);

		//NICK
		void	reportNickchange(int fdClient, std::string cmd, std::string newNick);
		void	sendInfoToChannels(channel &chan, int fdClient, std::string cmd, std::string newNick);


		//bot
		void	initBot(void);
		int		bot(std::vector<std::string> &cmd, int fdClient);
		int		callPatrick(int fdClient, const std::string &cmd, const std::string &channelName);
		int		isBotInChan(const std::string channelName);
		int		parseCmdBot(const std::string &cmd, std::vector<std::string> &cmds);
		void	draw(int fdClient, const std::string &channelName);
		void	play(int fdClient, const std::string &channelName);
		void	ping(int fdClient, const std::string &channelName);
		int		play(const std::string &channelName, std::vector<std::string>& cmds);

		std::vector<Client>&	getVecClient();
		std::map<std::string, channel>&	getMapChannel();
};

int read_client(Server &server, std::string input, int fdClient);
int parseCommand(std::string &input, std::vector<std::string> &cmd);
//-------- les print -------
void printChannels(Server& server);
void	printVector(std::vector<std::string> cmd); // A ENLEVERRR
void	printStr(std::string str); //a enlever
#endif

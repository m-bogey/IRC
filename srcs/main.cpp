#include "Server.hpp"
#include <csignal>
//htons (Host to Network Short(16bits)) converti l'ordre des octets de notre ordinateur en ordre utilise sur le reseau. 16bits --> le port TCP est un entier de 16bits
//le protocle TCP/IP exigent des donnes dans un ordre particulier (Big Endian), aussi Network Byte Order.
//Le but que le serveur et le client meme sur des machines differente peuvent interpreter les donnes correctement

Server* server = NULL;

void signalHandler(int signum)
{
    if (server)
    {
		server->_fds.clear();
        delete server;
        server = NULL;
    }
    exit(signum);
}

int main(int ac, char **av)
{
	try
	{		
		if (parsing(ac, av) == -1)
			return (1);
		// Setup signal handler pour SIGINT (Ctrl+C)
    	signal(SIGINT, signalHandler);
		signal(SIGCHLD, SIG_IGN); //evite deco client play
		
		server = new Server(atol(av[1]), av[2]);

		if (server->handlingMultipleConnections() == -1)
		{
			std::cerr << "PLAY ECHOUE" << std::endl;
			delete server;
			return (1);
		}
		delete server;
	}
	catch (std::exception &ref)
	{
		std::cerr << ref.what() << std::endl;
		return (1);
	}
	return (0);
}

#include "Server.hpp"
//htons (Host to Network Short(16bits)) converti l'ordre des octets de notre ordinateur en ordre utilise sur le reseau. 16bits --> le port TCP est un entier de 16bits
//le protocle TCP/IP exigent des donnes dans un ordre particulier (Big Endian), aussi Network Byte Order.
//Le but que le serveur et le client meme sur des machines differente peuvent interpreter les donnes correctement

int main(int ac, char **av)
{
	try
	{		
		if (parsing(ac, av) == -1)
			return (1);

		Server	server(atol(av[1]), av[2]);

		if (server.handlingMultipleConnections() == -1)
			return (1);
	}
	catch (std::exception &ref)
	{
		std::cerr << ref.what() << std::endl;
		return (1);
	}
	return (0);
}

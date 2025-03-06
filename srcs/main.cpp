#include "Server.hpp"

//htons (Host to Network Short(16bits)) converti l'ordre des octets de notre ordinateur en ordre utilise sur le reseau. 16bits --> le port TCP est un entier de 16bits
//le protocle TCP/IP exigent des donnes dans un ordre particulier (Big Endian), aussi Network Byte Order.
//Le but que le serveur et le client meme sur des machines differente peuvent interpreter les donnes correctement

int main(int ac, char **av)
{
	(void)av;
	(void)ac;
	try
	{
		Server	test;
		struct	sockaddr_in	addrClient;
		int		SocketClient;

		SocketClient = test.acceptClientConnexion((struct sockaddr*)&addrClient);
		if (SocketClient == -1)
		{
			std::cerr << "Error : Client socket cant be created" << std::endl;
			return (-1);
		}
	}
	catch (std::exception &ref)
	{
		std::cerr << ref.what() << std::endl;
		return (1);
	}
}

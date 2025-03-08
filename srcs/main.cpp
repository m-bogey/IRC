#include "Server.hpp"
#include <cstdlib>
//htons (Host to Network Short(16bits)) converti l'ordre des octets de notre ordinateur en ordre utilise sur le reseau. 16bits --> le port TCP est un entier de 16bits
//le protocle TCP/IP exigent des donnes dans un ordre particulier (Big Endian), aussi Network Byte Order.
//Le but que le serveur et le client meme sur des machines differente peuvent interpreter les donnes correctement

int parsing(int ac, char** av);
int validePort(char *port);

int main(int ac, char **av)
{
	try
	{
		if (parsing(ac, av) == -1)
			return (-1);

		Server	test(atol(av[1]), av[2]);
		struct	sockaddr_in	addrClient;
		int		SocketClient;

		SocketClient = test.acceptClientConnexion((struct sockaddr*)&addrClient);
		if (SocketClient == -1)
		{
			std::cerr << "Error : Client socket cant be created" << std::endl;
			return (-1);
		}
		close(SocketClient);
	}
	catch (std::exception &ref)
	{
		std::cerr << ref.what() << std::endl;
		return (1);
	}
}




int parsing(int ac, char** av)
{
	if(ac != 3)
	{
		std::cerr << "Need 3 arguments" << std::endl;
		return (-1);
	}
	if (validePort(av[1]) == -1)
		return (-1);
	
	return (0);
}

int validePort(char *port)
{
	int value;

	for (size_t i = 0; i < strlen(port); i++)
	{
		if (!isdigit(port[i]))
		{
			std::cout << "Port : need only number" << std::endl;
			return (-1);
		}
	}
	value = atoi(port);
	if (value < 1024 || value > 65535)
	{
		std::cout << "Port : can't less than 1024 or more than 65535" << std::endl;
		return (-1);
	}
	return (0);
}
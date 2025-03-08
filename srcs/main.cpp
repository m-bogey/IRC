#include "Server.hpp"
#include <cstdlib>
//htons (Host to Network Short(16bits)) converti l'ordre des octets de notre ordinateur en ordre utilise sur le reseau. 16bits --> le port TCP est un entier de 16bits
//le protocle TCP/IP exigent des donnes dans un ordre particulier (Big Endian), aussi Network Byte Order.
//Le but que le serveur et le client meme sur des machines differente peuvent interpreter les donnes correctement



int parsing(int ac, char** av);
int validePort(char *port);
int	connectClientToServer(Server &server);


int main(int ac, char **av)
{
	try
	{		
		std::string	input;
    Server	test(atol(av[1]), av[2]);
    
    if (parsing(ac, av) == -1)
			return (-1);
		while (true)
		{
		/*	std::cin >> input;
			if (input == "EXIT") //leak de fd si je le met la ?
				break ;*/
			if (connectClientToServer(server) == -1)
				return (1);
	}
	catch (std::exception &ref)
	{
		std::cerr << ref.what() << std::endl;
		return (1);
	}
	return (0);
}

https://github.com/m-bogey/IRC/pull/5/conflict?name=srcs%252FServer.cpp&ancestor_oid=84d43ff7ccdcfc56fae43c3d61738cf92ce9fd2b&base_oid=a4132a14766610d451579a0a122e7ce15f25ea06&head_oid=3da805e83377f5e04b8a5d2ab9397804aa9dfed8int	connectClientToServer(Server &server)
{
	struct sockaddr_in	addrClient; // va permettre d'avoir l'adresse ip pas besoin de stocker a long terme
	int					fdClient;

	fdClient = server.createSocketClientServer((struct sockaddr*)&addrClient);
	if (fdClient == -1)
	{
		std::cerr << "Error : Client socket cant be created" << std::endl;
		return (-1);
		//creer client et ajouter au serveur
	}
	close(fdClient); //pas close dans irc, stocker
	return (0);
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
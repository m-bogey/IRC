#include "Server.hpp"

//htons (Host to Network Short(16bits)) converti l'ordre des octets de notre ordinateur en ordre utilise sur le reseau. 16bits --> le port TCP est un entier de 16bits
//le protocle TCP/IP exigent des donnes dans un ordre particulier (Big Endian), aussi Network Byte Order.
//Le but que le serveur et le client meme sur des machines differente peuvent interpreter les donnes correctement

int	connectClientToServer(Server &server)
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

int main(int ac, char **av)
{
	(void)av;
	(void)ac;
	try
	{		
		Server		server;
		std::string	input;
		while (true)
		{
		/*	std::cin >> input;
			if (input == "EXIT") //leak de fd si je le met la ?
				break ;*/
			if (connectClientToServer(server) == -1)
				return (1);
		}
	}
	catch (std::exception &ref)
	{
		std::cerr << ref.what() << std::endl;
		return (1);
	}
	return (0);
}

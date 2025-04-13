#include "Server.hpp"

int validePort(char *port);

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

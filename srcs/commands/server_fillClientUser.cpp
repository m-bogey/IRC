#include "Server.hpp"

//static bool	isUserValid(const std::string &username);
//static bool	isCharValid(char c); //a changer

int	Server::fillClientUser(const std::vector<std::string> &cmd, int fdClient)
{
	Client &client = this->getClient(fdClient);

	if (client.getUsername().empty() == false)
	{
		sendClientError(client, "461", " :Not enough parameters", "USER");
		return (-1);
	}
	if (cmd.size() < 2)
	{
		sendClientError(client, "462", " :Unauthorized command (already registered)", "");
		return (-1);
	}
	client.getUsername() = cmd[1];
	client.validRegistration();
	return (0);
}

/*static bool	isUserValid(const std::string &username)
{
	for (size_t i = 0; i < username.size(); ++i)
	{
		if (isCharValid(username[i]) == false)
			return (false);
	}
	return (true);
}*/


/*static bool		isCharValid(char c) //a changer
{
    // Vérifier si le caractère appartient à l'une des plages autorisées
    if ((c >= 0x01 && c <= 0x09) ||   // Plage %x01-09
        (c >= 0x0B && c <= 0x0C) ||   // Plage %x0B-0C
        (c >= 0x0E && c <= 0x1F) ||   // Plage %x0E-1F
        (c >= 0x21 && c <= 0x3F) ||   // Plage %x21-3F
        (c >= 0x41 && c <= 0xFF)) {   // Plage %x41-FF
        return (true); // Le caractère est valide
    }
    return (false); // Le caractère est invalide
}*/




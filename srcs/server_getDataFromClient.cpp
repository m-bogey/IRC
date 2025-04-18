#include "Server.hpp"

std::vector<std::string> splitCommandIfNecessary(std::string &buffer);
void	printVector(std::vector<std::string> cmd); // A ENLEVERRR

void	Server::storeClientData(int fdClient, char *clientInput)
{
	std::vector<std::string>	cmds;
	std::string					&buffer = this->getClient(fdClient).getBuffer();

	std::cout << "clientInput = " << clientInput << std::endl;
	std::cout << "buffer = " << buffer << std::endl;
	buffer += clientInput;
	if (buffer.find('\n', 0) != std::string::npos)
	{
		cmds = splitCommandIfNecessary(buffer);
		printVector(cmds);
		for (size_t i  = 0; i < cmds.size(); ++i)
		{
			read_client(*this, cmds[i], fdClient); // a mettre en tant que fonction membre
		}
	}

}

int	Server::getDataFromClient(int fdClient, std::vector<pollfd> &fds, size_t &i)
{
	int		bytesRead;
	char	clientInput[1024];



	memset(clientInput, 0, sizeof(clientInput));
	bytesRead = recv(fdClient, clientInput, sizeof(clientInput), 0);
	if (bytesRead == -1)
	{
		std::cerr << "Error : recv" << std::endl; // pas quitter juste deco le client ? 
		return (-1);
	}
	else if (bytesRead == 0)
	{
		std::cout << "Client disconnected" << std::endl;
		close(fdClient); //--> A rajouter dans delete client
		fds.erase(fds.begin() + i);
		this->deleteClient(fdClient);
		//				server.printVecClient();
		//supprimer le client dans le serveur;
		--i; //ajuster l'index apres suppression, pourquoi ? A REVOIR
	}
	else if (bytesRead > 512) //mettre la taille total du buffer peut être ?
		sendToClient(fdClient, "ERROR", " :Too much caracters", "");
	else if (bytesRead > 0)
	{
		this->storeClientData(fdClient, clientInput);
		memset(clientInput, 0, sizeof(clientInput));
	}
	return (0);
}

std::vector<std::string> splitCommandIfNecessary(std::string &buffer)
{
	std::vector<std::string> cmds;

	for (size_t i = 0; i < buffer.size(); ++i)
	{
		if (buffer[i] == '\n')
		{
			//			printStr(clientInput);
			cmds.push_back(buffer.substr(0, i + 1));
			buffer.erase(buffer.begin(), buffer.begin() + i + 1);
			i = 0;
		}
	}
	return (cmds);
}

void	printStr(std::string str) //a enlever
{
	for (size_t i = 0; i < str.size(); ++i)
	{
		if (str[i] == '\r')
			std::cout << "\\" << "r";
		else if (str[i] == '\n')
			std::cout << "\\" << "n";
		else if (str[i] != '\r')
			std::cout << str[i];
	}
	std::cout << std::endl;
}

void	printVector(std::vector<std::string> cmd) // A ENLEVERRR
{
	for (size_t i = 0; i < cmd.size(); ++i)
	{
		std::cout << "_Vector = ";
		printStr(cmd[i]);
	}
}

#include "Server.hpp"

std::vector<std::string> splitCommandIfNecessary(std::string &buffer);
void	printVector(std::vector<std::string> cmd); // A ENLEVERRR

int	Server::getDataFromClient(int fdClient, size_t &i)
{
	int		bytesRead;
	char	clientInput[1024];

	memset(clientInput, 0, sizeof(clientInput));
	bytesRead = recv(fdClient, clientInput, sizeof(clientInput), 0);
	if (bytesRead == -1)
	{
		std::cerr << "Error : recv" << std::endl;
		this->erasePollFd(fdClient);
		this->deleteClient(fdClient);
	}
	else if (bytesRead == 0)
	{
		std::cout << "FdClient = " << fdClient << std::endl;
		std::cout << "Client disconnected" << std::endl;
		this->erasePollFd(fdClient);
		
		this->deleteClient(fdClient);
		--i; //ajuster l'index apres suppression, pourquoi ? A REVOIR
	}
	else if (bytesRead > 512 || this->getClient(fdClient).getBuffer().size() > 512)
	{
		sendToClient(fdClient, "ERROR", " :Too much characters", "");
		if (this->getClient(fdClient).getBuffer().empty() == false)
			this->getClient(fdClient).getBuffer().clear();
	}
	else if (bytesRead > 0)
	{
		if (this->storeClientData(fdClient, clientInput) == -1)
			return (-1);
		memset(clientInput, 0, sizeof(clientInput));
	}
	return (0);
}

int	Server::storeClientData(int fdClient, char *clientInput)
{
	std::vector<std::string>	cmds;
	std::string					&buffer = this->getClient(fdClient).getBuffer();

	buffer += clientInput;
	if (buffer.find('\n', 0) != std::string::npos)
	{
		cmds = splitCommandIfNecessary(buffer);
		printVector(cmds);
		for (size_t i  = 0; i < cmds.size(); ++i)
		{
			if (read_client(*this, cmds[i], fdClient) == -1)
			{
				cmds.clear();
				std::cout << "ICII " << std::endl;
				return (-1);
			}
		}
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

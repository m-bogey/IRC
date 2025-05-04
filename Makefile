NAME = ircserv

CXX = c++

CXXFLAGS = -Wall -Wextra -Iincludes -std=c++98 -g3

SRCS = main.cpp \
	   Server.cpp \
	   Client.cpp \
	   server_handlingMultipleConnections.cpp \
	   tousLesPrint.cpp \
	   readClient.cpp \
	   server_addNewClient.cpp \
	   server_getDataFromClient.cpp \
	   parsing/parsing.cpp \
	   parsing/parseCommand.cpp \
	   commands/server_fillClientPass.cpp \
	   commands/server_fillClientNick.cpp \
	   commands/server_fillClientUser.cpp \
	   commands/server_joinChannel.cpp \
	   commands/server_setChannelTopic.cpp \
	   commands/server_privmsg.cpp \
	   commands/server_mode.cpp \
	   commands/server_kick.cpp \
	   commands/server_invite.cpp \
	   replies/server_sendToClient.cpp \
	   replies/server_sendToClient2.cpp \
	   replies/server_relayClientMessage.cpp \
	   replies/server_channelSend.cpp \
	   bot/server_callPatrick.cpp \
	
SRC = $(addprefix srcs/, $(SRCS))

OBJS = $(addprefix .build/, $(SRCS:.cpp=.o))

DEPS = $(OBJS:.o=.d)

all: $(NAME)

$(NAME): $(OBJS)
	$(CXX) -o $(NAME) $(OBJS)

.build/%.o: srcs/%.cpp | .build #.build/commande
	mkdir -p $(dir $@) # Crée le répertoire cible
	$(CXX) $(CXXFLAGS) -MMD -MP -c $< -o $@

.build:
	mkdir -p .build

.build/commande:
	mkdir -p .build/commande

-include $(DEPS)

re: fclean all

clean:
	rm -rf $(OBJS) .build

fclean: clean
	rm -rf $(NAME)

.PHONY: all re fclean clean

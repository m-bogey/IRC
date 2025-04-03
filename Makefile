NAME = ircserv

CXX = c++

CXXFLAGS = -Wall -Wextra -Werror -Iincludes -std=c++98 -g3

SRCS = main.cpp \
	   Server.cpp \
	   parsing/parsing.cpp \
	   Client.cpp \
	   handlingMultipleConnections.cpp \
	   tousLesPrint.cpp \
	   commands/ft_join.cpp \
	   readClient.cpp \
	   parsing/parseCommand.cpp \
	   commands/server.fillClientPass.cpp \
	   commands/server.fillClientNick.cpp
	
SRC = $(addprefix srcs/, $(SRCS))

OBJS = $(addprefix .build/, $(SRCS:.cpp=.o))

DEPS = $(OBJS:.o=.d)

all: $(NAME)

$(NAME): $(OBJS)
	$(CXX) -o $(NAME) $(OBJS)

.build/%.o: srcs/%.cpp | .build .build/commande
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

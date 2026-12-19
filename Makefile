SRCS =./srcs/Handler.cpp  ./srcs/ConfigParser.cpp #./srcs/Server.cpp ./srcs/main.cpp 
INCLUDES = ./includes/Handler.hpp ./includes/Interface.hpp ./includes/Server.hpp ./includes/Config.hpp
CC = c++
CFLAGS = -Wall -Werror -Wextra -std=c++98 -g


OBJS = ${SRCS:%.cpp=%.o}

NAME = webserv

all: $(NAME)

$(OBJ_DIR)/%.o: %.cpp $(INCLUDES)
	$(CC) $(CFLAGS) -c $< -o $@

$(NAME): $(OBJS)
	$(CC) $(CFLAGS) $(OBJS) -o $(NAME)

clean:
	rm -rf $(OBJ_DIR)
	rm -rf $(OBJS)
	
fclean: clean
	rm -f $(NAME)

re: fclean all

.PHONY: all clean fclean re
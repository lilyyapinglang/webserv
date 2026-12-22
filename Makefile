INCLUDES = ./includes/Handler.hpp ./includes/Interface.hpp ./includes/Server.hpp ./includes/Config.hpp
CXX = c++
CXXFLAGS = -Wall -Werror -Wextra -g -MMD -MP -I includes # -std=c++98 


SRCS     = srcs/Handler.cpp \
           srcs/ConfigParser.cpp \
           srcs/main_test.cpp \
           srcs/Response.cpp \
           srcs/router.cpp
           # srcs/Server.cpp

OBJ_DIR  = objs

OBJS     = $(SRCS:%.cpp=$(OBJ_DIR)/%.o)
DEPS     = $(OBJS:.o=.d)

NAME = webserv

all: $(NAME)

$(NAME): $(OBJS)
	$(CXX) $(CXXFLAGS) $(OBJS) -o $(NAME)

$(OBJ_DIR)/%.o: %.cpp
	@mkdir -p $(dir $@)
	$(CXX) $(CXXFLAGS) -c $< -o $@

-include $(DEPS)

clean:
	rm -rf $(OBJ_DIR)
	
fclean: clean
	rm -f $(NAME)

re: fclean all

.PHONY: all clean fclean re
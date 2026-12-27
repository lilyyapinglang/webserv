<<<<<<< HEAD
INCLUDES = ./includes/Handler.hpp ./includes/Interface.hpp ./includes/Server.hpp ./includes/Config.hpp
CXX = c++
CXXFLAGS = -Wall -Werror -Wextra -g -MMD -MP -I includes -std=c++98 
=======
NAME		:= webserv
>>>>>>> refs/remotes/origin/test/integration

CXX			:= c++
CXXFLAGS	:= -Wall -Wextra -Werror -std=c++98 $(EXTRA_FLAGS)
DEPFLAGS	:= -MMD -MP

<<<<<<< HEAD
SRCS     = srcs/Handler.cpp \
           srcs/ConfigParser.cpp \
           srcs/main_test.cpp \
           srcs/Response.cpp \
           srcs/router.cpp
           # srcs/Server.cpp

OBJ_DIR  = objs

OBJS     = $(SRCS:%.cpp=$(OBJ_DIR)/%.o)
DEPS     = $(OBJS:.o=.d)
=======
SRC_DIR		:= srcs
OBJ_DIR		:= obj
INC_DIR		:= includes
>>>>>>> refs/remotes/origin/test/integration

SRCS		:= main.cpp \
			   net/Listener.cpp \
			   net/Server.cpp \
			   ConfigParser.cpp \
			   Response.cpp \
			   router.cpp \
			   Handler.cpp

OBJS		:= $(addprefix $(OBJ_DIR)/, $(SRCS:.cpp=.o))
DEPS		:= $(OBJS:.o=.d)

all: $(NAME)

$(NAME): $(OBJS)
<<<<<<< HEAD
	$(CXX) $(CXXFLAGS) $(OBJS) -o $(NAME)

$(OBJ_DIR)/%.o: %.cpp
	@mkdir -p $(dir $@)
	$(CXX) $(CXXFLAGS) -c $< -o $@

-include $(DEPS)
=======
	$(CXX) $(CXXFLAGS) $(OBJS) -o $@

$(OBJ_DIR)/%.o: $(SRC_DIR)/%.cpp
	@mkdir -p $(dir $@)
	$(CXX) $(CXXFLAGS) $(DEPFLAGS) -I$(INC_DIR) -c $< -o $@
>>>>>>> refs/remotes/origin/test/integration

clean:
	rm -rf $(OBJ_DIR)

fclean: clean
	rm -f $(NAME)

re: fclean all

# Build de debug
debug:
	$(MAKE) fclean
	$(MAKE) all EXTRA_FLAGS="-g3 -fsanitize=address,undefined"

-include $(DEPS)

.PHONY: all clean fclean re debug

NAME		:= webserv

CXX			:= c++
CXXFLAGS	:= -Wall -Wextra -Werror -std=c++98 $(EXTRA_FLAGS)
DEPFLAGS	:= -MMD -MP

SRC_DIR		:= srcs
OBJ_DIR		:= obj
INC_DIR		:= includes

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
	$(CXX) $(CXXFLAGS) $(OBJS) -o $@

$(OBJ_DIR)/%.o: $(SRC_DIR)/%.cpp
	@mkdir -p $(dir $@)
	$(CXX) $(CXXFLAGS) $(DEPFLAGS) -I$(INC_DIR) -c $< -o $@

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

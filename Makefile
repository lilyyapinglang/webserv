NAME		:= webserv

CXX			:= c++
CXXFLAGS	:= -Wall -Wextra -Werror -std=c++98 $(EXTRA_FLAGS) 
DEPFLAGS	:= -MMD -MP

SRC_DIR		:= srcs
OBJ_DIR		:= obj
INC_DIR		:= includes

TEST_RESPONSE_SRCS := main_test.cpp ConfigParser.cpp Response.cpp router.cpp
TEST_RESPONSE_OBJS :=$(addprefix $(OBJ_DIR)/test_, $(TEST_RESPONSE_SRCS:.cpp=.o))

SRCS		:= main.cpp \
			   net/Listener.cpp \
			   net/Server.cpp \
			   net/Client.cpp \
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
	rm -f response_test

re: fclean all

# Build de debug
debug:
	$(MAKE) fclean
	$(MAKE) all EXTRA_FLAGS="-g3 -fsanitize=address,undefined"

test: response_test

response_test: $(TEST_RESPONSE_OBJS)
	$(CXX) $(CXXFLAGS) $(TEST_RESPONSE_OBJS) -o $@

$(OBJ_DIR)/test_%.o: $(SRC_DIR)/%.cpp
	@mkdir -p $(dir $@)
	$(CXX) $(CXXFLAGS) $(DEPFLAGS) -I$(INC_DIR) -c $< -o $@

-include $(DEPS)

.PHONY: all clean fclean re debug

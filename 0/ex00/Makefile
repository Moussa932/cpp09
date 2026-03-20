CC = c++
CPPFLAGS = -Wall -Wextra -Werror -std=c++98 -g

SRC = src/BitcoinExchange.cpp src/main.cpp
OBJ = $(SRC:.cpp=.o)
NAME = btc 
HEARDER = inc/BitcoinExchange.hpp

all: $(NAME)

$(NAME): $(OBJ)
	$(CC) $(CPPFLAGS) $(OBJ) -o $(NAME)

%.o: %.cpp $(HEARDER)
	$(CC) $(CPPFLAGS) -c $< -o $@

clean:
	rm -f $(OBJ)

fclean: clean
	rm -f $(NAME)

re: fclean all

.PHONY: all clean fclean re

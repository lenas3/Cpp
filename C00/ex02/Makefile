NAME = account

# FIX: Derleme testiyle kontrol et, test.cpp kalıyor?
SRC = Account.cpp \
		tests.cpp

OBJS = $(SRC:.cpp=.o)

INCLUDES = -I include 
CC = c++
CXXFLAGS = -Wall -Wextra -Werror -std=c++98

all: $(NAME)

$(NAME): $(OBJS)
	$(CC) $(CXXFLAGS) $(OBJS) -o $(NAME) 
%.o: %.cpp
	$(CC) $(CXXFLAGS) -c $< -o $@ $(INCLUDES)

clean:
	rm -f $(OBJS)

fclean: clean
	rm -f $(NAME)

re: fclean all

.PHONY: all clean fclean re
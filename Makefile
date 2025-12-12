NAME	=	my_torch_analyzer

CC	=	g++

RM	=	rm -f

SRCS	=	src/main.cpp \
		src/Matrix.cpp \
		src/Parser.cpp

OBJS	=	$(SRCS:.cpp=.o)

CPPFLAGS = -I ./include
CXXFLAGS = -Wall -Wextra -Werror -std=c++17

all:	$(NAME)

$(NAME):	$(OBJS)
	$(CC) $(OBJS) -o $(NAME)

clean:
	$(RM) $(OBJS)

fclean: clean
	$(RM) $(NAME)

re: fclean all

.PHONY: all clean fclean re

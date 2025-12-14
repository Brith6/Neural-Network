NAME	=	my_torch_analyzer
NAME_GEN =	my_torch_generator

CC	=	g++

RM	=	rm -f

COMMON_SRCS = src/Matrix.cpp \
			  src/Layer.cpp \
			  src/Network.cpp \
			  src/Parser.cpp

MAIN_SRCS	=	src/main.cpp $(COMMON_SRCS)
GEN_SRCS	=	src/generator.cpp $(COMMON_SRCS)

MAIN_OBJS	=	$(MAIN_SRCS:.cpp=.o)
GEN_OBJS	=	$(GEN_SRCS:.cpp=.o)

CPPFLAGS = -I ./include
CXXFLAGS = -Wall -Wextra -Werror -std=c++17

all:	$(NAME) $(NAME_GEN)

$(NAME):	$(MAIN_OBJS)
	$(CC) $(MAIN_OBJS) -o $(NAME)

$(NAME_GEN):	$(GEN_OBJS)
	$(CC) $(GEN_OBJS) -o $(NAME_GEN)

clean:
	$(RM) $(MAIN_OBJS) $(GEN_OBJS)

fclean: clean
	$(RM) $(NAME) $(NAME_GEN)

re: fclean all

.PHONY: all clean fclean re

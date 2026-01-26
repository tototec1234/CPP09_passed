NAME =   PmergeMe

CXX = c++
CXXFLAGS = -Wall -Wextra -Werror -std=c++98 -pedantic -MMD -MP -Iincludes

SRCDIR = srcs
OBJDIR = objs
INCDIR = includes

SRCS = $(SRCDIR)/main.cpp \
	$(SRCDIR)/PmergeMe.cpp

OBJS = $(SRCS:$(SRCDIR)/%.cpp=$(OBJDIR)/%.o)
DEPS = $(SRCS:$(SRCDIR)/%.cpp=$(OBJDIR)/%.d)

all: $(NAME)

$(NAME): $(OBJS)
	$(CXX) $(CXXFLAGS) $(OBJS) -o $(NAME)

$(OBJDIR)/%.o: $(SRCDIR)/%.cpp | $(OBJDIR)
	$(CXX) $(CXXFLAGS) -c $< -o $@

$(OBJDIR):
	mkdir -p $(OBJDIR)

-include $(DEPS)

clean:
	rm -rf $(OBJDIR)

fclean: clean
	rm -f $(NAME)

re: fclean all

test: re
	@echo "Running tests..."
	./$(NAME)
	$(MAKE) fclean

.PHONY: all clean fclean re test

# static_cast: コンパイル時に型変換可能かチェックするぞ。実行時に型変換するぞ。
# dynamic_cast: 実行時に型変換可能かチェックするぞ。実行時に型変換するぞ。
# const_cast: 実行時const修飾子の変更（型変換チェックなんてしない）
# reinterpret_cast: 実行時バイナリレベルでの再解釈（型変換チェックなんてしない）
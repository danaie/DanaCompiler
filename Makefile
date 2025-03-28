all: lexer/lexer.cpp lexer/lexer

lexer/lexer.cpp: lexer/lexer.l
	flex -s -o lexer/lexer.cpp lexer/lexer.l

lexer/lexer: lexer/lexer.cpp
	c++ -std=c++11 -o lexer/lexer lexer/lexer.cpp

clean:
	rm -f lexer/lexer lexer/lexer.cpp


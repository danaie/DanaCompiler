.PHONY: clean distclean default

CXX=c++
CXXFLAGS=-Wall -std=c++11

default: dana

debug: CXXFLAGS += -DDEBUG -g
debug: dana

lexer.cpp: lexer.l
	flex -s -o lexer.cpp lexer.l

lexer.o: lexer.cpp lexer.hpp parser.hpp ast.hpp symbol.hpp

parser.hpp parser.cpp: parser.y
	bison -dv -o parser.cpp parser.y

parser.o: parser.cpp lexer.hpp ast.hpp symbol.hpp

dana: lexer.o parser.o
	$(CXX) $(CXXFLAGS) -o dana lexer.o parser.o

clean:
	$(RM) lexer.cpp parser.cpp parser.hpp parser.output *.o

distclean: clean
	$(RM) dana

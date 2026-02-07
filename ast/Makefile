.PHONY: clean distclean default

CXX=c++
CXXFLAGS=-Wall -std=c++11 -D_GLIBCXX_USE_CXX11_ABI=0


default: dana

debug: CXXFLAGS += -DDEBUG -g
debug: dana

lexer.cpp: lexer.l
	flex -s -o lexer.cpp lexer.l

parser.hpp parser.cpp: parser.y
	bison -dv -o parser.cpp parser.y

lexer.o: lexer.cpp lexer.hpp parser.hpp ast.hpp symbol.hpp errors.hpp

parser.o: parser.cpp lexer.hpp ast.hpp symbol.hpp errors.hpp

errors.o: errors.cpp errors.hpp

dana: lexer.o parser.o errors.o
	$(CXX) $(CXXFLAGS) -o dana lexer.o parser.o errors.o

clean:
	$(RM) lexer.cpp parser.cpp parser.hpp parser.output *.o

distclean: clean
	$(RM) dana

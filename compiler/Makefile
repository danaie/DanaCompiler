.PHONY: clean distclean default

CXX=clang
CXXFLAGS=-Wall `llvm-config-18 --cxxflags` 
LDFLAGS=`llvm-config-18 --ldflags --system-libs --libs all` -lstdc++

default: dana

debug: CXXFLAGS += -DDEBUG -g
debug: dana

lexer.cpp: lexer.l
	flex -s -o lexer.cpp lexer.l

parser.hpp parser.cpp: parser.y
	bison -dv -o parser.cpp parser.y

%.o: %.cpp
	$(CXX) $(CXXFLAGS) -c $<

lexer.o: lexer.cpp lexer.hpp parser.hpp ast.hpp symbol.hpp errors.hpp

parser.o: parser.cpp lexer.hpp ast.hpp symbol.hpp errors.hpp

errors.o: errors.cpp errors.hpp

ast.o: ast.cpp ast.hpp

dana: lexer.o parser.o errors.o ast.o
	$(CXX) $(CXXFLAGS) -o $@ $^ $(LDFLAGS)

clean:
	$(RM) lexer.cpp parser.cpp parser.hpp parser.output *.o

distclean: clean
	$(RM) dana

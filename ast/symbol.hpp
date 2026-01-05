#ifndef __SYMBOL__HPP__
#define __SYMBOL__HPP__

#include <string>
#include <vector>
#include <map>


// ΘΕΛΟΥΜΕ ΚΑΤΙ ΝΑ ΚΡΑΤΑΕΙ ΠΑΡΑΜΕΤΡΟΥΣ ΣΥΝΑΡΤΗΣΕΩΝ


enum SymbolType {
    TYPE_INT,
    TYPE_BYTE,
    TYPE_BOOL,
    TYPE_INT_ARRAY,
    TYPE_BYTE_ARRAY,
    TYPE_VOID,
    TYPE_LOOP,
    TYPE_UNDEFINED
};

struct SymbolEntry {
    SymbolType sType;
    SymbolEntry() {}
    SymbolEntry(SymbolType st) : sType(st) {}
};

class Scope {
public:
    Scope() {}
    SymbolEntry * lookup(std::string var) {}
    void insert(std::string var, SymbolType st) {}
private:
    std::map<std::string, SymbolEntry> locals;
};

class SymbolTable {
public:
    SymbolEntry * lookup(std::string var) {}
    void insert(std::string var, SymbolType st) {}
    void openScope() {}
    void closeScope() {}
    bool isInsideLoop() {}
    SymbolType getCurrentFuncRetType () {}

private:
    std::vector<Scope> scopes;    
};

extern SymbolTable st;
#endif
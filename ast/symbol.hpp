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
    TYPE_FUNC,
    TYPE_UNDEFINED
};

struct SymbolEntry {
    SymbolType sType, retType;
    std::vector<SymbolType> paramTypes;
    SymbolEntry() {}

    SymbolEntry(SymbolType st) : sType(st) {}
    // ONLY FOR TYPE_FUNC
    SymbolEntry(SymbolType st, std::vector<SymbolType> p, SymbolType r) : sType(st) {  
        paramTypes = p; 
        retType = r;
    }
    // ONLY FOR TYPE_VOID
    SymbolEntry(SymbolType st, std::vector<SymbolType> p) : sType(st) {  
        paramTypes = p; 
    }
};

class Scope {
public:
    Scope() {}
    SymbolEntry * lookup(std::string var) {}
    void insert(std::string var, SymbolEntry se) {}
private:
    std::map<std::string, SymbolEntry> locals;
};

class SymbolTable {
public:
    SymbolEntry * lookup(std::string var) {}
    void insert(std::string var, SymbolEntry se) {}
    void openScope() {}
    void closeScope() {}
    bool isInsideLoop() {}
    SymbolType getCurrentFuncRetType () {}

private:
    std::vector<Scope> scopes;    
};

extern SymbolTable st;
#endif
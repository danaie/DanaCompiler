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
    bool hasATypeLoop() {}
    SymbolEntry * lookup(std::string var) {
        if(locals.find(var) == locals.end()) return nullptr;
        return &(locals[var]);
    }
    void insert(std::string var, SymbolEntry se) {
        // We assume that a func and a var can not have the same name
        // Also assume no overloaded functions
        if (locals.find(var) == locals.end())
            yyerror("Duplicate variable name");
        locals[var] = se;
    }
private:
    std::map<std::string, SymbolEntry> locals;
};

class SymbolTable {
public:
    SymbolEntry * lookup(std::string var) {
        for (auto i = scopes.rbegin(); i != scopes.rend(); i++) {
            SymbolEntry *e = i->lookup(var);
            if (e) return e;
        }
        yyerror("Varable not found");
    }
    void insert(std::string var, SymbolEntry se) {
        scopes.back().insert(var,se);
    }
    void openScope() {
        scopes.push_back(Scope());
    }
    void closeScope() {
        scopes.pop_back();
    }
    bool isInsideLoop() {
        // for (auto i = scopes.rbegin(); i != scopes.rend(); i++) {
        //     SymbolEntry *e = i->lookup(var);
        //     if (e) return e;
        // }
    }
    SymbolType getCurrentFuncRetType () {}

private:
    std::vector<Scope> scopes;    
};

extern SymbolTable st;
#endif
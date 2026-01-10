#ifndef __SYMBOL__HPP__
#define __SYMBOL__HPP__

#include <string>
#include <vector>
#include <map>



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

enum ScopeType {
    SCOPE_LOOP,
    SCOPE_FUNCTION,
    SCOPE_BLOCK    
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
    Scope(ScopeType st): type(st){}
    SymbolEntry * lookup(std::string var) {
        if(locals.find(var) == locals.end()) return nullptr;
        return &(locals[var]);
    }
    void insert(std::string var, SymbolEntry se) {
        // We assume that a func and a var can not have the same name
        // Also assume no overloaded functions
        if (locals.find(var) != locals.end())
            yyerror("Duplicate variable name");
        locals[var] = se;
    }
    ScopeType getType() {
        return type;
    }
    SymbolType getRetType() {
        return retType;
    }
    void setRetType(SymbolType st) {
        retType = st;
    }
private:
    std::map<std::string, SymbolEntry> locals;
    ScopeType type;
    SymbolType retType = TYPE_VOID;
};

class SymbolTable {
public:
    SymbolEntry * lookup(std::string var) {
        for (auto i = scopes.rbegin(); i != scopes.rend(); i++) {
            SymbolEntry *e = i->lookup(var);
            if (e) return e;
        }
        yyerror("Varable not found");
        return nullptr; // it will never reach
    }
    void insert(std::string var, SymbolEntry se) {
        scopes.back().insert(var,se);
    }
    void openScope(ScopeType st = SCOPE_BLOCK) {
        scopes.push_back(Scope(st));
    }
    void closeScope() {
        scopes.pop_back();
    }
    bool isInsideLoop() {
        for (auto i = scopes.rbegin(); i != scopes.rend(); i++) {
            if (i->getType() == SCOPE_LOOP) return true;
        }
        return false;
    }
    SymbolType getCurrentFuncRetType () {
        for (auto i = scopes.rbegin(); i != scopes.rend(); i++) {
            if (i->getType() == SCOPE_FUNCTION) return i->getRetType();
        }
        yyerror("Return outside of function");
        return TYPE_BOOL; // it will never reach
    }
    void setRetTypeOfScope(SymbolType st) {
        scopes.back().setRetType(st);
    }

private:
    std::vector<Scope> scopes;    
};

extern SymbolTable st;
#endif
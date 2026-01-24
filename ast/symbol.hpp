#ifndef __SYMBOL__HPP__
#define __SYMBOL__HPP__

#include <string>
#include <vector>
#include <map>
#include <utility>
#include <iostream>
#include "location.hpp"
#include "lexer.hpp"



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

// enum ScopeType {
//     SCOPE_LOOP,
//     SCOPE_FUNCTION,
//     SCOPE_BLOCK    
// };

inline const char* debugTypeStr(SymbolType t) {
    switch(t) {
        case TYPE_INT: return "INT";
        case TYPE_BYTE: return "BYTE";
        case TYPE_BOOL: return "BOOL";
        case TYPE_INT_ARRAY: return "INT_ARRAY";
        case TYPE_BYTE_ARRAY: return "BYTE_ARRAY";
        case TYPE_VOID: return "VOID";
        case TYPE_LOOP: return "LOOP";
        case TYPE_FUNC: return "FUNC";
        case TYPE_UNDEFINED: return "UNDEFINED";
        default: return "UNKNOWN";
    }
}

// inline const char* debugScopeStr(ScopeType t) {
//     switch(t) {
//         case SCOPE_LOOP: return "LOOP";
//         case SCOPE_FUNCTION: return "FUNCTION";
//         case SCOPE_BLOCK: return "BLOCK";
//         default: return "UNKNOWN";
//     }
// }

struct SymbolEntry {
    // Location loc;
    SymbolType sType; //, retType;
    // std::vector<SymbolType> paramTypes;

    // holds array dims
    // int N[][20][50] -> Symbol type = TYPE_INT, arrayDims = [-1, 20, 50]
    std::vector<int> ArrayDims;

    SymbolEntry() {
        std::cout << "[DEBUG] SymbolEntry: Default Constructor called." << std::endl;
    }
    SymbolEntry( SymbolType st) :  sType(st) {
        std::cout << "[DEBUG] SymbolEntry: Created basic entry of type " << debugTypeStr(st) << std::endl;
    }
    // ONLY FOR TYPE_FUNC
    // SymbolEntry( SymbolType st, std::vector<SymbolType> p, SymbolType r=TYPE_VOID) : sType(st) {  
    //     paramTypes = p; 
    //     retType = r;
    //     std::cout << "[DEBUG] SymbolEntry: Created FUNC returning " << debugTypeStr(r) 
    //               << " with " << p.size() << " params." << std::endl;
    // }

    // ARRAY TYPE 
    // needs sympol type + arrays vector
    SymbolEntry(SymbolType st, std::vector<int> c) :  sType(st) {  
        ArrayDims = c; 
        std::cout << "[DEBUG] SymbolEntry: Created VOID/Complex entry with " << c.size() << " params." << std::endl;
    }

};

class Scope {
public:
    Scope() {
    std::cout << "[DEBUG] Scope: Constructor called for type " << std::endl;
    }
    SymbolEntry * lookup(std::string var) {
        std::cout << "[DEBUG] Scope: Looking up '" << var << "' in current scope... ";
        if(locals.find(var) == locals.end()) {
            std::cout << "Not found." << std::endl;
            return nullptr;
        }
        std::cout << "Found." << std::endl;
        return &(locals[var]);
    }
    void insert(std::string var, SymbolEntry se) {
        std::cout << "[DEBUG] Scope: Attempting to insert '" << var << "' (Type: " << debugTypeStr(se.sType) << ")... ";
        // We assume that a func and a var can not have the same name
        // Also assume no overloaded functions
        if (locals.find(var) != locals.end()) {
            std::cout << "FAILED. Duplicate variable name." << var << std::endl;
            yyerror((std::string("Duplicate variable name") + var + "\n").c_str());
        }
        locals[var] = se;
        std::cout << "Success." << std::endl;
    }
    // SymbolType getRetType() {
    //     return retType;
    // }
    // void setRetType(SymbolType st) {
    //     std::cout << "[DEBUG] Scope: Setting return type to " << debugTypeStr(st) << std::endl;
    //     retType = st;
    // }
private:
    std::map<std::string, SymbolEntry> locals;
    // SymbolType retType = TYPE_VOID;
};

class OpenLoops {
public:
    void openLooop(std::string s ) { loops.push_back(s); }
    bool lookup(std::string s) { 
        if (s == "") {
            if (!loops.empty()) return true;
        }
        else {
            for (auto it = loops.rbegin(); it != loops.rend(); ++it) {
                if (*it == s)
                    return true;
            }
        }
        return false;
    }
    void closeLoop() { loops.pop_back(); }
    bool empty() {return loops.empty();}
private:
    std::vector<std::string> loops;
};

struct Func {
    Func () {}
    Func(std::string s, SymbolType ret) : name(s), retType(ret), paramTypes() {}
    Func(std::string s, SymbolType ret, std::vector<SymbolType> p) : name(s), retType(ret), paramTypes(p) {}
    std::string name;
    SymbolType retType;
    std::vector<SymbolType> paramTypes;
};

class OpenFuncs {
public:
    OpenFuncs() {
        funcs.push_back(Func(std::string("writeInteger"),TYPE_VOID,{TYPE_INT}));
        funcs.push_back(Func(std::string("writeByte"),TYPE_VOID, {TYPE_BYTE}));
        funcs.push_back(Func(std::string("writeChar"),TYPE_VOID, {TYPE_BYTE}));
        funcs.push_back(Func(std::string("writeString"),TYPE_VOID, {TYPE_BYTE_ARRAY}));
        funcs.push_back(Func(std::string("readInteger"),TYPE_VOID, {TYPE_INT}));
        funcs.push_back(Func(std::string("readByte"),TYPE_INT));
        funcs.push_back(Func(std::string("readChar"),TYPE_BYTE));
        funcs.push_back(Func(std::string("readString"),TYPE_VOID, {TYPE_INT,TYPE_BYTE_ARRAY}));
        funcs.push_back(Func(std::string("extend"),TYPE_INT, {TYPE_BYTE}));
        funcs.push_back(Func(std::string("shrink"),TYPE_BYTE, {TYPE_INT}));
        funcs.push_back(Func(std::string("strlen"),TYPE_INT, {TYPE_BYTE_ARRAY}));
        funcs.push_back(Func(std::string("strcmp"),TYPE_INT, {TYPE_BYTE_ARRAY, TYPE_BYTE_ARRAY}));
        funcs.push_back(Func(std::string("strcpy"),TYPE_VOID, {TYPE_BYTE_ARRAY, TYPE_BYTE_ARRAY}));
        funcs.push_back(Func(std::string("strcat"),TYPE_VOID, {TYPE_BYTE_ARRAY, TYPE_BYTE_ARRAY}));

    }
    void openFunc(std::string name, SymbolType ret) { funcs.push_back(Func(name,ret)); }
    void openFunc(std::string name,  std::vector<SymbolType> p, SymbolType ret) { funcs.push_back(Func(name,ret,p)); }
    SymbolType retType() {return funcs.back().retType; }
    int lookup(std::string name, std::vector<SymbolType> p ) {
        for (auto it = funcs.rbegin(); it != funcs.rend(); it++) {
            if (it->name == name ) {
                if (it->paramTypes == p)
                    return 0;
                else 
                    return -1; // parametre mismatch
            }
        }
        return -2; // undefinded func
    }
    bool lookup(std::string name ) {
        for (auto it = funcs.rbegin(); it != funcs.rend(); it++) {
            if (it->name == name) {
                return true;
            }
        }
        return false;
    }
private:
    std::vector<Func> funcs;
};

class SymbolTable {
public:
    SymbolEntry * lookup(std::string var) {
        std::cout << "[DEBUG] SymbolTable: lookup('" << var << "') starting across " << scopes.size() << " scopes." << std::endl;
        for (auto i = scopes.rbegin(); i != scopes.rend(); i++) {
            SymbolEntry *e = i->lookup(var);
            if (e != nullptr) {
                std::cout << "[DEBUG] SymbolTable: Found '" << var << "'." << std::endl;
                return e;
            }
        }
        std::cout << "[DEBUG] SymbolTable: '" << var << "' not found anywhere. Raising Error." << std::endl;
        // yyerror((std::string("Variable ") + var + " not found\n").c_str());
        return nullptr; // var not found
    }
    void insert(std::string var, SymbolEntry se) {
        if (scopes.empty()) {
            std::cout << "[DEBUG] SymbolTable Error: Attempted insert with no open scopes!" << std::endl;
            return;
        }
        std::cout << "[DEBUG] SymbolTable: insert('" << var << "') requested." << std::endl;
        scopes.back().insert(var,se);
    }

    void insert1ScopeUp (std::string var, SymbolEntry se) {
        if (scopes.size() < 2) {
            std::cout << "[DEBUG] SymbolTable Error: Attempted insert1ScopeUp with not enouhgh open scopes!" << std::endl;
            return;
        }
        std::cout << "[DEBUG] SymbolTable: insert1ScopeUp('" << var << "') requested." << std::endl;
        scopes[scopes.size()-2].insert(var,se);
        // scopes.back().insert(var,se);
    }

    void openScope() {
        std::cout << "[DEBUG][*OPENSCOPE*] SymbolTable: openScope(). New Depth: " << (scopes.size() + 1) << std::endl;
        scopes.push_back(Scope());
    }
    void closeScope() {
        std::cout << "[DEBUG][*CLOSESCOPE*] SymbolTable: closeScope(). Remaining Depth: " << (scopes.size() - 1) << std::endl;
        scopes.pop_back();
    }
    bool isInsideLoop() {
        std::cout << "[DEBUG] SymbolTable: Checking isInsideLoop..." << std::endl;
        if (!loops.empty()) {
            std::cout << "[DEBUG] SymbolTable: Inside Loop = TRUE" << std::endl;
            return true;
        }
        std::cout << "[DEBUG] SymbolTable: Inside Loop = FALSE" << std::endl;
        return false;
    }
    void openLoop(std::string name) { 
        std::cout << "[DEBUG][*OpenLoop*] SymbolTable: openLoop(" << name << ")"  << std::endl;
        loops.openLooop(name); 
    }
    void closeLoop() { 
        std::cout << "[DEBUG][*CloseLoop*] SymbolTable: closeLoop()" << std::endl;
        loops.closeLoop(); 
    }
    bool lookupLoop(std::string name) { 
        std::cout << "[DEBUG] SymbolTable: Checking lookupLoop with name "<< name << std::endl;
        bool ret = loops.lookup(name);
        ret ? std::cout << "[DEBUG] SymbolTable: lookup Loop = TRUE" << std::endl :
            std::cout << "[DEBUG] SymbolTable: lookup Loop = FALSE" << std::endl;
        return ret;

    }
    void openFunc(std::string name, SymbolType ret = TYPE_VOID) {
        std::cout << "[DEBUG][*OpenFunc*] SymbolTable: openFunc(" << name << ")"  << std::endl;
        funcs.openFunc(name,ret);
    }
    void openFunc(std::string name, std::vector<SymbolType> p, SymbolType ret = TYPE_VOID) {
        std::cout << "[DEBUG][*OpenFunc*] SymbolTable: openFunc(" << name << ")"  << std::endl;
        funcs.openFunc(name,p,ret);
    }
    SymbolType getCurrentFuncRetType () {
        std::cout << "[DEBUG] SymbolTable: Getting CurrentFuncRetType..." << std::endl;
        return funcs.retType();
    }
    int lookupFunc(std::string name, std::vector<SymbolType> p) { 
        std::cout << "[DEBUG] SymbolTable: Function " << name << " Lookup" << std::endl;
        return funcs.lookup(name,p);
    }
    int lookupFunc(std::string name) { 
        std::cout << "[DEBUG] SymbolTable: Function " << name << " Lookup" << std::endl;
        return funcs.lookup(name);
    }
private:
    std::vector<Scope> scopes;
    OpenLoops loops;   
    OpenFuncs funcs;
};

extern SymbolTable st;
#endif
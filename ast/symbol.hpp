#ifndef __SYMBOL__HPP__
#define __SYMBOL__HPP__

#include <string>
#include <vector>
#include <map>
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
    TYPE_LITERAL,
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
    SymbolType sType, retType;
    std::vector<SymbolType> paramTypes;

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
    SymbolEntry( SymbolType st, std::vector<SymbolType> p, SymbolType r) : sType(st) {  
        paramTypes = p; 
        retType = r;
        std::cout << "[DEBUG] SymbolEntry: Created FUNC returning " << debugTypeStr(r) 
                  << " with " << p.size() << " params." << std::endl;
    }
    // ONLY FOR TYPE_VOID
    SymbolEntry(SymbolType st, std::vector<SymbolType> p) :  sType(st) {  
        paramTypes = p; 
        std::cout << "[DEBUG] SymbolEntry: Created VOID/Complex entry with " << p.size() << " params." << std::endl;
    }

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
            yyerror((std::string("Duuplicate variable name") + var + "\n").c_str());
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
        if (s == "" && loops.empty())  return false;
        for (auto it = loops.rbegin(); it != loops.rend(); ++it) {
            if (*it == s)
                return true;
        }
        return false;
    }
    bool closeLoop(std::string s) {
        if (s == "") {
            loops.pop_back();
            return true;
        }
        else {
            auto rit = helplookup(s);
            if (rit == loops.rend()) return false;
            auto it = (rit + 1).base() - 1;
            loops.erase(it, loops.end());
        }

        return true;
    }
    bool empty() {return loops.empty();}
private:
    std::vector<std::string> loops;
    std::vector<std::string>::reverse_iterator helplookup(std::string s) { 
        for (auto it = loops.rbegin(); it != loops.rend(); ++it) {
            if (*it == s)
                return it;
        }
        return loops.rend();
    }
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
    bool isInsideLoop(std::string name) {
        std::cout << "[DEBUG] SymbolTable: Checking isInsideLoop..." << std::endl;
        if (!loops.empty()) {
            if (!loops.lookup(name)) {
                std::cout << "[DEBUG] SymbolTable: Inside Loop = FALSE" << std::endl;
                return false;
            }
            std::cout << "[DEBUG] SymbolTable: Inside Loop = TRUE" << std::endl;
            return true;
        }
        std::cout << "[DEBUG] SymbolTable: Inside Loop = FALSE" << std::endl;
        return false;
    }
    void openLoop(std::string name) { loops.openLooop(name); }
    bool closeLoop(std::string name) { return loops.closeLoop(name); }
    bool skipLoop(std::string name) { return loops.lookup(name); }
    SymbolType getCurrentFuncRetType () {
        // FIX ME !!!!!!!!!!

        // std::cout << "[DEBUG] SymbolTable: Getting CurrentFuncRetType..." << std::endl;
        // for (auto i = scopes.rbegin(); i != scopes.rend(); i++) {
        //     if (i->getType() == SCOPE_FUNCTION) {
        //         //return i->getRetType();
        //         SymbolType t = i->getRetType();
        //         std::cout << "[DEBUG] SymbolTable: Found Function Scope. RetType: " << debugTypeStr(t) << std::endl;
        //         return t;
        //     }
                
        // }
        // std::cout << "[DEBUG] SymbolTable: Return outside function! Raising Error." << std::endl;
        // // yyerror("Return outside of function");
        // return TYPE_UNDEFINED; // it will never reach
    }
    void setRetTypeOfScope(SymbolType st) {
        // FIX ME !!!!!!!!!!!!!!

        // //scopes.back().setRetType(st);
        // if (scopes.empty()) return;
        // std::cout << "[DEBUG] SymbolTable: setRetTypeOfScope(" << debugTypeStr(st) << ")" << std::endl;
        // scopes.back().setRetType(st);
    }

private:
    std::vector<Scope> scopes;
    OpenLoops loops;   
};

extern SymbolTable st;
#endif
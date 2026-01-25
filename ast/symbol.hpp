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

inline std::string printVector(std::vector<SymbolType> v) {
    std::string ret = "(";
    if (!v.empty()) {
        for (auto t : v) {
            ret = ret + debugTypeStr(t) + ",";
        }
        ret.pop_back();
    }
    ret += ")";
    return ret;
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
    void initSTL() {
        locals["writeInteger"] = TYPE_FUNC;  
        locals["writeByte"] = TYPE_FUNC;  
        locals["writeChar"] = TYPE_FUNC; 
        locals["writeString"] = TYPE_FUNC; 
        locals["readInteger"] = TYPE_FUNC;  
        locals["readByte"] = TYPE_FUNC;  
        locals["readChar"] = TYPE_FUNC;  
        locals["readString"] = TYPE_FUNC;
        locals["extend"] = TYPE_FUNC; 
        locals["shrink"] = TYPE_FUNC;  
        locals["strlen"] = TYPE_FUNC; 
        locals["strcmp"] = TYPE_FUNC;  
        locals["strcpy"] = TYPE_FUNC;  
        locals["strcat"] = TYPE_FUNC;  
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
    Func(SymbolType ret) : retType(ret), paramTypes() {}
    Func(SymbolType ret, std::vector<SymbolType> p) : retType(ret), paramTypes(p) {}
    SymbolType retType;
    std::vector<SymbolType> paramTypes;
};

class OpenFuncs {
public:
    OpenFuncs() {
        funcs["writeInteger"] = Func(TYPE_VOID,{TYPE_INT});
        funcs["writeByte"] = Func(TYPE_VOID, {TYPE_BYTE});
        funcs["writeChar"] = Func(TYPE_VOID, {TYPE_BYTE});
        funcs["writeString"] = Func(TYPE_VOID, {TYPE_BYTE_ARRAY});
        funcs["readInteger"] = Func(TYPE_INT);
        funcs["readByte"] = Func(TYPE_INT);
        funcs["readChar"] = Func(TYPE_BYTE);
        funcs["readString"] = Func(TYPE_VOID, {TYPE_INT,TYPE_BYTE_ARRAY});
        funcs["extend"] = Func(TYPE_INT, {TYPE_BYTE});
        funcs["shrink"] = Func(TYPE_BYTE, {TYPE_INT});
        funcs["strlen"] = Func(TYPE_INT, {TYPE_BYTE_ARRAY});
        funcs["strcmp"] = Func(TYPE_INT, {TYPE_BYTE_ARRAY, TYPE_BYTE_ARRAY});
        funcs["strcpy"] = Func(TYPE_VOID, {TYPE_BYTE_ARRAY, TYPE_BYTE_ARRAY});
        funcs["strcat"] = Func(TYPE_VOID, {TYPE_BYTE_ARRAY, TYPE_BYTE_ARRAY});

    }
    void openFunc(std::string name, SymbolType ret) { 
        funcs[name] = Func(ret);
        last_added.push_back(name);
    }
    void openFunc(std::string name,  std::vector<SymbolType> p, SymbolType ret) { 
        funcs[name] = Func(ret,p); 
        last_added.push_back(name);
    }
    bool closeFunc() {
        std::cout << "[DEBUG] End of func " << last_added.back() << std::endl;
        bool ret = retUsed;
        if (retType() == TYPE_VOID) ret = true;
        last_added.pop_back();
        retUsed = false;
        return ret;
    }
    SymbolType retType() {
        if (last_added.empty()) return TYPE_UNDEFINED;
        SymbolType ret = funcs[last_added.back()].retType;
        retUsed = true;
        return ret;
    }
    bool paramcheck(std::string name, std::vector<SymbolType> p) {
        return funcs[name].paramTypes == p;
    }
    std::vector<SymbolType> getParams(std::string name) {
        return funcs[name].paramTypes;
    }
private:
    std::map<std::string,Func> funcs;
    std::vector<std::string> last_added;
    bool retUsed = false;
};

class SymbolTable {
public:
    SymbolTable() : scopes(), loops(), funcs(){
        Scope init;
        init.initSTL();
        scopes.push_back(init);
    }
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

    // void insert1ScopeUp (std::string var, SymbolEntry se) {
    //     if (scopes.size() < 2) {
    //         std::cout << "[DEBUG] SymbolTable Error: Attempted insert1ScopeUp with not enouhgh open scopes!" << std::endl;
    //         return;
    //     }
    //     std::cout << "[DEBUG] SymbolTable: insert1ScopeUp('" << var << "') requested." << std::endl;
    //     scopes[scopes.size()-2].insert(var,se);
    //     // scopes.back().insert(var,se);
    // }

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
        std::cout << "[DEBUG][*OpenFunc*] SymbolTable: openFunc(" << name << ") with return type " << debugTypeStr(ret)  << std::endl;
        funcs.openFunc(name,ret);
    }
    void openFunc(std::string name, std::vector<SymbolType> p, SymbolType ret = TYPE_VOID) {
        std::cout << "[DEBUG][*OpenFunc*] SymbolTable: openFunc(" << name << ") with return type " << debugTypeStr(ret) 
                << " and parametres " << printVector(p) << std::endl;
        funcs.openFunc(name,p,ret);
    }
    bool closeFunc() { return funcs.closeFunc(); }
    SymbolType getCurrentFuncRetType () {
        std::cout << "[DEBUG] SymbolTable: Getting CurrentFuncRetType..." << std::endl;
        return funcs.retType();
    }
    bool paramMatch(std::string name, std::vector<SymbolType> p) {
        std::cout << "[DEBUG] SymbolTable: Checking if parametres match ..." << std::endl;
        return funcs.paramcheck(name, p);
    }
    std::vector<SymbolType> getParams(std::string name) {
        return funcs.getParams(name);
    }
private:
    std::vector<Scope> scopes;
    OpenLoops loops;   
    OpenFuncs funcs;
};

extern SymbolTable st;
#endif
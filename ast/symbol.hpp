#ifndef __SYMBOL__HPP__
#define __SYMBOL__HPP__

#include <string>
#include <vector>
#include <map>
#include <utility>
#include <iostream>
#include "location.hpp"
#include "lexer.hpp"



enum BSymbolType {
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

struct SymbolType {
    BSymbolType st;
    int dim;
    SymbolType() {}
    SymbolType(BSymbolType type, int d=0) : st(type), dim(d) {}
};

inline bool operator==(SymbolType left, SymbolType right) {
    return (left.st == right.st && left.dim == right.dim);
}
inline bool operator!=(SymbolType left, SymbolType right) {
    return (left.st != right.st || left.dim != right.dim);
}


inline std::string debugTypeStr(SymbolType t) {
    std::string ret;
    switch(t.st) {
        case TYPE_INT: ret = "INT"; break;
        case TYPE_BYTE: ret = "BYTE"; break;
        case TYPE_BOOL: ret = "BOOL"; break;
        case TYPE_INT_ARRAY: ret = "INT_ARRAY"; break;
        case TYPE_BYTE_ARRAY: ret = "BYTE_ARRAY"; break;
        case TYPE_VOID: ret = "VOID"; break;
        case TYPE_LOOP: ret = "LOOP"; break;
        case TYPE_FUNC: ret = "FUNC"; break;
        default : ret = "UNDEFINED";
        // default: ret = "UNKNOWN";
    }
    ret = ret + " with " + std::to_string(t.dim) + " dimentions";
    return ret;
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

struct SymbolEntry {
    SymbolType sType; 
    SymbolEntry() {}
    SymbolEntry(SymbolType st) :  sType(st) {  
        std::cout << "[DEBUG] SymbolEntry: Created entry of type " << debugTypeStr(st) << std::endl;
    }
};

class Scope {
public:
    Scope() {
    std::cout << "[DEBUG] Scope: Constructor called for type " << std::endl;
    }
    void initSTL() {
        locals["writeInteger"] = SymbolType(TYPE_FUNC);  
        locals["writeByte"] = SymbolType(TYPE_FUNC);  
        locals["writeChar"] = SymbolType(TYPE_FUNC); 
        locals["writeString"] = SymbolType(TYPE_FUNC); 
        locals["readInteger"] = SymbolType(TYPE_FUNC);  
        locals["readByte"] = SymbolType(TYPE_FUNC);  
        locals["readChar"] = SymbolType(TYPE_FUNC);  
        locals["readString"] = SymbolType(TYPE_FUNC);
        locals["extend"] = SymbolType(TYPE_FUNC); 
        locals["shrink"] = SymbolType(TYPE_FUNC);  
        locals["strlen"] = SymbolType(TYPE_FUNC); 
        locals["strcmp"] = SymbolType(TYPE_FUNC);  
        locals["strcpy"] = SymbolType(TYPE_FUNC);  
        locals["strcat"] = SymbolType(TYPE_FUNC);  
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
private:
    std::map<std::string, SymbolEntry> locals;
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
        funcs["writeInteger"] = Func(SymbolType(TYPE_VOID),{SymbolType(TYPE_INT)});
        funcs["writeByte"] = Func(SymbolType(TYPE_VOID), {SymbolType(TYPE_BYTE)});
        funcs["writeChar"] = Func(SymbolType(TYPE_VOID), {SymbolType(TYPE_BYTE)});
        funcs["writeString"] = Func(SymbolType(TYPE_VOID), {SymbolType(TYPE_BYTE, 1)});
        funcs["readInteger"] = Func(SymbolType(TYPE_INT));
        funcs["readByte"] = Func(SymbolType(TYPE_INT));
        funcs["readChar"] = Func(SymbolType(TYPE_BYTE));
        funcs["readString"] = Func(SymbolType(TYPE_VOID), {SymbolType(TYPE_INT),SymbolType(TYPE_BYTE, 1)});
        funcs["extend"] = Func(SymbolType(TYPE_INT), {SymbolType(TYPE_BYTE)});
        funcs["shrink"] = Func(SymbolType(TYPE_BYTE), {SymbolType(TYPE_INT)});
        funcs["strlen"] = Func(SymbolType(TYPE_INT), {SymbolType(TYPE_BYTE, 1)});
        funcs["strcmp"] = Func(SymbolType(TYPE_INT), {SymbolType(TYPE_BYTE, 1), SymbolType(TYPE_BYTE, 1)});
        funcs["strcpy"] = Func(SymbolType(TYPE_VOID), {SymbolType(TYPE_BYTE, 1), SymbolType(TYPE_BYTE, 1)});
        funcs["strcat"] = Func(SymbolType(TYPE_VOID), {SymbolType(TYPE_BYTE, 1), SymbolType(TYPE_BYTE, 1)});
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
        if (retType().st == TYPE_VOID) ret = true;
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
#ifndef __SYMBOL__HPP__
#define __SYMBOL__HPP__

#include <string>
#include <vector>
#include <map>
#include <utility>
#include <iostream>
#include "location.hpp"
#include "lexer.hpp"

#include <llvm/IR/Value.h>

#ifdef DEBUG
    #define DEBUG_LOG(x) std::cout << "[DEBUG] " << x << std::endl
#else
    #define DEBUG_LOG(x)
#endif

enum BSymbolType {
    TYPE_INT,
    TYPE_BYTE,
    TYPE_INT_ARRAY,
    TYPE_BYTE_ARRAY,
    TYPE_BOOL,
    TYPE_VOID,
    TYPE_LOOP,
    TYPE_FUNC,
    TYPE_UNDEFINED
};

// IF DIM = -1 AND BST = BYTE THEN IT'S BOOL!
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

inline bool checkBYTEisBOOL(SymbolType left, SymbolType right) {
    if (left.st == TYPE_BYTE && left.dim == -1) {
        return (right.st == TYPE_BYTE);
    }
    if (right.st == TYPE_BYTE && right.dim == -1) {
        return (left.st == TYPE_BYTE);
    }
    return false;
}

inline std::ostream& operator<<(std::ostream &out, SymbolType t) {
    // if (t.st == TYPE_BYTE && t.dim == -1) {
    //     out << "BOOL";
    //     return out;
    // }

    switch(t.st) {
        case TYPE_INT: out << "INT"; break;
        case TYPE_BYTE: out << "BYTE"; break;
        case TYPE_INT_ARRAY: out << "INT_ARRAY"; break;
        case TYPE_BYTE_ARRAY: out << "BYTE_ARRAY"; break;
        case TYPE_BOOL: out << "BOOL"; break;
        case TYPE_VOID: out << "VOID"; break;
        case TYPE_LOOP: out << "LOOP"; break;
        case TYPE_FUNC: out << "FUNC"; break;
        default : out << "UNDEFINED"; break;
  }
  if (t.dim > 0)  out << " with " << t.dim  << " dimentions" ;
  return out;
}


inline std::ostream& operator<<(std::ostream &out, const std::vector<SymbolType>& v) {
    out << "(";
    bool first = true;
    for (const auto& t : v) {
        if (!first) out << ",";
        out << t;
        first = false;
    }
    out << ")";
    return out;
}


struct SymbolEntry {
    SymbolType sType, retType=TYPE_VOID; 

    //for codegen
    llvm::Value* llvmVal = nullptr;   

    SymbolEntry() {}
    SymbolEntry(SymbolType st) :  sType(st) {  
        DEBUG_LOG("SymbolEntry: Created entry of type " << st);
    }
    SymbolEntry(SymbolType st, SymbolType ret) :  sType(st), retType(ret) {  
        DEBUG_LOG("SymbolEntry: Created entry of type " << st);
    }
    SymbolEntry(SymbolType st, llvm::Value* val) :  sType(st), llvmVal(val) {}
    SymbolEntry(SymbolType st, SymbolType ret, llvm::Value* val) :  sType(st), retType(ret), llvmVal(val) {}
};

class Scope {
public:
    Scope() {
    DEBUG_LOG("Scope: Constructor called for type ");
    }
    void initSTL() {
        locals["writeInteger"] = SymbolEntry(TYPE_FUNC, TYPE_INT);  
        locals["writeByte"] = SymbolEntry(TYPE_FUNC, TYPE_BYTE);  
        locals["writeChar"] = SymbolEntry(TYPE_FUNC, TYPE_BYTE); 
        locals["writeString"] = SymbolEntry(TYPE_FUNC, SymbolType(TYPE_BYTE, 1)); 
        locals["readInteger"] = SymbolEntry(TYPE_FUNC, TYPE_INT);  
        locals["readByte"] = SymbolEntry(TYPE_FUNC, TYPE_BYTE);  
        locals["readChar"] = SymbolEntry(TYPE_FUNC, TYPE_BYTE);  
        locals["readString"] = SymbolEntry(TYPE_FUNC, TYPE_INT);
        locals["extend"] = SymbolEntry(TYPE_FUNC, TYPE_INT); 
        locals["shrink"] = SymbolEntry(TYPE_FUNC, TYPE_INT);  
        locals["strlen"] = SymbolEntry(TYPE_FUNC, TYPE_INT); 
        locals["strcmp"] = SymbolEntry(TYPE_FUNC, TYPE_INT);  
        locals["strcpy"] = SymbolEntry(TYPE_FUNC);  
        locals["strcat"] = SymbolEntry(TYPE_FUNC);  
    }
    SymbolEntry * lookup(std::string var) {
        // std::cout << "[DEBUG] Scope: Looking up '" << var << "' in current scope... ";
        DEBUG_LOG("Scope: Looking up '" << var << "' in current scope... ");
        if(locals.find(var) == locals.end()) {
            // std::cout << "Not found." << std::endl;
            DEBUG_LOG("Not found.");
            return nullptr;
        }
        // std::cout << "Found." << std::endl;
        DEBUG_LOG("Found.");
        return &(locals[var]);
    }
    bool insert(std::string var, SymbolEntry se) {
        // std::cout << "[DEBUG] Scope: Attempting to insert '" << var << "' (Type: " << se.sType << ")... ";
        DEBUG_LOG("Scope: Attempting to insert '" << var << "' (Type: " << se.sType << ")... ");
        // We assume that a func and a var can not have the same name
        // Also assume no overloaded functions
        if (locals.find(var) != locals.end()) {
            // std::cout << "FAILED. Duplicate variable name." << var << std::endl;
            DEBUG_LOG("FAILED. Duplicate variable name. " << var);
            return false;
        }
        locals[var] = se;
        // std::cout << "Success." << std::endl;
        DEBUG_LOG("Success.");
        return true;
    }
private:
    std::map<std::string, SymbolEntry> locals;
};

struct Loopinfo {
    std::string name;
    llvm::BasicBlock* bodyBB = nullptr;
    llvm::BasicBlock* exitBB = nullptr;
    Loopinfo(std::string n) : name(n) {}
    Loopinfo(std::string n, llvm::BasicBlock* b, llvm::BasicBlock* e) : name(n), bodyBB(b), exitBB(e) {} 
} ;

class OpenLoops {
public:
    void openLooop(Loopinfo s) { loops.push_back(s); }
    bool lookup(std::string s) { 
        if (s == "") {
            if (!loops.empty()) return true;
        }
        else {
            for (auto it = loops.rbegin(); it != loops.rend(); ++it) {
                if (it->name == s)
                    return true;
            }
        }
        return false;
    }
    llvm::BasicBlock* findBodyBB(std::string s) { 
        if (s == "") {
            if (!loops.empty()) return loops.back().bodyBB;
        }
        else {
            for (auto it = loops.rbegin(); it != loops.rend(); ++it) {
                if (it->name == s)
                    return it->bodyBB;
            }
        }
        return nullptr; //it should never reach here
    }
    llvm::BasicBlock* findExitBB(std::string s) { 
        if (s == "") {
            if (!loops.empty()) return loops.back().exitBB;
        }
        else {
            for (auto it = loops.rbegin(); it != loops.rend(); ++it) {
                if (it->name == s)
                    return it->exitBB;
            }
        }
        return nullptr; //it should never reach here
    }
    void closeLoop() { loops.pop_back(); }
    bool empty() {return loops.empty();}
private:
    std::vector<Loopinfo> loops;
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
        DEBUG_LOG("added func " << name << " with ret type " << ret);
    }
    void openFunc(std::string name,  std::vector<SymbolType> p, SymbolType ret) { 
        funcs[name] = Func(ret,p); 
        last_added.push_back(name);
        DEBUG_LOG("added func " << name << " with ret type " << ret << " with params " << p);
    }
    void closeFunc() {
        //std::cout << "[DEBUG] End of func " << last_added.back() << std::endl;
        DEBUG_LOG("[DEBUG] End of func " << last_added.back());
        // bool ret = retUsed;
        // if (retType().st == TYPE_VOID) ret = true;
        last_added.pop_back();
        // retUsed = false;
        // return ret;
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
    SymbolType lookup(std::string name) {
        return funcs[name].retType;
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
        // std::cout << "[DEBUG] SymbolTable: lookup('" << var << "') starting across " << scopes.size() << " scopes." << std::endl;
        DEBUG_LOG("SymbolTable: lookup('" << var << "') starting across " << scopes.size() << " scopes.");
        for (auto i = scopes.rbegin(); i != scopes.rend(); i++) {
            SymbolEntry *e = i->lookup(var);
            if (e != nullptr) {
                // std::cout << "[DEBUG] SymbolTable: Found '" << var << "'." << std::endl;
                DEBUG_LOG("SymbolTable: Found '" << var << " with type " << e->sType << "'.");
                return e;
            }
        }
        // std::cout << "[DEBUG] SymbolTable: '" << var << "' not found anywhere. Raising Error." << std::endl;
        DEBUG_LOG("SymbolTable: '" << var << "' not found anywhere. Raising Error.");
        return nullptr; // var not found
    }
    bool insert(std::string var, SymbolEntry se) {
        if (scopes.empty()) {
            //std::cout << "[DEBUG] SymbolTable Error: Attempted insert with no open scopes!" << std::endl;
            DEBUG_LOG("SymbolTable Error: Attempted insert with no open scopes!");
            return false; //should never reach
        }
        //std::cout << "[DEBUG] SymbolTable: insert('" << var << "') requested." << std::endl;
        DEBUG_LOG("SymbolTable: insert('" << var << "') requested.");
        return scopes.back().insert(var,se);
    }

    void openScope() {
        // std::cout << "[DEBUG][*OPENSCOPE*] SymbolTable: openScope(). New Depth: " << (scopes.size() + 1) << std::endl;
        DEBUG_LOG("[*OPENSCOPE*] SymbolTable: openScope(). New Depth: " << (scopes.size() + 1));
        scopes.push_back(Scope());
    }
    void closeScope() {
        DEBUG_LOG("[*CLOSESCOPE*] SymbolTable: closeScope(). Remaining Depth: " << (scopes.size() - 1));
        scopes.pop_back();
    }
    bool isInsideLoop() {
        DEBUG_LOG("SymbolTable: Checking isInsideLoop...");
        if (!loops.empty()) {
            DEBUG_LOG("SymbolTable: Inside Loop = TRUE");
            return true;
        }
        DEBUG_LOG("SymbolTable: Inside Loop = FALSE");
        return false;
    }
    void openLoop(Loopinfo lp) { 
        DEBUG_LOG("[*OpenLoop*] SymbolTable: openLoop(" << lp.name << ")");
        loops.openLooop(lp); 
    }
    void closeLoop() { 
        DEBUG_LOG("[*CloseLoop*] SymbolTable: closeLoop()");
        loops.closeLoop(); 
    }
    bool lookupLoop(std::string name) { 
        DEBUG_LOG("SymbolTable: Checking lookupLoop with name "<< name);
        bool ret = loops.lookup(name);
        ret ? std::cout << "[DEBUG] SymbolTable: lookup Loop = TRUE" << std::endl :
            std::cout << "[DEBUG] SymbolTable: lookup Loop = FALSE" << std::endl;
           return ret;
    }
    llvm::BasicBlock* findLoopBodyBB(std::string name) {
        return loops.findBodyBB(name);
    }
    llvm::BasicBlock* findLoopExitBB(std::string name) {
        return loops.findExitBB(name);
    }
    void openFunc(std::string name, SymbolType ret = TYPE_VOID) {
        DEBUG_LOG("[*OpenFunc*] SymbolTable: openFunc(" << name << ") with return type " << ret);
        funcs.openFunc(name,ret);
    }
    void openFunc(std::string name, std::vector<SymbolType> p, SymbolType ret = TYPE_VOID) {
        DEBUG_LOG("[*OpenFunc*] SymbolTable: openFunc(" << name << ") with return type " << ret << " and parametres " << p);
        funcs.openFunc(name,p,ret);
    }
    void closeFunc() { funcs.closeFunc(); }
    SymbolType getCurrentFuncRetType () {
        DEBUG_LOG("SymbolTable: Getting CurrentFuncRetType...");
        return funcs.retType();
    }
    bool paramMatch(std::string name, std::vector<SymbolType> p) {
        DEBUG_LOG("SymbolTable: Checking if parametres match...");
        return funcs.paramcheck(name, p);
    }
    std::vector<SymbolType> getParams(std::string name) {
        return funcs.getParams(name);
    }
    SymbolType getRetType (std::string name) {
        return funcs.lookup(name);
    }
private:
    std::vector<Scope> scopes;
    OpenLoops loops;   
    OpenFuncs funcs;
};

extern SymbolTable st;
#endif
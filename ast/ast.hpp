#ifndef __AST__HPP__
#define __AST__HPP__

#include <iostream>
#include <vector>
#include <string>
#include <utility>

class AST {
public:
    // virtual void print(std::ostream &out) const = 0;
    virtual ~AST() {}
};

// inline std::ostream & operator<< (std::ostream &out, const AST &ast) {
//     ast.print(out);
//     return out;
// };

class Stmt: public AST {
};

class Expr: public AST {
};

class LocalDef: public AST {
};

class Header: public AST {
};

class IdList : public AST {
public:
    IdList(std::string s): ids() {ids.push_back(s);}
    void append(std::string s) {ids.push_back(s);}
private:
    std::vector<std::string> ids;
};

class ParmSection : public AST {
};

class FParDer : public AST {
};


class Type: public AST {
public:
    Type(std::string s, short int num=-1) : type(s), nums(num) {}
private:
    DataType type;
    ConstIntPlus nums;    
};

class ConstIntPlus: public AST {
public:
    ConstIntPlus(short int n): nums(){ nums.push_back(n); }
    void append(short int n) { nums.push_back(n); }
private:
    std::vector<Const_int> nums;
};

class DataType: public AST {
public:    
    DataType(std::string s) : type(s) {}
private:
    std::string type;
};

// -------------- Local Def -------------------

class FuncDef: public LocalDef {    
};

class FuncDecl: public LocalDef {
};

class VarDef: public LocalDef {
};

// ---------- STMT ---------------------
 
class Assign: public Stmt {
public:
    Assign(std::string left, LValue *right): var(left), expr(right) {}
    ~Assign() { delete expr; }
private:
    std::string var;
    LValue *expr;
};

class If: public Stmt {
public:
    If(Expr *c, Stmt *stmt1, Elif *stmt2 = nullptr, Stmt *stmt3) : cond(c), stmt_if(stmt1), stmt_elif(stmt2), stmt_else(stmt3) {}
    ~If() { delete cond; delete stmt_if; delete stmt_elif; delete stmt_else; }
private:
    Expr *cond;
    Stmt *stmt_if, *stmt_else;
    Elif *stmt_elif;
};

class Elif: public AST {
public:
    Elif() : elif_list() {}
    ~Elif() { 
        for (auto& p : elif_list) {
            delete p.first;   
            delete p.second;
        } 
    }
    void append(Expr *c, Stmt *s) { elif_list.push_back(std::make_pair(c,s)); }
private:
    std::vector<std::pair<Expr *,Stmt *>> elif_list;
};

class Loop: public Stmt {
public:
    Loop(std::string v = "", Stmt *s) : id(v), stmt(s) {}
    ~Loop() { delete stmt; }
private:
    std::string id;
    Stmt *stmt;
};

class Break: public Stmt {
public:
    Break(std::string v=""): id(v) {}
    ~Break() {}
private:
    std::string id;
};

class Continue: public Stmt {
public:
    Continue(std::string v=""): id(v) {}
    ~Continue() {}
private:
    std::string id;
};

class Skip: public Stmt {
public:
    Skip() {}
};

class Exit: public Stmt {
public:    
    Exit() {}
};

class Return: public Stmt {
public:
    Return(Expr *e) : expr(e) {}
    ~Return() {delete expr;}
private:
    Expr *expr;
};

class ProCall: public Stmt {
public:
    ProCall(std::string s, CommaExpr *e = nullptr) : id(s), expr(e) {}
    ~ProCall() { delete expr; }
private:
    std::string id;
    CommaExpr *expr;
};

class Block: public Stmt {
public:
    Block() : stmt_list() {}
    ~Block() {  
        for (Stmt *s : stmt_list) {
            delete s;
        }
    }
    void append(Stmt *s) { stmt_list.push_back(s); }
private:
    std::vector<Stmt *> stmt_list;
};


// ----------- EXPR -----------------

class LValue: public Expr {
};

class Const_int: public Expr {
public:
    Const_int(short int n): num(n) {}
private:
    short int num;
};

class Const_char: public Expr {
public:
    Const_char(unsigned char c): ch(c) {}
private:
    unsigned char ch;
};

class Const_bool: public Expr {
public:
    Const_bool(std::string s) {
        if (s == "true") b = true;
        else  b = false;
    }
private:
    bool b;
};

class BinOp: public Expr {
public:
    BinOp(Expr *l, std::string o, Expr *r) : left(l), op(o), right(r) {}
    ~BinOp() { delete left; delete right; }
private:
    Expr *left, *right;
    std::string op;
};

class UnOp: public Expr {
public:
    UnOp(std::string o, Expr *e) :  op(o), expr(e) {}
    ~UnOp() { delete expr;  }
private:
    Expr *expr;
    std::string op;
};

class FunCall: public Expr {
public:    
    FunCall(std::string s, CommaExpr *e) : id(s), expr(e)  {}
    ~FunCall() { delete expr; }
private:
    std::string id;
    CommaExpr *expr;
    
};

class CommaExpr: public Expr {
public:
    CommaExpr(Expr *e) : v() { v.push_back(e); }
    ~CommaExpr() {
        for (Expr *s : v) {
            delete s;
        }
    }
    void append (Expr *e) {v.push_back(e);}
private:
    std::vector<Expr*> v;
};


// ----------- LValue ------------------

class Id : public LValue {
public:
    Id(std::string s) : var(s) {}
private:
    std::string var;
};

class Const_string: public LValue {
public:
    Const_string(std::string s) : str(s) {}
private:
    std::string str;
};

class Array: public LValue {
public:
    Array(LValue *lv, Expr *e) : id(lv), expr(e) {}
    ~Array() { delete id; delete expr; }
private:
    LValue *id;
    Expr *expr;
};

#endif
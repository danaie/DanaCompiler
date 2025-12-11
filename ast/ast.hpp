#ifndef __AST__HPP__
#define __AST__HPP__

#include <iostream>
#include <vector>
#include <utility>

class Id;
class DataType;
class ParamSection;
class FParDef;
class FParType;
class LocalDefPlus;
class Block;
class Const_int;
class Elif;
class CommaExpr;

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
public:
    Header(Id *i,DataType *d = nullptr, ParamSection * p = nullptr) : id(i), data_type(d), params(p) {}
    ~Header() { delete id; delete data_type; delete params;}
private:
    Id *id;
    DataType *data_type;
    ParamSection *params;
};

class IdList : public AST {
public:
    IdList(std::string s): ids() {ids.push_back(s);}
    void append(std::string s) {ids.push_back(s);}
private:
    std::vector<std::string> ids;
};

class ParamSection : public AST {
public:
    ParamSection(FParDef *f) :params() {params.push_back(f);}
    ~ParamSection() { for (FParDef* f : params) delete f; }
    void append(FParDef *f) {params.push_back(f);}
private:
    std::vector<FParDef*> params;
};

class FParDef : public AST {
public:
    FParDef(IdList *i, FParType *f = nullptr) : id_list(i), fpar_type(f) {}
    ~FParDef() { delete id_list; delete fpar_type; } 
private:
    IdList *id_list;
    FParType *fpar_type;
};

class DataType: public AST {
public:    
    DataType(std::string s) : type(s) {}
private:
    std::string type;
};

class ConstIntPlus: public AST {
public:
    ConstIntPlus(Const_int n): nums() { nums.push_back(n); }
    ~ConstIntPlus() { /* for (Const_int n : nums) delete n; */}
    void append(Const_int n) { nums.push_back(n); }
private:
    std::vector<Const_int> nums;
};


class Type: public AST {
public:
    Type(DataType *d, ConstIntPlus *c = nullptr) : type(d), nums(c) {}
    ~Type() { delete type; delete nums; }
private:
    DataType *type;
    ConstIntPlus *nums;    
};


// --------------- Type -----------------------

class FParType: public AST {
public:
    FParType(DataType *d, bool f, ConstIntPlus *c=nullptr): data_type(d), isRef(f), dim(c) {}
    //FParType(DataType *d, bool f, ConstIntPlus *c=nullptr): Type(d, c), data_type(d), isRef(f), dim(c) {}
    ~FParType() { delete data_type, delete dim;}
private:
    DataType *data_type;
    bool isRef;
    ConstIntPlus *dim;
};

// -------------- Local Def -------------------

class FuncDef: public LocalDef {
public:
    FuncDef(Header *h, LocalDefPlus *l=nullptr, Block *b) : head(h), local_def(l), block(b) {}
    ~FuncDef() { delete head; delete local_def; delete block; }
private:
    Header *head;
    LocalDefPlus *local_def;
    Block *block;
};

class FuncDecl: public LocalDef {
public:
    FuncDecl(Header *h) : head(h) {}
    ~FuncDecl() { delete head; }
private:
    Header *head;
};

class VarDef: public LocalDef {
public:
    VarDef(IdList *i, Type *t) : ids(i), type(t) {}
    ~VarDef() { delete ids; delete type; }
private:
    IdList *ids;
    Type *type;
};

class LocalDefPlus: LocalDef {
public:
    LocalDefPlus(LocalDef *l) : def_list() { def_list.push_back(l); }
    ~LocalDefPlus() { 
        for (LocalDef *s : def_list) {
            delete s;
        }
    }
    void append(LocalDef *l) { def_list.push_back(l); }
private:
    std::vector<LocalDef*> def_list;
};

// ---------- STMT ---------------------
 
class Assign: public Stmt {
public:
    Assign(LValue left, Expr *right): var(left), expr(right) {}
    ~Assign() { delete expr; }
private:
    LValue var;
    Expr *expr;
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
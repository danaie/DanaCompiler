#ifndef __AST__HPP__
#define __AST__HPP__

#include <iostream>
#include <vector>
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

class LValue: public Expr {
};

class Id : public LValue {
public:
    Id(std::string* s) {
        // if (s == nullptr) {
        // std::cerr << "Error: Attempted to create Id with null string!" << std::endl;
        // return;
        // }
        var = *s;
        std::cout << "Id run" << std::endl;

    }
    ~Id() {}
    // virtual void print(std::ostream &out) const override {
    //     out << "Id(" << var << ")";
    // }
    const std::string getName() const { return var.c_str(); }
private:
    std::string var;
};

class Const_int: public Expr {
public:
    Const_int(short int n): num(n) {}
private:
    short int num;
};

class DataType: public AST {
public:    
    DataType(bool b) : isInt(b) {}
private:
    bool isInt; //true -> int, false -> byte
};

class IdList : public AST {
public:
    IdList(Id *s): ids() {ids.push_back(s);}
    void append(Id *s) {ids.push_back(s);}
private:
    std::vector<Id*> ids;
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
    

    DataType* getDataType() { return type; }
    ConstIntPlus* getNums() { return nums; }

private:
    DataType *type;
    ConstIntPlus *nums;    
};

class FParType: public AST {
public:
    FParType(DataType *d, bool f, ConstIntPlus *c=nullptr): data_type(d), isRef(f), dim(c) {}
    // fpar_type can be type
    FParType(Type *t) : data_type(t->getDataType()), isRef(false), dim(t->getNums()) {}
    ~FParType() { delete data_type, delete dim;}
private:
    DataType *data_type;
    bool isRef;
    ConstIntPlus *dim;
};

class FParDef : public AST {
public:
    FParDef(IdList *i, FParType *f = nullptr) : id_list(i), fpar_type(f) {}
    ~FParDef() { delete id_list; delete fpar_type; } 
private:
    IdList *id_list;
    FParType *fpar_type;
};

class ParamSection : public AST {
public:
    ParamSection(FParDef *f) :params() {params.push_back(f);}
    ~ParamSection() { for (FParDef* f : params) delete f; }
    void append(FParDef *f) {params.push_back(f);}
private:
    std::vector<FParDef*> params;
};


class Header: public AST {
public:
    Header(Id *i,DataType *d, ParamSection * p) : id(i), data_type(d), params(p) {}
    Header(Id *i, ParamSection * p) : id(i), params(p) {}
    Header(Id *i,DataType *d) : id(i), data_type(d) {}
    Header(Id *i) : id(i) {}
    
    ~Header() { delete id; delete data_type; delete params;}
private:
    Id *id;
    DataType *data_type = nullptr;
    ParamSection *params = nullptr;
};

class LocalDefPlus: public LocalDef {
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

class FuncDef: public LocalDef {
public:
    FuncDef(Header *h, Block *b, LocalDefPlus *l=nullptr) : head(h), local_def(l), block(b) {
        std::cout << "FuncDef run" << std::endl;

    }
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


class Const_string: public LValue {
public:
    Const_string(std::string *s) {
        // if (s == nullptr) {
        // std::cerr << "Error: Attempted to create String literal with null string!" << std::endl;
        // return;
        // }
        std::cout << "Const_string run" << std::endl;
        str = *s;
    }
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

class Assign: public Stmt {
public:
    Assign(LValue* left, Expr *right): var(left), expr(right) {}
    ~Assign() { delete expr; }
private:
    LValue* var;
    Expr *expr;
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

class If: public Stmt {
public:
    If(Expr *c, Stmt *stmt1, Elif *stmt2 = nullptr, Stmt *stmt3= nullptr) : cond(c), stmt_if(stmt1), stmt_else(stmt3), stmt_elif(stmt2) {}
    ~If() { delete cond; delete stmt_if; delete stmt_elif; delete stmt_else; }
private:
    Expr *cond;
    Stmt *stmt_if, *stmt_else;
    Elif *stmt_elif;
};

class Loop: public Stmt {
public:
    Loop(Stmt *s, Id* v = nullptr) : stmt(s) {
        if (v != nullptr) {
            id = v->getName(); 
            delete v;
        }
       }
    ~Loop() { delete stmt; }
private:
    std::string id;
    Stmt *stmt;
};

class Break: public Stmt {
public:
    Break(Id* v = nullptr) {
        if (v != nullptr) {
            id = v->getName(); 
            delete v;
        }
    }
    ~Break() {}
private:
    std::string id;
};

class Continue: public Stmt {
public:
    Continue(Id* v = nullptr) {
        if (v != nullptr) {
            id = v->getName(); 
            delete v;
        }
    }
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

class ProCall: public Stmt {
public:
   // ProCall(char* s, CommaExpr *e = nullptr) : id(s), expr(e) {}
    ProCall(Id* i, CommaExpr *e = nullptr) : expr(e) {
        this->id = i->getName(); 
        delete i; 
    }
    ~ProCall() { delete expr; }
private:
    std::string id;
    CommaExpr *expr;
};

class Const_char: public Expr {
public:
    Const_char(unsigned char c): ch(c) {}
private:
    unsigned char ch;
};

class ConstBool: public Expr {
public:
    ConstBool(bool s) : b(s) {}
private:
    bool b;
};

class BinOp: public Expr {
public:
    BinOp(Expr *l, char* o, Expr *r) : left(l), right(r), op(o) {}
    ~BinOp() { delete left; delete right; }
private:
    Expr *left, *right;
    std::string op;
};

class UnOp: public Expr {
public:
    UnOp(char *o, Expr *e) :  expr(e), op(o) {}
    ~UnOp() { delete expr;  }
private:
    Expr *expr;
    std::string op;
};

class FunCall: public Expr {
public:    
    //FunCall(char* s, CommaExpr *e) : id(s), expr(e)  {}
    FunCall(Id* i, CommaExpr *e = nullptr) : expr(e) {
        if (i != nullptr) {
            this->id = i->getName();
            delete i;
        }
    }
    ~FunCall() { delete expr; }
private:
    std::string id;
    CommaExpr *expr;
    
};


#endif
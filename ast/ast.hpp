#ifndef __AST__HPP__
#define __AST__HPP__

#include <iostream>
#include <vector>
#include <utility>

class AST {
public:
    virtual void print(std::ostream &out) const = 0;
    virtual ~AST() {}
};

inline std::ostream & operator<< (std::ostream &out, const AST &ast) {
    ast.print(out);
    return out;
};

class Stmt: public AST {
};

class Expr: public AST {
};

class Assign: public Stmt {
public:
    Assign(std::string left, Expr *right): var(left), expr(right) {}
    ~Assign() { delete expr; }
private:
    std::string var;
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

class Elif: public Stmt {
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

#endif
#ifndef __AST__HPP__
#define __AST__HPP__

#include <iostream>
#include <sstream>
#include <vector>
#include <utility>
#include "symbol.hpp"
#include "errors.hpp"
#include "location.hpp"
#include "lexer.hpp"

enum DataType { TYPE_int, TYPE_byte, TYPE_bool, TYPE_void, UNDEFINED_TYPE };

inline SymbolType DataTypeToSymbolType (DataType d) {
    switch (d)
    {
    case TYPE_int:
        return SymbolType(TYPE_INT); break;
    case TYPE_byte:
        return SymbolType(TYPE_BYTE); break;
    case TYPE_bool:
        return SymbolType(TYPE_BOOL); break;
    case TYPE_void: 
        return SymbolType(TYPE_VOID); break;
    default:
        return SymbolType(TYPE_UNDEFINED); break;
    }
}

inline std::ostream& operator<<(std::ostream &out, DataType t) {
  switch (t) {
  case TYPE_int: out << "int"; break;
  case TYPE_byte: out << "byte"; break;
  case TYPE_bool: out << "bool"; break;
  case TYPE_void: out << "void"; break;
  case UNDEFINED_TYPE: out << "undefined_type"; break;
  }
  return out;
}


class AST {
public:
    Location loc;

    AST(const Location& l) : loc(l) {}
    virtual ~AST() {}

    virtual void print(std::ostream&) const = 0;
    virtual void sem() {}
};


inline std::ostream & operator<< (std::ostream &out, const AST &ast) {
    ast.print(out);
    return out;
 };

class Stmt: public AST {
public:
    Stmt(const Location& l) : AST(l) {}
    // virtual void run() const = 0;
};

class Expr: public AST {
public:
  Expr(const Location &l) : AST(l) {}
  void type_check(SymbolType t) {
    sem();
    if (expr_type != t) {
        std::ostringstream oss;
        oss << "Type mismatch. Expected " << t
            << " and got " << expr_type << std::endl;
        semantic_error(this->loc, oss.str());
    }
  }
  void type_check_bool(SymbolType t) {
    sem();
    if (expr_type.st == TYPE_BYTE || expr_type.st == TYPE_BOOL) {
        if (t.st != TYPE_BYTE && t.st != TYPE_BOOL) {
            std::ostringstream oss;
            oss << "Type mismatch! Expected BYTE"
                << " and got " << expr_type << std::endl;
            semantic_error(this->loc, oss.str());
        }
    }
    else if (expr_type != t) {
        std::ostringstream oss;
        oss << "Type mismatch. Expected " << t
            << " and got " << expr_type << std::endl;
        semantic_error(this->loc, oss.str());
    }
  }
  SymbolType getType() {
    return expr_type;
  }
protected:
  SymbolType expr_type;
};

/* should call func def or func decl or var-def */
// NO SEM NEEDED.
class LocalDef: public AST {
public:
    LocalDef(const Location& l) : AST(l) {}
};

class LValue: public Expr {
public:
    LValue(const Location &l) : Expr(l) {}
    LValue(const Location &l, std::string* s, bool b=false) :Expr(l), var(*s), isString(b) {
        arrayDim = b ? 1 : 0;
    }
    int getDim() { return arrayDim; }
    const std::string getName() const { return var; }
     void addDim(Expr *s) {
        dimSizes.push_back(s);
        arrayDim ++;
    }
    virtual void print(std::ostream &out) const override {
        out << "LValue(" << var << ")";
    }
    virtual void sem() override {
        DEBUG_LOG("sem lvalue: " << var);
        if (isString) {
            expr_type.st = TYPE_BYTE;
            expr_type.dim = 1;
        } 
        else {
            SymbolEntry *e = st.lookup(var);
            if (!e) {
                semantic_error(this->loc,("Variable " + var + " not found\n").c_str());
            }
            expr_type = e->sType;
        }
    }
    virtual std::string getName() { return var; }
protected: 
    int arrayDim; // SIZE OF dimSizes
    std::string var;
    bool isString;
    std::vector<Expr*> dimSizes; // ΜΕΓΕΘΟΣ ΚΑΘΕ DIMENTION TOY ΠΙΝΑΚΑ
};



class LValueCall : public LValue {
public:
    LValueCall(const Location& l, LValue *la, Expr *e) : LValue(l), lv(la), size(e) {
    }
    virtual void print(std::ostream &out) const override {
        out << "LValue Array" << std::endl;
    }
    virtual void sem () override {
        DEBUG_LOG("sem on LValue call of: " << lv->getName());
        size->type_check(TYPE_INT);
        lv->sem(); 
        SymbolType t = lv->getType();
        if (t.dim == 0) {
            semantic_error(this->loc, ("Expected array type\n"));
        }
        t.dim --;
        expr_type = t;
    }
    virtual std::string getName() {
        return lv->getName();
    }
private:
    LValue *lv;
    Expr *size;
};


class Const_int: public Expr {
public:
    Const_int(const Location& l, short int n): Expr(l), num(n) {
    }
    ~Const_int() {}
    virtual void print(std::ostream &out) const override {
        out << "Const_int(" << num << ")";
    }
    virtual void sem() override {
        DEBUG_LOG("sem const_int: " << num);
        expr_type.st = TYPE_INT; 
        expr_type.dim = 0; 
    }
private:
    short int num;
};

class IdList : public AST {
public:
    IdList(const Location& l, LValue *s):  AST(l), ids() {ids.push_back(s);
        //std::cout << "IdList run" << std::endl;
    }
    ~IdList() {
        for (LValue* i : ids) delete i;
    }
    void append(LValue *s) {ids.push_back(s); }
    virtual void print(std::ostream &out) const override {
        out << "IdList(";
        for (size_t i = 0; i < ids.size(); ++i) {
            ids[i]->print(out);
            if (i != ids.size() - 1) {
                out << ", ";
            }
        }
        out << ")";
    }

    using iterator = std::vector<LValue*>::iterator;
    iterator begin() { return ids.begin(); }
    iterator end() { return ids.end(); }
    virtual void sem() override {
        for (size_t i = 0; i < ids.size(); ++i) {
            ids[i]->sem();
        }
    }
private:
    std::vector<LValue*> ids;
};

class ConstIntPlus: public Expr {
public:
    ConstIntPlus(const Location& l, Const_int n): Expr(l), nums()  { nums.push_back(n); 
        //std::cout << "ConstIntPlus run" << std::endl;
    }
    ~ConstIntPlus() { /* for (Const_int n : nums) delete n; */}
    void append(Const_int n) { nums.push_back(n); }
    virtual void print(std::ostream &out) const override {
        out << "ConstIntPlus(";
        for (size_t i = 0; i < nums.size(); ++i) {
            nums[i].print(out);
            if (i != nums.size() - 1) {
                out << ", ";
            }
        }
        out << ")";
    }
    int getDims() { 
        return nums.size(); }
    virtual void sem() override {
        // std::cout << "sem ConstIntPlus " << std::endl; 
        DEBUG_LOG("sem ConstIntPlus");
        for (size_t i = 0; i < nums.size(); ++i) {
            nums[i].type_check(SymbolType(TYPE_INT, 0));
        }
    }
private:
    std::vector<Const_int> nums;
};

class Type: public AST {
public:
    Type(const Location& l, DataType d, ConstIntPlus *c = nullptr) : AST(l), type(d), nums(c){
        if (c) 
            numDims = c->getDims();
        else 
            numDims = 0;
        //std::cout << "Type run" << std::endl;
    }
    ~Type() { 
        delete nums; 
    }
    
    DataType getDataType() { return type; }
    ConstIntPlus* getNums() { return nums; }
    int getDims() { return numDims; }

    virtual void print(std::ostream &out) const override {
        out << "Type(";
        out << type;
        if (nums != nullptr) {
            out << ", ";
            nums->print(out);
        }
        out << ")";
    }

    virtual void sem() override {
        //std::cout << "sem type: " << type << std::endl;
        DEBUG_LOG("sem type: " << type);
        stypeoftheType = DataTypeToSymbolType(type);
        stypeoftheType.dim = numDims;
    }
    SymbolType getType() {
        return stypeoftheType;
    }
private:
    //THIS IS TYPE ⟨type⟩ ::= ⟨data-type⟩ (“[” ⟨int-const⟩ “]”)∗
    DataType type; // DATA TYPE IS data-type -> TYPE_INT OR TYPE_BYTE
    ConstIntPlus *nums; 
    int numDims;
    SymbolType stypeoftheType;
};

class FParType: public AST {
public:
    FParType(const Location& l, DataType d, bool f, ConstIntPlus *c=nullptr): AST(l), data_type(d), isRef(f), dim(c) {
        if (f) 
            numDims = 0;
        else if (c) 
            numDims = c->getDims() +1;
        else 
            numDims = 1;
        //std::cout << "FParType run" << std::endl;
    }
    
    // fpar_type can be type
    FParType(const Location& l, Type *t) : AST(l), data_type(t->getDataType()), isRef(false), dim(t->getNums()) , numDims(t->getDims()){
        //delete t;
    }
    // ~FParType() { delete data_type, delete dim;}
    virtual void print(std::ostream &out) const override {
        out << "FParType(";
        out << data_type;
        out << ", isRef: " << (isRef ? "true" : "false");
        if (dim != nullptr) {
            out << ", ";
            dim->print(out);
        }
        out << ")";
    }
    virtual void sem() override {
        //std::cout << "sem fParType" << std::endl;
        DEBUG_LOG("sem fParType: ");
        stypeofFParType = DataTypeToSymbolType(data_type);
        stypeofFParType.dim = numDims;

    } 
    SymbolType getType() { return stypeofFParType; }
    int getDim() { return numDims; }

private:
    DataType data_type;
    bool isRef;
    ConstIntPlus *dim;
    int numDims;
    SymbolType stypeofFParType;
};

class FParDef : public AST {
public:
    FParDef(const Location& l, IdList *i, FParType *f = nullptr) : AST(l), id_list(i), fpar_type(f) {
        //std::cout << "FParDef run" << std::endl;

    }
    ~FParDef() { delete id_list; delete fpar_type; } 
    virtual void print(std::ostream &out) const override {
        out << "FParDef(";
        id_list->print(out);
        if (fpar_type != nullptr) {
            out << ", ";
            fpar_type->print(out);
        }
        out << ")";
    }
    // anti gia sem
    // x, y, z as int
    std::vector<SymbolType> getListTypeOfParam() {
        std::vector<SymbolType> ret;
        for (LValue* id : *id_list) {
            // inserts var name and type to st for implementation of function
            // insert (x, int), insert(y, int), insert(z, int)
            SymbolType stype;
            if (fpar_type) {
                fpar_type->sem();
                stype = fpar_type->getType();
            }
            else 
                stype = TYPE_UNDEFINED;
            // keeps var type for calling function
            // (int, int, int)
            //std::cout << "st.insert in fpardef getListTypeOfParam: " << id->getName() << std::endl;
            DEBUG_LOG("st.insert in fpardef getListTypeOfParam: " << id->getName());
            if (!st.insert(id->getName(), SymbolEntry(stype))) 
                semantic_error(this->loc,(std::string("Duplicate variable name ") + id->getName() + "\n").c_str());
            ret.push_back(stype);           
        } 
        return ret;
    }
private:
    IdList *id_list;
    FParType *fpar_type;
};

class ParamSection : public AST {
public:
    ParamSection(const Location& l, FParDef *f) : AST(l), params() {
        params.push_back(f);
        //std::cout << "ParamSection run" << std::endl;
    }
    ~ParamSection() { for (FParDef* f : params) delete f; }
    void append(FParDef *f) {params.push_back(f);}
    virtual void print(std::ostream &out) const override {
        out << "ParamSection(";
        for (size_t i = 0; i < params.size(); ++i) {
            params[i]->print(out);
            if (i != params.size() - 1) {
                out << ", ";
            }
        }
        out << ")";
    }
    // anti gia sem
    // calls getListTypeOfParam for every fpardef -> () + (int, int, int) + (byte) + (int, byte, byte)
    std::vector<SymbolType> getVectorOfParams () {
        //std::cout << "called getVectorOfParams in param section " << std::endl;
        DEBUG_LOG("called getVectorOfParams in param section ");
        std::vector<SymbolType> ret;
        std::vector<SymbolType> i;
        for (auto fpardef : params) {
            i = fpardef->getListTypeOfParam();            
            ret.insert(ret.end(), i.begin(), i.end());  
        }
        return ret;
    }
private:
    std::vector<FParDef*> params;
};


class Header: public AST {
public:
    Header(const Location& l, LValue *i,DataType d, ParamSection * p) : AST(l),id(i), data_type(d), params(p) {
        //std::cout << "Header run" << std::endl;

    }
    Header(const Location& l, LValue *i, ParamSection * p) : AST(l), id(i), params(p) {
        //std::cout << "Header run" << std::endl;
    }
    Header(const Location& l, LValue *i,DataType d) : AST(l), id(i), data_type(d) {
        //std::cout << "Header run" << std::endl;
    }
    Header(const Location& l, LValue *i) : AST(l), id(i) {
        //std::cout << "Header run" << std::endl;
    }

    virtual void print(std::ostream &out) const override {
        out << "Header(";
        id->print(out);
        if (data_type != UNDEFINED_TYPE) {
            out << ", ";
            out << data_type;
        }
        if (params != nullptr) {
            out << ", ";
            params->print(out);
            
        }
        out << ")";
    }

    virtual void sem() override {
        //std::cout << "sem header " << id->getName() << std::endl;
        DEBUG_LOG("sem header " << id->getName());
        std::string name = id->getName();
        SymbolType retType = DataTypeToSymbolType(data_type);
        st.insert(name, SymbolEntry(TYPE_FUNC, retType));
        st.openScope();
        if (params != nullptr) {
            // (int, int, int, byte, byte, ...)
            std::vector<SymbolType> p = params->getVectorOfParams();
            st.openFunc(name,p,retType) ;
        } 
        else      
            st.openFunc(name,retType);   
    }
    
    ~Header() { delete id; delete params;}

private:
    LValue *id;
    DataType data_type = TYPE_void;
    ParamSection *params = nullptr;
};

// list of local defs
class LocalDefPlus: public LocalDef {
public:
    LocalDefPlus(const Location& loc, LocalDef *l) : LocalDef(loc), def_list() { def_list.push_back(l); 
        //std::cout << "LocalDefPlus run" << std::endl;
    }
    ~LocalDefPlus() { 
        for (LocalDef *s : def_list) {
            delete s;
        }
    }
    void append(LocalDef *l) { def_list.push_back(l); }
    virtual void print(std::ostream &out) const override {
        out << "LocalDefPlus(";
        for (size_t i = 0; i < def_list.size(); ++i) {
            def_list[i]->print(out);
            if (i != def_list.size() - 1) {
                out << ", ";
            }
        }
        out << ")";
    }

    virtual void sem() override {
        //std::cout << "sem localdefplus " << std::endl;
        DEBUG_LOG("sem localdefplus");
        for (LocalDef *def : def_list) {
            def->sem();
        }
    }
private:
    std::vector<LocalDef*> def_list;
};

class Block: public Stmt {
public:
    Block(const Location& l) : Stmt(l), stmt_list() {
        //std::cout << "Block run" << std::endl;
    }
    ~Block() {  
        for (Stmt *s : stmt_list) {
            delete s;
        }
    }
    void append(Stmt *s) { stmt_list.push_back(s); }
    virtual void print(std::ostream &out) const override {
        out << "Block(";
        for (size_t i = 0; i < stmt_list.size(); ++i) {
            stmt_list[i]->print(out);
            if (i != stmt_list.size() - 1) {
                out << ", ";
            }
        }
        out << ")";
    }
    virtual void sem() override {
        //std::cout << "sem block" << std::endl;
        DEBUG_LOG("sem block");
        
        for (Stmt *s : stmt_list) s->sem();
    }
private:
    std::vector<Stmt *> stmt_list;
};

class FuncDef: public LocalDef {
public:
    FuncDef(const Location& loc, Header *h, Block *b, LocalDefPlus *l=nullptr) : LocalDef(loc), head(h), local_def(l), block(b) {
        //std::cout << "FuncDef run" << std::endl;

    }
    ~FuncDef() { delete head; delete local_def; delete block; }
    virtual void print(std::ostream &out) const override {
        out << "FuncDef(";
        head->print(out);
        if (local_def != nullptr) {
            out << ", ";
            local_def->print(out);
        }
        out << ", ";
        block->print(out);
        out << ")";
    }

    virtual void sem() override {
        //std::cout << "sem funcdef" << std::endl;
        DEBUG_LOG("sem funcdef");
        head->sem();
        if (local_def != nullptr)
            local_def->sem();
        block->sem();
        st.closeScope();
        st.closeFunc();
        // if (!st.closeFunc()) 
        //     semantic_error(this->loc, "Control reaches end of non-void function\n");

    }
private:
    Header *head;
    LocalDefPlus *local_def;
    Block *block;
};

// just calls sem of header
class FuncDecl: public LocalDef {
public:
    FuncDecl(const Location& l, Header *h) : LocalDef(l), head(h) {
        //std::cout << "FunDecl run" << std::endl;

    }
    ~FuncDecl() { delete head; }
    virtual void print(std::ostream &out) const override {
        out << "FuncDecl(";
        head->print(out);
        out << ")";
    }
    virtual void sem() override {
        //std::cout << "sem func decl" << std::endl;
        DEBUG_LOG("sem func decl");

        head->sem();
    }
private:
    Header *head;
};

class VarDef: public LocalDef {
public:
    VarDef(const Location& l, IdList *i, Type *t) : LocalDef(l), ids(i), type(t) {
        //std::cout << "VarDef run" << std::endl;
    }
    ~VarDef() { delete ids; delete type; }
    virtual void print(std::ostream &out) const override {
        out << "VarDef(";
        ids->print(out);
        out << ", ";
        type->print(out);
        out << ")";
    }
    virtual void sem() override {
        //std::cout << "sem var def: " << std::endl;
        DEBUG_LOG("sem var def");
        type->sem();
        for (LValue* i : *ids) {
            st.insert(i->getName(), SymbolEntry(type->getType()));
        }
    }
private:
    IdList *ids;
    Type *type;
};


class Assign: public Stmt {
public:
    Assign(const Location& l, LValue *left, Expr *right): Stmt(l), var(left), expr(right) {
        //std::cout << "Assign run" << std::endl;

    }
    ~Assign() { delete expr; delete var;}
    virtual void print(std::ostream &out) const override {
        out << "Assign(";
        var->print(out);
        out << ", ";
        expr->print(out);
        out << ")";
    }
    virtual void sem() override {
        //std::cout << "sem assign: " << var->getName() << std::endl; 
        var->sem();
        DEBUG_LOG("sem assign: " << var->getName());
        //SymbolEntry *e = st.lookup(var->getName());
        // if (!e) {
        //     semantic_error(this->loc,("Variable " + var->getName() + " not found\n"));
        // }
        SymbolType temp = var->getType();
        if (temp.dim >0) {
            semantic_error(loc,"Invalid assignment: Cannot assign an array variable\n");
        }
        expr->type_check_bool(var->getType());
    }
private:
    LValue *var;
    Expr *expr;
};

class Elif: public AST {
public:
    Elif(const Location& l ) : AST(l), elif_list() {
        //std::cout << "Elif run" << std::endl;
    }
    ~Elif() { 
        for (auto& p : elif_list) {
            delete p.first;   
            delete p.second;
        } 
    }
    void append(Expr *c, Stmt *s) { elif_list.push_back(std::make_pair(c,s)); }
    virtual void print(std::ostream &out) const override {
        out << "Elif(";
        for (size_t i = 0; i < elif_list.size(); ++i) {
            elif_list[i].first->print(out);
            out << ", ";
            elif_list[i].second->print(out);
            if (i != elif_list.size() - 1) {
                out << ", ";
            }
        }
        out << ")";
    }
    virtual void sem() override {
        //std::cout << "sem elif" << std::endl;
        DEBUG_LOG("sem elif");
        for (auto elif : elif_list) {
            elif.first->type_check(TYPE_BOOL);
            elif.second->sem();
        }
    }
private:
    std::vector<std::pair<Expr *,Stmt *>> elif_list;
};

class If: public Stmt {
public:
    If(const Location& l, Expr *c, Stmt *stmt1, Elif *stmt2 = nullptr, Stmt *stmt3= nullptr) : Stmt(l), cond(c), stmt_if(stmt1), stmt_else(stmt3), stmt_elif(stmt2) {
        //std::cout << "If run" << std::endl;
    }
    ~If() { delete cond; delete stmt_if; delete stmt_elif; delete stmt_else; }
    virtual void print(std::ostream &out) const override {
        out << "If(";
        cond->print(out);
        out << ", ";
        stmt_if->print(out);
        if (stmt_elif != nullptr) {
            out << ", ";
            stmt_elif->print(out);
        }
        if (stmt_else != nullptr) {
            out << ", ";
            stmt_else->print(out);
        }
        out << ")";
    }
    virtual void sem() override {
        //std::cout << "sem if" << std::endl;
        DEBUG_LOG("sem if");
        cond->type_check(TYPE_BOOL);
        stmt_if->sem();
        if (stmt_elif != nullptr) stmt_elif->sem();
        if (stmt_else != nullptr) {
            stmt_else->sem();
        }
    }
private:
    Expr *cond;
    Stmt *stmt_if, *stmt_else;
    Elif *stmt_elif;
};

class Loop: public Stmt {
public:
    Loop(const Location& l, Stmt *s, LValue* v = nullptr) : Stmt(l), stmt(s), id(v) {
        //std::cout << "Loop run" << std::endl;
       }
    ~Loop() { delete stmt; }
    virtual void print(std::ostream &out) const override {
        out << "Loop(";
        if (id!=nullptr) {
            out << "id: " << id->getName() << ", ";
        }
        stmt->print(out);
        out << ")";
    }
    virtual void sem() override {
        //std::cout << "sem loop" << std::endl;
        DEBUG_LOG("sem loop");
        st.openLoop(id ? id->getName() : "" );
        stmt->sem();
        st.closeLoop();
    }
private:
    Stmt *stmt;
    LValue *id;
};

class Break: public Stmt {
public:
    Break(const Location& l, LValue* v = nullptr) : Stmt(l), id(v){
        //std::cout << "Break run" << std::endl;
    }
    ~Break() {}
    virtual void print(std::ostream &out) const override {
        out << "Break(";
        if (id!=nullptr) 
            out << "id: " << id->getName();
        out << ")";
    }
    virtual void sem() override {
        //std::cout << "sem break: " << (id ? id->getName() : "" ) << std::endl; 
        DEBUG_LOG("sem break: " << (id ? id->getName() : "" ));
        if (!st.isInsideLoop()) 
            semantic_error(this->loc,"break outside of loop\n");        
        if (! st.lookupLoop((id ? id->getName() : "" ))) 
            semantic_error(this->loc,"invalid name of break\n");
    }
private:
    LValue *id;
};

class Continue: public Stmt {
public:
    Continue(const Location& l, LValue* v = nullptr) : Stmt(l), id(v) {
        //std::cout << "Continue run" << std::endl;
    }
    ~Continue() {}
    virtual void print(std::ostream &out) const override {
        out << "Continue(";
        if (id!=nullptr) 
            out << "id: " << id->getName();
        out << ")";
    }
    virtual void sem() override {
        if (!st.isInsideLoop()) 
            semantic_error(this->loc,"continue outside of loop\n");
        if (! st.lookupLoop((id ? id->getName() : "" ))) 
            semantic_error(this->loc,"invalid name of continue\n");
    }
private:
    LValue *id;
};

class Skip: public Stmt {
public:
    Skip(const Location& l) : Stmt(l) {
        //std::cout << "Skip run" << std::endl;
    }
    virtual void print(std::ostream &out) const override {
        out << "Skip()";
    }
};


class Exit: public Stmt {
public:    
    Exit(const Location& l) : Stmt(l) {
        //std::cout << "Exit run" << std::endl;
    }
    virtual void print(std::ostream &out) const override {
        out << "Exit()";
    }
    virtual void sem() override {
        //std::cout << "sem skip" << std::endl;
        DEBUG_LOG("sem skip");
    /*CHECK that the function has not return type */
    }
};

class Return: public Stmt {
public:
    Return(const Location& l, Expr *e) : Stmt(l), expr(e) {
        //std::cout << "Return run" << std::endl;
    }
    ~Return() {delete expr;}
    virtual void print(std::ostream &out) const override {
        out << "Return(";
        expr->print(out);
        out << ")";
    }
    virtual void sem() override {
        //std::cout << "sem return" << std::endl;
        DEBUG_LOG("sem return");
        SymbolType s = st.getCurrentFuncRetType();
        if (expr != nullptr) {
            // πρεπει να χei το type της συναρτησης που την καλεσε
            // To scope θα κλεινει με το τελος του block.
            if (s.st == TYPE_UNDEFINED) semantic_error(this->loc,"Return outside of function\n");
            expr->type_check(s);
        }
        else 
            if (s.st != TYPE_VOID) 
                semantic_error(this->loc,"Non-void function must return a value\n");
    }
private:
    Expr *expr;
};

class CommaExpr: public Expr {
public:
    CommaExpr(const Location& l, Expr *e) : Expr(l), v() { v.push_back(e); 
        //std::cout << "CommaExpr run" << std::endl;
    }
    ~CommaExpr() {
        for (Expr *s : v) {
            delete s;
        }
    }
    void append (Expr *e) {v.push_back(e);}
    virtual void print(std::ostream &out) const override {
        out << "CommaExpr(";
        for (size_t i = 0; i < v.size(); ++i) {
            v[i]->print(out);
            if (i != v.size() - 1) {
                out << ", ";
            }
        }
        out << ")";
    }
    std::vector<SymbolType> getListOfTypes(){
        //std::cout << "getListOfTypes in commaexpr called" << std::endl;
        DEBUG_LOG("getListOfTypes in commaexpr called");
        std::vector<SymbolType> ret;
        for (auto expr: v) {
            expr->sem();
            ret.push_back(expr->getType());
        }
        return ret;
    }
private:
    std::vector<Expr*> v;
};

class Const_char: public Expr {
public:
    Const_char(const Location& l, unsigned char c): Expr(l), ch(c) {
        //std::cout << "Const_char run" << std::endl;
    }
    virtual void print(std::ostream &out) const override {
        out << "Const_char(" << ch << ")";
    }
    virtual void sem() override { 
        //std::cout << "sem const char: " << ch << std::endl;
        DEBUG_LOG("sem const char: " << ch);
        expr_type = TYPE_BYTE; }
private:
    unsigned char ch;
};

// Ειναι οι λεξεις true false (αρα ο ειδικός χαρακτήρας)
class ConstBool: public Expr {
public:
    ConstBool(const Location& l, bool s) : Expr(l), b(s) {
        //std::cout << "ConstBool run" << std::endl;
    }
    virtual void print(std::ostream &out) const override {
        out << "ConstBool(" << (b ? "true" : "false") << ")";
    }   
    virtual void sem() override { 
        //std::cout << "sem const bool true or false" << std::endl;
        DEBUG_LOG("sem const bool true or false");
        expr_type = TYPE_BYTE; }
private:
    bool b;
};


class BinOp: public Expr {
public:
    BinOp(const Location& loc, Expr *l, char o[2], Expr *r) : Expr(loc), left(l), right(r) {
        op[0] = o[0];
        op[1] = o[1];
        //std::cout << "BinOp run:" << op <<std::endl;
    }
    virtual void sem() override {
        //std::cout << "sem binop" << std::endl;
        DEBUG_LOG("sem binop");
        // calls sem from Const_int
        left->sem();
        right->sem();
        SymbolType lType = left->getType();
        SymbolType rType = right->getType();

        if (lType != rType) {
            if (lType.st == TYPE_BYTE || lType.st == TYPE_BOOL) {
                if (rType.st != TYPE_BYTE && rType != TYPE_BOOL) {
                    std::ostringstream oss;
                    oss << "Type mismatch in binary operation Left has type " << lType 
                        << " while Right has type " << rType << std::endl;
                    semantic_error(this->loc, oss.str());
                }
            }
            else {
                std::ostringstream oss;
                oss << "Type mismatch in binary operation Left has type " << lType 
                    << " while Right has type " << rType << std::endl;
                semantic_error(this->loc, oss.str());
            }
        }
        if (lType.dim >0) {
            std::ostringstream oss;
            oss << "Invalid binary operant: Arrays are not allowed" << std::endl;
            semantic_error(this->loc, oss.str());
        }

        if (op[0] == '&' || op[0] == '|') 
            if (lType.st == TYPE_INT)
                semantic_error(this->loc,"expected byte on logical op\n");

        if (op[1] == '\0') 
            switch (op[0])
            {
            case '+': case '-': case '*': case '/': case '%':
                expr_type = lType;
                break;
            case '<': case '>': case '=': case '&': case '|':
                expr_type = TYPE_BOOL;
                break;
            }
        // μονο η σύγκριση και οι λογικοι τελεστες εχουν 2 op
        else expr_type = TYPE_BOOL;
    } 
    virtual void print(std::ostream &out) const override {
        out << "BinOp(";
        left->print(out);
        out << ", op: " << op << ", ";
        right->print(out);
        out << ")";
    }
    ~BinOp() { delete left; delete right; }
private:
    Expr *left, *right;
    char op[2];
};

// FIX THISSSSSSSSSSSSSSSSSSSSSSSS (SEM)
class UnOp: public Expr {
public:
    UnOp(const Location& l, char o[2], Expr *e) : Expr(l), expr(e){
        op[0] = o[0];
        op[1] = o[1];
        //std::cout << "UnOp run:" << op << std::endl;
    }
    virtual void print(std::ostream &out) const override {
        out << "UnOp(";
        out << "op: " << op << ", ";
        expr->print(out);
        out << ")";
    }
    virtual void sem() override {
        //std::cout << "sem unop" << std::endl;
        DEBUG_LOG("sem unop");

        switch (op[0])
        {
        case '+': case '-': {
            expr->type_check(TYPE_INT);
            expr_type = TYPE_INT;
            break;
        }
        case '!': {
            expr->type_check_bool(TYPE_BYTE); // the char for true or false
            expr_type = TYPE_BOOL;
            break;
        }
        }
    }
    ~UnOp() { delete expr;  }
private:
    Expr *expr;
    char op[2];
};

class ProCall: public Stmt {
public:
    ProCall(const Location& l, LValue* i, CommaExpr *e = nullptr) : Stmt(l), id(i), expr(e) {}
    ~ProCall() { delete expr; }
    virtual void print(std::ostream &out) const override {
        out << "ProCall(";
        out << "id: " << id;
        if (expr != nullptr) {
            out << ", ";
            expr->print(out);
        }
        out << ")";
    }
    virtual void sem() override {
        //std::cout << "sem procall: " << id->getName() << std::endl;
        DEBUG_LOG("sem procall: " << id->getName());
        std::string name = id->getName();
        SymbolEntry *se = st.lookup(name);
        if (!se) 
            semantic_error(this->loc,("Called undefinded function " + id->getName() + "\n"));
        if (se->sType != TYPE_FUNC)
            semantic_error(this->loc,("Called object " + id->getName() + " is not a function\n"));
        std::vector<SymbolType> p;
        if (expr)
            p = expr->getListOfTypes();
        if (!st.paramMatch(name,p)) {
            // std::string error_msg = "Parameter mismatch expected " + printVector(st.getParams(name))
            //         + " and got " + printVector(p) + "\n";
            // semantic_error(this->loc,error_msg.c_str());
            std::ostringstream oss;
            oss  << " Parameter mismatch. Expected " << st.getParams(name)
                << " and got " << p << std::endl;
            semantic_error(this->loc, oss.str());
        }
    }
private:
    LValue *id;
    CommaExpr *expr;
};

class FunCall: public Expr {
public:    
    FunCall(const Location& l, LValue* i, CommaExpr *e = nullptr) : Expr(l), id(i), expr(e) {
        //std::cout << "FunCall run" << std::endl;
    }
    virtual void print(std::ostream &out) const override {
        out << "FunCall(";
        out << "id: " << id;
        if (expr != nullptr) {
            out << ", ";
            expr->print(out);
        }
        out << ")";
    }
    ~FunCall() { delete expr; }
    virtual void sem() override {
        //std::cout << "sem func call: " << id->getName() << std::endl;
        DEBUG_LOG("sem func call: " << id->getName());
        std::string name = id->getName();
        SymbolEntry *se = st.lookup(name);
        if (!se) 
            semantic_error(this->loc,("Called undefinded function " + id->getName() + "\n"));
        if (se->sType != TYPE_FUNC)
            semantic_error(this->loc,("Called object " + id->getName() + " is not a function\n"));
        std::vector<SymbolType> p;
        if (expr)
            p = expr->getListOfTypes();
        if (!st.paramMatch(name,p)) {
            // std::string error_msg = "Parameter mismatch expected " + printVector(st.getParams(name))
            //         + " and got " + printVector(p) + "\n";
            // semantic_error(this->loc,error_msg.c_str());
            std::ostringstream oss;
            oss << " Parameter mismatch. Expected " << st.getParams(name)
                << " and got " << p << std::endl;
            semantic_error(this->loc, oss.str());
        }
        expr_type = se->retType;         
    }
private:
    LValue *id;
    CommaExpr *expr;
    
};


#endif
#ifndef __AST__HPP__
#define __AST__HPP__

#include <iostream>
#include <vector>
#include <utility>
#include "symbol.hpp"
#include "location.hpp"
#include "lexer.hpp"

enum DataType { TYPE_int, TYPE_byte, TYPE_bool, TYPE_void, UNDEFINED_TYPE };

inline SymbolType DataTypeToSymbolType (DataType d) {
    switch (d)
    {
    case TYPE_int:
        return TYPE_INT; break;
    case TYPE_byte:
        return TYPE_BYTE; break;
    case TYPE_bool:
        return TYPE_BOOL; break;
    case TYPE_void: 
        return TYPE_VOID; break;
    default:
        return TYPE_UNDEFINED; break;
    }
}

inline SymbolType DataTypeToSymbolTypeArray(DataType d) {
    switch (d)
    {
    case TYPE_int:
        return TYPE_INT_ARRAY; break;
    case TYPE_byte:
        return TYPE_BYTE_ARRAY; break;    
    default:
        return TYPE_UNDEFINED; break;
    }
}

inline SymbolType SymbolTypeToSymbolTypeArray(SymbolType d) {
    switch (d)
    {
    case TYPE_INT:
        return TYPE_INT_ARRAY; break;
    case TYPE_BYTE:
        return TYPE_BYTE_ARRAY; break;    
    default:
        return TYPE_UNDEFINED; break;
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
        std::string msg = "Type mismatch expected " + debugTypeStr(t) + " and got " + debugTypeStr(expr_type) + "\n"; 
        yyerror(this->loc,msg.c_str()); 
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
    LValue(const Location &l,std::string* s, bool b=false) :Expr(l), var(*s), isString(b) {
        if (b) {
            // dimSizes.push_back(s->size());
            arrayDim = 1;
        }
        else 
            arrayDim = 0;
    }
    int getDim() { return arrayDim; }
    const std::string getName() const { return var; }
    void addDim(Expr *s) {
        dimSizes.push_back(s);
        arrayDim ++;
    }
    virtual void print(std::ostream &out) const override {
    out << "LValue(" << var;
    for (auto d : dimSizes) {
        out << "[";
        d->print(out);
        out << "]";
    }
    out << ")";
}

    virtual void sem() override {
        std::cout << "sem id: " << var << std::endl;
        if (isString) {
            expr_type = TYPE_BYTE_ARRAY; 
        } 
        else {
            SymbolEntry *e = st.lookup(var);
            if (!e) yyerror(this->loc,(std::string("Variable ") + var + " not found\n").c_str());
            if (arrayDim != e->getDims()) {
                std::string msg = "Array Dimention missmatch. Expected " + std::to_string(e->getDims()) + " dimentions and got " + std::to_string(arrayDim);
                yyerror(this->loc, msg.c_str());
            }
            SymbolType baseType = e->sType;
            expr_type = (arrayDim == 0) ? baseType : SymbolTypeToSymbolTypeArray(baseType);
        }
    }
private: 
    int arrayDim;
    std::string var;
    std::vector<Expr*> dimSizes;
    bool isString;
};

// class Id : public LValue {
// public:
//     Id(const Location& l, std::string* s) : LValue(l) {
//         var = *s;
//         setName(*s);
//         //std::cout << "Id run" << var << std::endl;
//     }
//     ~Id() { /* delete &var; */ }
//     virtual void print(std::ostream &out) const override {
//         out << "Id(" << var << ")";
//     }
//     const std::string getName() const { return var; }
//     virtual void sem() override {
//         std::cout << "sem id: " << var << std::endl; 
//         SymbolEntry *e = st.lookup(var);
//         if (!e) yyerror(this->loc,(std::string("Variable ") + var + " not found\n").c_str());
//         baseType = e->sType;
//         arrayDim = e->getDims();

//         expr_type = (arrayDim == 0) ? baseType : ((baseType == TYPE_INT) ? TYPE_INT_ARRAY : TYPE_BYTE_ARRAY);
//         // expr_type = e->sType;
//     }
// private:
//     std::string var;
// };

// class Array: public LValue {
// public:
//     Array(const Location& l, LValue *lv, Expr *e) : LValue(l), lv(lv), expr(e) {
//         //std::cout << "Array run" << std::endl;

//     }
//     ~Array() { delete lv; delete expr; }
//     virtual void print(std::ostream &out) const override {
//         out << "Array(";
//         lv->print(out);
//         out << ", ";
//         expr->print(out);
//         out << ")";
//     }

//     virtual void sem() override {
//         std::cout << "sem array" << std::endl;

//         lv->sem();

//         expr->type_check(lv->getType());
//     }
// private:
//     LValue *lv;
//     Expr *expr;
// };

// class Const_string: public LValue {
// public:
//     Const_string(const Location& l, std::string *s) : LValue(l) {
//         // if (s == nullptr) {
//         // std::cerr << "Error: Attempted to create String literal with null string!" << std::endl;
//         // return;
//         // }
//         //std::cout << "Const_string run" << std::endl;
//         str = *s;
//     }
//     virtual void print(std::ostream &out) const override {
//         out << "Const_string(" << str << ")";
//     }
//     virtual void sem() override { 
//         std::cout << "sem const string: " << str << std::endl;
//         baseType = TYPE_BYTE;
//         arrayDim = 1;
//         expr_type = TYPE_BYTE_ARRAY; 
//     }
// private:
//     std::string str;
// };

class Const_int: public Expr {
public:
    Const_int(const Location& l, short int n): Expr(l), num(n) {
        //std::cout << "Const_int run" << std::endl;
    }
    ~Const_int() {}
    virtual void print(std::ostream &out) const override {
        out << "Const_int(" << num << ")";
    }
    virtual void sem() override {
        std::cout << "sem const_int: " << num << std::endl; 
        expr_type = TYPE_INT; 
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
        std::cout << "sem list: " << std::endl; 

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
    int getDims() { return nums.size(); }
    virtual void sem() override {
        std::cout << "sem ConstIntPlus " << std::endl; 

        for (size_t i = 0; i < nums.size(); ++i) {
            nums[i].type_check(TYPE_INT);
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
    // μαλλον κατι εξτρα για τους πινακες?????
    // ⟨type⟩::= ⟨data-type⟩ (“[” ⟨int-const⟩ “]”)∗

    virtual void sem() override {
        std::cout << "sem type: " << type << std::endl;
        if (numDims == 0)
            stypeoftheType = DataTypeToSymbolType(type);
        else {
            stypeoftheType = DataTypeToSymbolTypeArray(type);
        }    
    }

    SymbolType getType() {
        return stypeoftheType;
    }

private:
    //THIS IS TYPE ⟨type⟩ ::= ⟨data-type⟩ (“[” ⟨int-const⟩ “]”)∗
    DataType type; // DATA TYPE IS data-type -> TYPE_INT OR TYPE_BYTE
    ConstIntPlus *nums; 
    int numDims;
    SymbolType stypeoftheType;   // ΑΝ ΤΟ ΝUMS ΔΕΝ ΕΙΝΑΙ NULLPOINTER ΑΥΤΟ ΓΙΝΕΤΑΙ ΟΤΙ ΤΟ DATATYPE ΣΕ ARRAY
};

/* SEM ????????????? */
/* ARRAYS? */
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
        std::cout << "sem fParType" << std::endl;
        if (numDims == 0)
            stypeofFParType = DataTypeToSymbolType(data_type);
        else {
            stypeofFParType = DataTypeToSymbolTypeArray(data_type);
        }    
        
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

// check SCOPES HERE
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
            int dim = 0;
            if (fpar_type) {
                fpar_type->sem();
                stype = fpar_type->getType();
                dim = fpar_type->getDim();
            }
            else 
                stype = TYPE_UNDEFINED;
            // keeps var type for calling function
            // (int, int, int)
            std::cout << "st.insert in fpardef getListTypeOfParam: " << id->getName() << std::endl;
            st.insert(id->getName(),SymbolEntry(stype,dim));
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
        std::cout << "called getVectorOfParams in param section " << std::endl;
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
        std::cout << "sem header " << id->getName() << std::endl;
        std::string name = id->getName();
        st.insert(name,SymbolEntry(TYPE_FUNC));
        st.openScope();
        SymbolType retType = DataTypeToSymbolType(data_type);
        if (params != nullptr) {
            // (int, int, int, byte, byte, ...)
            std::vector<SymbolType> p = params->getVectorOfParams();
            st.openFunc(name,p,retType) ;
        } 
        else      
            st.openFunc(name,retType);   
        
        // st.insert1ScopeUp(id->getName(),SymbolEntry(TYPE_FUNC,p,retType));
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
        std::cout << "sem localdefplus " << std::endl;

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
        std::cout << "sem block" << std::endl;

        // propably sta var defs
        //st.openScope();
        for (Stmt *s : stmt_list) s->sem();
        //st.closeScope();
    }
private:
    std::vector<Stmt *> stmt_list;
};

//OPEN SCOPE HERE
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
        std::cout << "sem funcdef" << std::endl;

        // we have driver def
        //st.openScope(SCOPE_FUNCTION);
        head->sem();
        if (local_def != nullptr)
            // we have driver var
            //st.openScope();
            local_def->sem();
        block->sem();
        st.closeScope();
        if (!st.closeFunc()) 
            yyerror(this->loc, "Control reaches end of non-void function ");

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
        std::cout << "sem func decl" << std::endl;

        head->sem();
    }
private:
    Header *head;
};

/* SCOPES OPEN BEFORE LOCAL DEFS*/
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
        std::cout << "sem var def: " << std::endl;
        type->sem();
        std::cout << "type found:" << type->getType() << std::endl;
        //st.openScope();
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
        std::cout << "sem assign: " << var->getName() << std::endl; 
        SymbolEntry *e = st.lookup(var->getName());
        if (!e) yyerror(this->loc,(std::string("Variable ") + var->getName() + " not found\n").c_str());
        expr->type_check(e->sType);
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
        std::cout << "sem elif" << std::endl;
        for (auto elif : elif_list) {
            //expr
            elif.first->type_check(TYPE_BOOL);
            // open scope inside driver elif
            // st.openScope();
            //stmt
            elif.second->sem();
            // st.closeScope();

            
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
        std::cout << "sem if" << std::endl;
        cond->type_check(TYPE_BOOL);
        // OPEN SCOPE DRIVER IF
        // st.openScope();
        stmt_if->sem();
        // st.closeScope();
        if (stmt_elif != nullptr) stmt_elif->sem();
        if (stmt_else != nullptr) {
            // OPEN SCOPE DRIVER ELSE
            // st.openScope();
            stmt_else->sem();
            // st.closeScope();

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
        std::cout << "sem loop" << std::endl;
        // OPEN SCOPE DRIVER LOOP
        // st.openScope(SCOPE_LOOP);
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
        std::cout << "sem break: " << (id ? id->getName() : "" ) << std::endl; 
        if (!st.isInsideLoop()) 
            yyerror(this->loc,"break outside of loop");        
        if (! st.lookupLoop((id ? id->getName() : "" ))) 
            yyerror(this->loc,"invalid name of break");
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
            yyerror(this->loc,"continue outside of loop");
        if (! st.lookupLoop((id ? id->getName() : "" ))) 
            yyerror(this->loc,"invalid name of continue");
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
        std::cout << "sem skip" << std::endl;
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
        std::cout << "sem return" << std::endl;
        SymbolType s = st.getCurrentFuncRetType();
        if (expr != nullptr) {
            // πρεπει να χei το type της συναρτησης που την καλεσε
            // To scope θα κλεινει με το τελος του block.
            if (s == TYPE_UNDEFINED) yyerror(this->loc,"Return outside of function");
            expr->type_check(s);
        }
        else 
            if (s != TYPE_VOID) 
                yyerror(this->loc,"Non-void function must return a value");
    }
private:
    Expr *expr;
};

// stuck here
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
        std::cout << "getListOfTypes in commaexpr called" << std::endl;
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
        std::cout << "sem const char: " << ch << std::endl;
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
        std::cout << "sem const bool true or false" << std::endl;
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
        std::cout << "sem binop" << std::endl;
        // calls sem from Const_int
        left->sem();
        right->sem();
        SymbolType lType = left->getType();
        SymbolType rType = right->getType();

        if (lType != rType) {
            std::string msg = "Type mismatch in binary operation Left has type " + debugTypeStr(lType) +
                " while Right has type " + debugTypeStr(rType); 
            yyerror(this->loc,msg.c_str());
        }

        if (op[0] == '&' || op[0] == '|') 
            if (lType == TYPE_INT)
                yyerror(this->loc,"expected byte on logical op");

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
        std::cout << "sem unop" << std::endl;

        switch (op[0])
        {
        case '+': case '-': {
            expr->type_check(TYPE_INT);
            expr_type = TYPE_INT;
            break;
        }
        case '!': {
            expr->type_check(TYPE_BYTE); // the char for true or false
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
        std::cout << "sem procall: " << id->getName() << std::endl;
        std::string name = id->getName();
        SymbolEntry *se = st.lookup(name);
        if (!se) 
            yyerror(this->loc,("Called undefinded function " + id->getName() + "\n").c_str());
        if (se->sType != TYPE_FUNC)
            yyerror(this->loc,("Called object " + id->getName() + " is not a function\n").c_str());
        std::vector<SymbolType> p;
        if (expr)
            p = expr->getListOfTypes();
        if (!st.paramMatch(name,p)) {
            std::string error_msg = "Parameter mismatch expected " + printVector(st.getParams(name))
                    + " and got " + printVector(p) + "\n";
            yyerror(this->loc,error_msg.c_str());
        }
    }
private:
    LValue *id;
    CommaExpr *expr;
};


class FunCall: public Expr {
public:    
    //FunCall(char* s, CommaExpr *e) : id(s), expr(e)  {}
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
    // Do i need to do something for ret type?????(propably is done)
    virtual void sem() override {
        std::cout << "sem func call: " << id->getName() << std::endl;
        std::string name = id->getName();
        SymbolEntry *se = st.lookup(name);
        if (!se) 
            yyerror(this->loc,("Called undefinded function " + id->getName() + "\n").c_str());
        if (se->sType != TYPE_FUNC)
            yyerror(this->loc,("Called object " + id->getName() + " is not a function\n").c_str());
        std::vector<SymbolType> p;
        if (expr)
            p = expr->getListOfTypes();
        if (!st.paramMatch(name,p)) {
            std::string error_msg = "Parameter mismatch expected " + printVector(st.getParams(name))
                    + " and got " + printVector(p) + "\n";
            yyerror(this->loc,error_msg.c_str());
        }          
    }
private:
    LValue *id;
    CommaExpr *expr;
    
};


#endif
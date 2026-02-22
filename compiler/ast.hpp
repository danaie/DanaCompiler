#ifndef __AST__HPP__
#define __AST__HPP__

#pragma once

#include <iostream>
#include <sstream>
#include <vector>
#include <utility>
#include <unordered_map>
#include <typeinfo>
#include "symbol.hpp"
#include "errors.hpp"
#include "location.hpp"
#include "lexer.hpp"

#include <llvm/IR/IRBuilder.h>
#include <llvm/IR/LegacyPassManager.h>
#include <llvm/IR/Module.h>
#include <llvm/IR/Value.h>
#include <llvm/IR/Verifier.h>
#include <llvm/Support/raw_ostream.h>
#include <llvm/Support/Alignment.h>
#include <llvm/Transforms/Scalar.h>
#include <llvm/Transforms/Scalar/GVN.h>
#include <llvm/Transforms/InstCombine/InstCombine.h>

#include "llvm/Transforms/Scalar.h"
#include "llvm/Transforms/Scalar/ADCE.h"

#include <llvm/Passes/PassBuilder.h>
#include <llvm/Passes/PassPlugin.h>
#include <llvm/IR/IRPrintingPasses.h>
#include <llvm/MC/TargetRegistry.h>

#include <llvm/IR/LLVMContext.h>
#include <llvm/Transforms/Utils.h>
#include <llvm/Support/TargetSelect.h>
#include <llvm/TargetParser/Host.h>
#include <llvm/Target/TargetMachine.h>
#include <llvm/Target/TargetOptions.h>
#include <llvm/Support/FileSystem.h>
#include <llvm/IR/DerivedTypes.h>
#include <llvm/IR/Function.h>
#include <llvm/IR/Constants.h>
#include <llvm/IR/Type.h>
#include <llvm/IR/CallingConv.h>
#include <memory>

#include <llvm/TargetParser/Host.h>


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
    virtual llvm::Value* codegen() {return nullptr;}

   void llvm_compile_and_dump(int optimize) {
    DEBUG_LOG("[LLVM] START");

    // initialize targets
    // what CPU architecture it is running on
    llvm::InitializeNativeTarget();

    // assembly emission subsystem.
    // sets up the tools LLVM needs to format and print 
    // generated machine instructions as human-readable assembly language strings.
    llvm::InitializeNativeTargetAsmPrinter();

    // assembly reading subsystem
    // sets up the parser that reads human-readable assembly language strings 
    // and translates them into LLVM's internal machine instruction representation
    llvm::InitializeNativeTargetAsmParser();

    // set up core container for code
    TheModule = std::make_unique<llvm::Module>("dana program", TheContext);

    // TargetTriple -> describes the exact CPU architecture, vendor, and operating system.
    std::string TargetTriple = llvm::sys::getDefaultTargetTriple();
    TheModule->setTargetTriple(TargetTriple);

    std::string Error;
    const llvm::Target *Target = llvm::TargetRegistry::lookupTarget(TargetTriple, Error);
    if (!Target) {
        std::cerr << "Failed to find target: " << Error << std::endl;
        std::exit(1);
    }

    // Configuring the Target Machine and Memory
    llvm::TargetOptions opt;
    auto RM = llvm::Reloc::Model::PIC_; // or llvm::Reloc::Model::Static

    // Aggressive Optimization requirement
    llvm::CodeGenOptLevel OptLevel = (optimize == 2) ? llvm::CodeGenOptLevel::Aggressive : llvm::CodeGenOptLevel::Default;
    std::unique_ptr<llvm::TargetMachine> TM(Target->createTargetMachine(TargetTriple, "generic", "", opt, RM, std::nullopt, OptLevel));
    
    // THIS SHOULD BE HERE ?? BUT CRASHES ....
    // TheModule->setDataLayout(TM->createDataLayout());

    // OPTIMIZATION PIPELINE
    // FunctionPassManager -> runs optimization passes on one function at a time
    TheFPM = std::make_unique<llvm::legacy::FunctionPassManager>(TheModule.get());
    // LEVEL 1 OF OPTIMIZATION
    if (optimize != 0) {
        DEBUG_LOG("LEVEL 1 OPT RUNNING");

        // takes variables allocated in memory and promotes them to live in fast CPU registers instead
        TheFPM->add(llvm::createSROAPass());

        // "peephole" optimizer -> looks for simple patterns it can combine or reduce
        TheFPM->add(llvm::createInstructionCombiningPass());

        // reorders associative mathematical expressions
        TheFPM->add(llvm::createReassociatePass());

        // Global Value NumberinG -> analyzes the code to find redundant calculations or repeated memory loads and eliminates them
        TheFPM->add(llvm::createGVNPass());

        // Simplifies the Control Flow Graph
        TheFPM->add(llvm::createCFGSimplificationPass());

        // Optimizes recursive function calls (Control Flow)
        TheFPM->add(llvm::createTailCallEliminationPass());
    }
    TheFPM->doInitialization();

    // stl
    declarestd();

    // system exit function
    TheExit = llvm::cast<llvm::Function>(
        TheModule->getOrInsertFunction(
            "exit",
            llvm::FunctionType::get(llvm::Type::getVoidTy(TheContext), { i32 }, false)
        ).getCallee()
    );

    TheExit->setDoesNotReturn();
    llvm::Constant* strConst =
        llvm::ConstantDataArray::getString(
                TheContext,
                "\033[1;31mRuntime Error\033[0m Condition in if/elif must be CONDITIONAL BYTE\n", 
                true);

    CondError = new llvm::GlobalVariable(
                *TheModule,
                strConst->getType(),          
                true,                         
                llvm::GlobalValue::PrivateLinkage,
                strConst,
                ".str"
            );

    // START AST CODEGEN
    // The top-level function must be named "__program_start" (HARD-CODED ENTRY POINT)
    codegen();

    llvm::FunctionType *MainFuncType = llvm::FunctionType::get(llvm::Type::getInt32Ty(TheContext), false);
    llvm::Function *MainFunc = llvm::Function::Create(MainFuncType, llvm::Function::ExternalLinkage,"main", TheModule.get());
    llvm::BasicBlock *EntryBB =llvm::BasicBlock::Create(TheContext, "entry", MainFunc);
    Builder.SetInsertPoint(EntryBB);
    llvm::Function *ProgramEntry = TheModule->getFunction("__program_start");
    if (ProgramEntry) {
        llvm::Value *NullLink = llvm::ConstantPointerNull::get(llvm::PointerType::getUnqual(TheContext));
        Builder.CreateCall(ProgramEntry, { NullLink });
    } else {
        std::cerr << "Warning: Could not find __program_start in the module! The wrapper will be empty." << std::endl;
    }
    Builder.CreateRet(llvm::ConstantInt::get(llvm::Type::getInt32Ty(TheContext),0));
    bool bad = llvm::verifyModule(*TheModule, &llvm::errs());
    if (bad) {
        std::cerr << "The IR is bad!" << std::endl;
        std::exit(1);
    }

    // LEVEL 2 OF OPTIMIZATION
    if (optimize == 2) {
        DEBUG_LOG("LEVEL 2 OPT RUNNING");

        TheModule->setDataLayout(TM->createDataLayout());
        llvm::legacy::PassManager Passes;

        Passes.add(llvm::createSROAPass());

        // NOT FOR LLVM 18 :(
        // Passes.add(llvm::createAggressiveDCEPass());

        // performs algebraic simplifications and bit-twiddling optimizations
        Passes.add(llvm::createInstructionCombiningPass());

        // shifts constants together so they can be evaluated at compile time rather than at runtime
        Passes.add(llvm::createReassociatePass());

        // eliminates redundant calculations and memory loads
        Passes.add(llvm::createGVNPass());

        // cleans up Control Flow Graph
        Passes.add(llvm::createCFGSimplificationPass());
        Passes.run(*TheModule);

        // emit object file (register allocation happens here)
        std::error_code EC;
        llvm::raw_fd_ostream dest("output.o", EC, llvm::sys::fs::OF_None);

        llvm::legacy::PassManager codegen_pass;

        if (TM->addPassesToEmitFile(
                codegen_pass,
                dest,
                nullptr,
                llvm::CodeGenFileType::ObjectFile)) {
            std::cerr << "TargetMachine can't emit object file\n";
        } else {
            codegen_pass.run(*TheModule);
            dest.flush();
        }
    }

    // Print out the IR.
    TheModule->print(llvm::outs(), nullptr);
}
  protected:
  // Global LLVM variables related to the LLVM suite.
  static llvm::LLVMContext TheContext;
  static llvm::IRBuilder<> Builder;
  static std::unique_ptr<llvm::Module> TheModule;
  static std::unique_ptr<llvm::legacy::FunctionPassManager> TheFPM;

  // Global LLVM variables related to the generated code.
  static llvm::Function *TheWriteInteger;
  static llvm::Function *TheWriteByte;
  static llvm::Function *TheWriteChar;
  static llvm::Function *TheWriteString;
  static llvm::Function *TheReadInteger;
  static llvm::Function *TheReadByte;
  static llvm::Function *TheReadChar;
  static llvm::Function *TheReadString;
  static llvm::Function *TheExtend;
  static llvm::Function *TheShrink;
  static llvm::Function *TheStrlen;
  static llvm::Function *TheStrcmp;
  static llvm::Function *TheStrcpy;
  static llvm::Function *TheStrcat;
  static llvm::Function *TheExit;

  static llvm::Value *CondError;
                

  // For static link
  static llvm::StructType* currentFrameType;
  static llvm::StructType* parentFrameType;
  static llvm::AllocaInst* currentFrameAlloca;
  static std::unordered_map<llvm::StructType*,llvm::StructType*> parentFrameMap;
  static int currentDepth;

  // Useful LLVM types.
  static llvm::Type *i1;
  static llvm::Type *i8;
  static llvm::Type *i32;
  static llvm::Type *i64;

  // Useful LLVM helper functions.
  llvm::ConstantInt* c1(char c) const {
    return llvm::ConstantInt::get(TheContext, llvm::APInt(1, c, true));
  }
  llvm::ConstantInt* c8(char c) const {
    return llvm::ConstantInt::get(TheContext, llvm::APInt(8, c, true));
  }
  llvm::ConstantInt* c32(int n) const {
    return llvm::ConstantInt::get(TheContext, llvm::APInt(32, n, true));
  }
  llvm::ConstantInt* c64(int n) const {
    return llvm::ConstantInt::get(TheContext, llvm::APInt(64, n, true));
  }

  //runtime lib
  static const std::unordered_map<std::string, std::string> runtimeMap;

private:
    void declarestd() {
        auto i8PtrTy = llvm::PointerType::get(i8, 0);
        auto voidTy = llvm::Type::getVoidTy(TheContext);
        // writeInteger(int)
        TheWriteInteger = llvm::cast<llvm::Function>(
            TheModule->getOrInsertFunction(
                "__dana_writeInteger",
                llvm::FunctionType::get(voidTy, {i32}, false)
            ).getCallee()
        );
        // writeByte(byte)
        TheWriteByte = llvm::cast<llvm::Function>(
            TheModule->getOrInsertFunction(
                "__dana_writeByte",
                llvm::FunctionType::get(voidTy, {i8}, false)
            ).getCallee()
        );
        // writeChar(byte)
        TheWriteChar = llvm::cast<llvm::Function>(
            TheModule->getOrInsertFunction(
                "__dana_writeChar",
                llvm::FunctionType::get(voidTy, {i8}, false)
            ).getCallee()
        );
        // writeString(byte[])
        TheWriteString = llvm::cast<llvm::Function>(
            TheModule->getOrInsertFunction(
                "__dana_writeString",
                llvm::FunctionType::get(voidTy, {i8PtrTy}, false)
            ).getCallee()
        );
        // readInteger() -> int
        TheReadInteger = llvm::cast<llvm::Function>(
            TheModule->getOrInsertFunction(
                "__dana_readInteger",
                llvm::FunctionType::get(i32, {}, false)
            ).getCallee()
        );
        // readByte() -> byte
        TheReadByte = llvm::cast<llvm::Function>(
            TheModule->getOrInsertFunction(
                "__dana_readByte",
                llvm::FunctionType::get(i8, {}, false)
            ).getCallee()
        );
        // readChar() -> byte
        TheReadChar = llvm::cast<llvm::Function>(
            TheModule->getOrInsertFunction(
                "__dana_readChar",
                llvm::FunctionType::get(i8, {}, false)
            ).getCallee()
        );
        // readString(int, byte[])
        TheReadString = llvm::cast<llvm::Function>(
            TheModule->getOrInsertFunction(
                "__dana_readString",
                llvm::FunctionType::get(voidTy, {i32, i8PtrTy}, false)
            ).getCallee()
        );
        // extend(byte) -> int
        TheExtend = llvm::cast<llvm::Function>(
            TheModule->getOrInsertFunction(
                "__dana_extend",
                llvm::FunctionType::get(i32, {i8}, false)
            ).getCallee()
        );
        // shrink(int) -> byte
        TheShrink = llvm::cast<llvm::Function>(
            TheModule->getOrInsertFunction(
                "__dana_shrink",
                llvm::FunctionType::get(i8, {i32}, false)
            ).getCallee()
        );
        // strlen(byte[]) -> int
        TheStrlen = llvm::cast<llvm::Function>(
            TheModule->getOrInsertFunction(
                "__dana_strlen",
                llvm::FunctionType::get(i32, {i8PtrTy}, false)
            ).getCallee()
        );
        // strcmp(byte[], byte[]) -> int
        TheStrcmp = llvm::cast<llvm::Function>(
            TheModule->getOrInsertFunction(
                "__dana_strcmp",
                llvm::FunctionType::get(i32, {i8PtrTy, i8PtrTy}, false)
            ).getCallee()
        );
        // strcpy(byte[], byte[])
        TheStrcpy = llvm::cast<llvm::Function>(
            TheModule->getOrInsertFunction(
                "__dana_strcpy",
                llvm::FunctionType::get(voidTy, {i8PtrTy, i8PtrTy}, false)
            ).getCallee()
        );
        // strcat(byte[], byte[])
        TheStrcat = llvm::cast<llvm::Function>(
            TheModule->getOrInsertFunction(
                "__dana_strcat",
                llvm::FunctionType::get(voidTy, {i8PtrTy, i8PtrTy}, false)
            ).getCallee()
        );
    }
};

inline std::ostream & operator<< (std::ostream &out, const AST &ast) {
    ast.print(out);
    return out;
 };

class Stmt: public AST {
public:
    Stmt(const Location& l) : AST(l) {}

};

class Expr: public AST {
public:
  Expr(const Location &l) : AST(l) {}
  void type_check(SymbolType t) {
    sem();
    DEBUG_LOG("t has type " << t.st << "and dim " << t.dim << "and ref " << t.isRef);
    DEBUG_LOG("expr has type " << expr_type.st << "and dim " << expr_type.dim << "and ref " << expr_type.isRef);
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
            oss << "Type mismatch. Expected BYTE"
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
    void type_check_bool_const(SymbolType t) {
        sem(); 
        bool expr_is_bool_like = (expr_type.st == TYPE_BYTE && expr_type.dim == -1) || expr_type.st == TYPE_BOOL;
        bool expected_is_bool_like = (t.st == TYPE_BYTE && t.dim == -1) || t.st == TYPE_BOOL;

        if (expr_is_bool_like) {
            if (!expected_is_bool_like) {
                std::ostringstream oss;
                oss << "Type mismatch! Expected " << t
                    << " and got " << expr_type << std::endl;
                semantic_error(this->loc, oss.str());
            }
        } else if (expr_type != t) {
            std::ostringstream oss;
            oss << "Type mismatch! Expected " << t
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
    int getArrayDim() { return arrayDim; }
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
    std::vector<Expr*> getVecWithDimSizes() { return dimSizes; }

    // returns a pointer that points to the location of current lvalue location.
    virtual llvm::Value* getPointer() {
        if (isString) {
            if (!strGlobal) {
                std::string processed = unescapeString(var);
                llvm::Constant* strConst =
                    llvm::ConstantDataArray::getString(TheContext, processed, true);

                strGlobal = new llvm::GlobalVariable(
                    *TheModule,
                    strConst->getType(),          
                    true,                         
                    llvm::GlobalValue::PrivateLinkage,
                    strConst,
                    ".str"
                );
            }
            return strGlobal; // pointer to array
        }
        DEBUG_LOG("[LVALUE LOOKUP] Searching for variable: '" << var << "' from Scope Depth: " << currentDepth);
        SymbolEntry* e = st.lookup(var);
        DEBUG_LOG("[LVALUE FOUND] '" << var << "' belongs to Scope Depth: " << e->depth << " | Frame Index: " << e->frameIndex << " | LLVM Name: " << (e->llvmVal ? e->llvmVal->getName().str() : "NULL_POINTER"));
        llvm::Value* framePtr = currentFrameAlloca;
        llvm::StructType* frameType = currentFrameType;

        int depthDiff = currentDepth - e->depth;
        // walk static link
        for (int i = 0; i < depthDiff; i++) {
            llvm::Value* parentPtr =
                Builder.CreateStructGEP(
                    frameType,
                    framePtr,
                    0);

            framePtr =
                Builder.CreateLoad(
                    parentFrameMap[frameType]->getPointerTo(),
                    parentPtr);

            frameType = parentFrameMap[frameType]; 
        }

        // now access field
        llvm::Value* gep = Builder.CreateStructGEP(e->frameType,framePtr,e->frameIndex);
        
        llvm::Type* fieldTy = e->frameType->getElementType(e->frameIndex);
        if (fieldTy->isPointerTy()) {
            return Builder.CreateLoad(llvm::PointerType::getUnqual(TheContext), gep, var + "_loaded");
        }
        return gep;
    }

    virtual llvm::Value* codegen() override {
        llvm::Value* addr = getPointer();

        if (expr_type.dim > 0) {
            return addr;
        }

        llvm::Type* elemTy = (expr_type.st == TYPE_INT) ? i32 : i8;
        return Builder.CreateLoad(elemTy, addr, var.c_str());
    }
    virtual std::string getName() { return var; }


protected: 
    int arrayDim; // SIZE OF dimSizes
    std::string var;
    bool isString;
    std::vector<Expr*> dimSizes; // ΜΕΓΕΘΟΣ ΚΑΘΕ DIMENTION TOY ΠΙΝΑΚΑ
    llvm::GlobalVariable* strGlobal = nullptr; // per string literal
private:
    std::string unescapeString(const std::string& input) {
        std::string result;
        for (size_t i = 0; i < input.size(); ++i) {
            if (input[i] == '\\' && i + 1 < input.size()) {
                char next = input[i + 1];
                switch (next) {
                    case 'n': result += '\n'; break;
                    case 't': result += '\t'; break;
                    case '\\': result += '\\'; break;
                    case '"': result += '"'; break;
                    case '0': result += '\0'; break;
                    default:
                        result += next; // unknown escape, keep literal
                        break;
                }
                ++i; // skip escaped char
            } else {
                result += input[i];
            }
        }
        return result;
    }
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
    virtual std::string getName() override {
        return lv->getName();
    }
    virtual llvm::Value* getPointer() override {
        llvm::Value* basePtr = lv->getPointer(); 
        llvm::Value* indexVal = size->codegen();

        llvm::Type* elemType = nullptr;
        if (expr_type.st == TYPE_INT) elemType = i32;
        else if (expr_type.st == TYPE_BYTE) elemType = i8;

        if (indexVal->getType()->isIntegerTy(8)) {
            indexVal = Builder.CreateZExt(indexVal, i32);
        }
        std::string var = lv->getName();
        DEBUG_LOG("[LVALUE CALL LOOKUP] Searching for variable: '" << var << "' from Scope Depth: " << currentDepth);
        SymbolEntry* e = st.lookup(var);
        DEBUG_LOG("[LVALUE CALL FOUND] '" << var << "' belongs to Scope Depth: " << e->depth << " | Frame Index: " << e->frameIndex << " | LLVM Name: " << (e->llvmVal ? e->llvmVal->getName().str() : "NULL_POINTER"));
        
        // multidimensional array -> calculate the row jump
        if (e != nullptr && !e->multi_array_dim_list.empty()) {
            int multiplier = 1;
            int dimsLeft = expr_type.dim;
            int totalDims = e->multi_array_dim_list.size();

            // multiply the sizes of the inner dimensions.
            for (int i = totalDims - dimsLeft; i < totalDims; i++) {
                multiplier *= e->multi_array_dim_list[i];
            }

            // apply multiplier to the index
            if (multiplier > 1) {
                llvm::Value* multVal = llvm::ConstantInt::get(TheContext, llvm::APInt(32, multiplier, true));
                indexVal = Builder.CreateMul(indexVal, multVal, "dynamic_row_jump");
            }
        }
        
        return Builder.CreateInBoundsGEP(elemType, basePtr, indexVal, "arrayidx");
    }

    virtual llvm::Value* codegen() override {
        llvm::Value* elementPtr = getPointer();

        if (expr_type.dim == 0) {
            llvm::Type* elemType = nullptr;
            if (expr_type.st == TYPE_INT) elemType = i32;
            else if (expr_type.st == TYPE_BYTE) elemType = i8;
            return Builder.CreateLoad(elemType, elementPtr, "loadtmp");
        } 
        else {
            return elementPtr; 
        }
    }

private:
    LValue *lv;
    Expr *size;
};

class Const_int: public Expr {
public:
    Const_int(const Location& l, int n): Expr(l), num(n) {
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
    virtual llvm::Value* codegen() override {
        return c32(num);
    }
    int getValue() const { return num; }
private:
    int num;
};

class IdList : public AST {
public:
    IdList(const Location& l, LValue *s):  AST(l), ids() {ids.push_back(s);}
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
    virtual llvm::Value* codegen() override {
        for (size_t i = 0; i < ids.size(); ++i) {
            ids[i]->codegen();
        }
        return nullptr;
    }
private:
    std::vector<LValue*> ids;
};

class ConstIntPlus: public Expr {
public:
    ConstIntPlus(const Location& l, Const_int n): Expr(l), nums()  { 
        nums.push_back(n); 
    }
    ~ConstIntPlus() {}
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
    int getSizeOfConstIntPlus() { return nums.size(); }
    virtual void sem() override {
        DEBUG_LOG("sem ConstIntPlus");
        for (size_t i = 0; i < nums.size(); ++i) {
            nums[i].type_check(SymbolType(TYPE_INT, 0));
        }
    }
    virtual llvm::Value* codegen() override {
        DEBUG_LOG("[LLVM]: CODEGEN CONST INT PLUS");
        for (size_t i = 0; i < nums.size(); ++i) {
            nums[i].codegen();
        }
        return nullptr;
    }
    std::vector<int> getValues() const {
        std::vector<int> vals;
        for (size_t i = 0; i < nums.size(); ++i) {
            vals.push_back(nums[i].getValue()); 
        }
        return vals;
    }
private:
    std::vector<Const_int> nums;
};

class Type: public AST {
public:
    Type(const Location& l, DataType d, ConstIntPlus *c = nullptr) : AST(l), type(d), nums(c){
        if (c) 
            numDims = c->getSizeOfConstIntPlus();
        else 
            numDims = 0;
    }
    ~Type() { 
        delete nums; 
    }
    
    DataType getDataType() { return type; }
    ConstIntPlus* getNums() { return nums; }
    int getnumberofDims() { return numDims; }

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
            numDims = c->getSizeOfConstIntPlus() +1;
        else 
            numDims = 1;
    }
    
    // fpar_type can be type
    // fpar_type -> for code gen all we need is llvm type and handle references
    FParType(const Location& l, Type *t) : AST(l), data_type(t->getDataType()), isRef(false), dim(t->getNums()) , numDims(t->getnumberofDims()){}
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
        DEBUG_LOG("sem fParType: ");
        stypeofFParType = DataTypeToSymbolType(data_type);
        stypeofFParType.dim = numDims;
        stypeofFParType.isRef = isRef;
    } 
    SymbolType getType() { return stypeofFParType; }
    int getNumDims() { return numDims; }
    
    ConstIntPlus* getNums() { return dim; }

    llvm::Type* getLLVMType(llvm::LLVMContext &TheContext) {
        llvm::Type *BaseTy = nullptr;

        switch (data_type) {
            case TYPE_int:
                BaseTy = llvm::Type::getInt32Ty(TheContext); 
                break;
            case TYPE_byte:
                BaseTy = llvm::Type::getInt8Ty(TheContext); 
                break;
            case TYPE_void:
                BaseTy = llvm::Type::getVoidTy(TheContext); 
                break;
            default:
                return nullptr; // we have sem , this will never happen (hopefully)
        }

        // Arrays and References -> pointer to the value.
        if (isRef || numDims > 0) {
            return llvm::PointerType::getUnqual(BaseTy);
        }

        return BaseTy;
}

private:
    DataType data_type;
    bool isRef;
    ConstIntPlus *dim;
    int numDims;
    SymbolType stypeofFParType;
};

// fpar def -> for code gen we need a vector of llvm types
class FParDef : public AST {
public:
    FParDef(const Location& l, IdList *i, FParType *f = nullptr) : AST(l), id_list(i), fpar_type(f) {}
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
            DEBUG_LOG("st.insert in fpardef getListTypeOfParam: " << id->getName());
            if (!st.insert(id->getName(), SymbolEntry(stype))) 
                semantic_error(this->loc,(std::string("Duplicate declaration ") + id->getName() + "\n").c_str());
            ret.push_back(stype);           
        } 
        return ret;
    }
    // anti gia codegen
    // "x, y : int" -> {i32, i32}
    std::vector<llvm::Type*> getLLVMfparTypes() {
        std::vector<llvm::Type*> ret;
        llvm::Type *llvmFparType = fpar_type->getLLVMType(TheContext); 
        for (LValue* _ : *id_list) {
            ret.push_back(llvmFparType);
        }
        return ret;
    }

    // returns vector with param names
    std::vector<std::string> getParamNames() {
        std::vector<std::string> names;
        for (LValue* id : *id_list) {
            names.push_back(id->getName());
        }
        return names;
    }
    std::vector<SymbolType> getParamTypesForCG() {
        std::vector<SymbolType> ret;
        SymbolType stype;
        
        if (fpar_type) {
            stype = fpar_type->getType();
        } else {
            stype = SymbolType(TYPE_UNDEFINED, 0, false);
        }
        
        for (LValue* _ : *id_list) {
            ret.push_back(stype);           
        } 
        return ret;
    }
    // Returns the dimension sizes for every parameter in this definition
    std::vector<std::vector<int>> getParamDimLists() {
        std::vector<std::vector<int>> ret;
        std::vector<int> sizes;
        
        if (fpar_type != nullptr) {
            if (fpar_type->getNumDims() > 0 && fpar_type->getNums() != nullptr) {
                sizes = fpar_type->getNums()->getValues();
            }
            
            while (sizes.size() < fpar_type->getNumDims()) {
                sizes.insert(sizes.begin(), -1);
            }
        }
        
        for (LValue* _ : *id_list) {
            ret.push_back(sizes);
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
        DEBUG_LOG("called getVectorOfParams in param section ");
        std::vector<SymbolType> ret;
        std::vector<SymbolType> i;
        for (auto fpardef : params) {
            i = fpardef->getListTypeOfParam();            
            ret.insert(ret.end(), i.begin(), i.end());  
        }
        return ret;
    }
    // full vector of llvm param types
    std::vector<llvm::Type*> getLLVMparamTypes() {
        std::vector<llvm::Type*> ret;
        for (auto fpardef : params) {
            std::vector<llvm::Type*> i = fpardef->getLLVMfparTypes();          
            ret.insert(ret.end(), i.begin(), i.end());  
        }
        return ret;
    }
    // complete list of params names for later alloca
    std::vector<std::string> getParamNames() {
        std::vector<std::string> ret;
        for (auto fpardef : params) {
            std::vector<std::string> paramNames = fpardef->getParamNames();
            ret.insert(ret.end(), paramNames.begin(), paramNames.end());
        }
        return ret;
    }
    std::vector<SymbolType> getParamTypesForCG() {
        std::vector<SymbolType> allTypes;
        
        for (auto fpardef : params) {
            std::vector<SymbolType> types = fpardef->getParamTypesForCG();
            allTypes.insert(allTypes.end(), types.begin(), types.end());
        }
        return allTypes;
    }
    std::vector<std::vector<int>> getParamDimLists() {
        std::vector<std::vector<int>> allSizes;
        if (params.empty()) {
            return allSizes; 
        }
        for (FParDef* def : params) {
            std::vector<std::vector<int>> sizes = def->getParamDimLists();
            allSizes.insert(allSizes.end(), sizes.begin(), sizes.end());
        }
        return allSizes;
    }
private:
    std::vector<FParDef*> params;
};

// HERE WE CREATE THE LLVM FUNCTION
class Header: public AST {
public:
    Header(const Location& l, LValue *i,DataType d, ParamSection * p) : AST(l),id(i), data_type(d), params(p) {}
    Header(const Location& l, LValue *i, ParamSection * p) : AST(l), id(i), params(p) {}
    Header(const Location& l, LValue *i,DataType d) : AST(l), id(i), data_type(d) {}
    Header(const Location& l, LValue *i) : AST(l), id(i) {}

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
        DEBUG_LOG("sem header " << id->getName());
        std::string name = id->getName();
        SymbolType retType = DataTypeToSymbolType(data_type);
         if (!st.insert(name, SymbolEntry(TYPE_FUNC, retType))) 
                semantic_error(this->loc,(std::string("Duplicate declaration ") + id->getName() + "\n").c_str());
        st.openScope();
        if (params != nullptr) {
            // (int, int, int, byte, byte, ...)
            std::vector<SymbolType> p = params->getVectorOfParams();
            st.openFunc(name,p,retType) ;
        } 
        else      
            st.openFunc(name,retType);   
    }
    
    ~Header() { delete id; delete params; }
    
    // function inherits from value in llvm
    virtual llvm::Function* codegen() override {
        DEBUG_LOG("[LLVM]: CODEGEN HEADER");
        // type of params
        std::vector<llvm::Type*> ArgTypes;
        if (params != nullptr) {
            ArgTypes = params->getLLVMparamTypes();
        }
        // prepare return Type
        llvm::Type *RetType = nullptr;
        switch (data_type) {
            case TYPE_int:
                RetType = llvm::Type::getInt32Ty(TheContext);
                break;
            case TYPE_byte:
                RetType = llvm::Type::getInt8Ty(TheContext);
                break;
            case TYPE_void:
            default:
                RetType = llvm::Type::getVoidTy(TheContext);
                break;
        }
        // Function Type
        std::vector<llvm::Type*> FinalArgs;
        // static link parameter (parent frame pointer)
        if (currentFrameType != nullptr) {
            FinalArgs.push_back(currentFrameType->getPointerTo());
        } else {
            FinalArgs.push_back(llvm::PointerType::getUnqual(i8)); // for global level
        }
        // normal parameters
        FinalArgs.insert(FinalArgs.end(), ArgTypes.begin(), ArgTypes.end());
        llvm::FunctionType *functiontype =
            llvm::FunctionType::get(RetType, FinalArgs, false);

        std::string name = id->getName();
        SymbolEntry* se = st.lookup(name);
        llvm::Function *func = nullptr;
        bool isdef = false;

        if (se != nullptr && se->depth == currentDepth) {
            // function found inside st and in the same scope.
            // if it is a duplicate name function sem would crash.
            // either decl or func_def of a decl. 
            if (se->isDecl && se->llvmVal == nullptr) { // head called by decl
                DEBUG_LOG("[LLVM]: Filling in forward declaration for: " << name);
                func = llvm::Function::Create(functiontype, llvm::Function::ExternalLinkage, name, TheModule.get());
                // add the rest on st
                se->llvmVal = func;
                se->sType = TYPE_FUNC;
                se->retType = DataTypeToSymbolType(data_type);
                se->kind = SYM_FUNC;
                se->llvmFuncName = func->getName().str();
                se->frameType = currentFrameType;
                se->depth = currentDepth;

            } else {
                // it's not decl. have to be func_def of a decl!
                DEBUG_LOG("[LLVM]: Re-using existing declaration for: " << name);
                func = llvm::cast<llvm::Function>(se->llvmVal);
                // decl fullfilled . no more decl
                se->isDecl = false;
                st.openScope();
                isdef = true;
            }
        } else { // a simple func def!

            func = llvm::Function::Create(functiontype, llvm::Function::ExternalLinkage, name, TheModule.get());
            // SYMBOL TABLE ENTRY
            std::string name = id->getName();
            SymbolType retType = DataTypeToSymbolType(data_type);
            SymbolEntry se = SymbolEntry(TYPE_FUNC, retType, SYM_FUNC, -1, -1);
            se.frameType = currentFrameType;
            se.llvmVal = func;
            se.llvmFuncName = func->getName().str();
            DEBUG_LOG("[ST INSERT] Defined function: '" << name << "' at Scope Depth: " << currentDepth << " | LLVM Internal Name: " << func->getName().str());
            st.insert(name, se);
            st.openScope();
            isdef = true;
        }
        // add params names in all cases
        if (isdef)
            if (params != nullptr) {
                std::vector<std::string> paramNames = params->getParamNames();
                auto argIt = func->arg_begin();
                if (argIt != func->arg_end()) {
                    argIt->setName("static_link");
                    argIt++; // skip static link
                }
                int i = 0;
                for (; argIt != func->arg_end(); ++argIt) {
                    if (i < paramNames.size()) {
                        argIt->setName(paramNames[i]);  
                        i++;
                    }
                } 
            }
        return func;
    }

ParamSection* getParams() { return params; }
std::string getFuncName() { return id->getName(); }

private:
    LValue *id;
    DataType data_type = TYPE_void;
    ParamSection *params = nullptr;
};

// list of local defs
class LocalDefPlus: public LocalDef {
public:
    LocalDefPlus(const Location& loc, LocalDef *l) : LocalDef(loc), def_list() { 
        def_list.push_back(l); 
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
        DEBUG_LOG("sem localdefplus");
        for (LocalDef *def : def_list) {
            def->sem();
        }
    }

    virtual llvm::Value* codegen() override {
        DEBUG_LOG("[LLVM]: CODEGEN LOCAL DEF PLUS");
        for (LocalDef *def : def_list) {
            def->codegen();
        }
        return nullptr;
    }
private:
    std::vector<LocalDef*> def_list;
};

class Block: public Stmt {
public:
    Block(const Location& l) : Stmt(l), stmt_list() {}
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
        DEBUG_LOG("sem block");
        for (Stmt *s : stmt_list) 
            s->sem();
    }

    virtual llvm::Value* codegen() override {
        DEBUG_LOG("[LLVM]: CODEGEN BLOCK");
        for (Stmt *s : stmt_list) {
          s->codegen();
          if (Builder.GetInsertBlock()->getTerminator()) {
            break;
          }
        }
        return nullptr;
  }

private:
    std::vector<Stmt *> stmt_list;
};

class FuncDef: public LocalDef {
public:
    FuncDef(const Location& loc, Header *h, Block *b, LocalDefPlus *l=nullptr) : LocalDef(loc), head(h), local_def(l), block(b) {}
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
        DEBUG_LOG("sem funcdef");
        head->sem();
        if (local_def != nullptr)
            local_def->sem();
        block->sem();
        st.closeScope();
        st.closeFunc();
    }

    virtual llvm::Value* codegen() override {
        DEBUG_LOG("[LLVM]: CODEGEN FUNC DEF");
        llvm::BasicBlock *beforeBB = Builder.GetInsertBlock();
        llvm::Function *TheFunction = head->codegen();
        if (!TheFunction) return nullptr;

        // HARD CODE THE PROGRAM'S ENTRY POINT (THE FIRST FUNCTION) 
        if (currentDepth == 0) { 
            TheFunction->setName("__program_start"); 
            TheFunction->setLinkage(llvm::Function::ExternalLinkage); 
        }

        // create func entry
        llvm::BasicBlock *funcBB = llvm::BasicBlock::Create(TheContext, "funcEntry", TheFunction);
        Builder.SetInsertPoint(funcBB);

        // save parent frame info
        llvm::StructType* oldFrameType = currentFrameType;
        llvm::AllocaInst* oldFrameAlloca = currentFrameAlloca;
        int oldDepth = currentDepth;
        currentDepth++;

        // save frame fields
        std::vector<llvm::Type*> frameFields;        
        frameFields.push_back(llvm::PointerType::getUnqual(TheContext));

        // save arg types too
        auto typeIt = TheFunction->arg_begin();
        if (oldDepth > 0 && typeIt != TheFunction->arg_end()) {
            typeIt++; // skip the static link argument
        }
        for (; typeIt != TheFunction->arg_end(); ++typeIt) {
            frameFields.push_back(typeIt->getType());
        }

        // create the struct body
        currentFrameType = llvm::StructType::create(TheContext, TheFunction->getName().str() + "_frame");
        parentFrameMap[currentFrameType] = oldFrameType;
        currentFrameType->setBody(frameFields, false);

        llvm::IRBuilder<> TmpB(funcBB, funcBB->begin());
        currentFrameAlloca = TmpB.CreateAlloca(currentFrameType, nullptr, "frame");

        auto argIt = TheFunction->arg_begin();
        // extract and store the static link
        if (oldDepth > 0 && argIt != TheFunction->arg_end()) {
            llvm::Value* parentFrameArg = &*argIt;
            argIt++; 
            llvm::Value* staticLinkPtr = TmpB.CreateStructGEP(currentFrameType, currentFrameAlloca, 0);
            TmpB.CreateStore(parentFrameArg, staticLinkPtr);
        }

        // normal params -> add them to the frame
        ParamSection *params = head->getParams();
        std::vector<SymbolType> paramTypes;
        std::vector<std::string> paramNames;
        std::vector<std::vector<int>> paramDimLists;
        if (params) {
            paramNames = params->getParamNames();
            paramTypes = params->getParamTypesForCG();
            paramDimLists = params->getParamDimLists();
        }
        unsigned nameIdx = 0;
        unsigned fieldIdx = 1; // 0 is the static link -> parameters start at index 1

        for (; argIt != TheFunction->arg_end(); ++argIt) {
            if (nameIdx >= paramNames.size()) break; 
            
            llvm::Argument &Arg = *argIt;
            std::string ArgName = paramNames[nameIdx];
            Arg.setName(ArgName);
            // save the parameter inside the frame struct 
            llvm::Value *fieldPtr = TmpB.CreateStructGEP(currentFrameType, currentFrameAlloca, fieldIdx, ArgName + "_ptr");
            Builder.CreateStore(&Arg, fieldPtr);
            
            // INSERT PARAMS TO SYMBOL TABLE
            SymbolEntry se;
            se.llvmVal = fieldPtr;
            se.depth = currentDepth;
            se.frameType = currentFrameType;
            se.kind = SYM_VAR;
            se.frameIndex = fieldIdx;
            se.sType = paramTypes[nameIdx];
            se.sType.isRef = Arg.getType()->isPointerTy();
            se.multi_array_dim_list = paramDimLists[nameIdx];
            
            st.insert(ArgName, se);
            fieldIdx++;
            nameIdx++;
        }
        // code gen local defs and block
        if (local_def) {
            local_def->codegen();
        }
        if (block) {
            block->codegen();
        }
        // check for terminator
        llvm::BasicBlock *currentBlock = Builder.GetInsertBlock();
        if (currentBlock && !currentBlock->getTerminator()) {
            if (TheFunction->getReturnType()->isVoidTy()) {
                Builder.CreateRetVoid();
            } else {
                Builder.CreateUnreachable();
            }
        }
        st.closeScope();
        llvm::verifyFunction(*TheFunction);

        // RESTORE STATE
        if (beforeBB) {
            Builder.SetInsertPoint(beforeBB);
        } else {
            Builder.ClearInsertionPoint();
        }
        currentFrameType = oldFrameType;
        currentFrameAlloca = oldFrameAlloca;
        currentDepth = oldDepth;
        return TheFunction; 
    }
private:
    Header *head;
    LocalDefPlus *local_def;
    Block *block;
};

// just calls sem of header
class FuncDecl: public LocalDef {
public:
    FuncDecl(const Location& l, Header *h) : LocalDef(l), head(h) {}
    ~FuncDecl() { delete head; }
    virtual void print(std::ostream &out) const override {
        out << "FuncDecl(";
        head->print(out);
        out << ")";
    }
    virtual void sem() override {
        DEBUG_LOG("sem func decl");
        head->sem();
    }
    virtual llvm::Value* codegen() override {
        DEBUG_LOG("[LLVM]: CODEGEN FUNC DECL");
        std::string funcName = head->getFuncName();
        SymbolEntry se = SymbolEntry();
        se.isDecl = true;
        se.depth = currentDepth;
        st.insert(funcName, se);

        head->codegen();
        return nullptr;
    }
private:
    Header *head;
};

class VarDef: public LocalDef {
public:
    VarDef(const Location& l, IdList *i, Type *t) : LocalDef(l), ids(i), type(t) {
    }
    ~VarDef() { delete ids; delete type; }
    virtual void print(std::ostream &out) const override {
        out << "VarDef(";
        ids->print(out);
        out << ", ";
        type->print(out);
        out << ")";
    }
    Type* getType() const { return type; }
    IdList* getIds() const { return ids; }

    virtual void sem() override {
        DEBUG_LOG("sem var def");
        type->sem();
        for (LValue* i : *ids) {
             if (!st.insert(i->getName(), SymbolEntry(type->getType()))) 
                semantic_error(this->loc,(std::string("Duplicate variable name ") + i->getName() + "\n").c_str());
        }
    }
    virtual llvm::Value* codegen() override {
        DEBUG_LOG("[LLVM]: CODEGEN VAR DEF");
        llvm::Type* llvmTy = nullptr;
        if (type->getDataType() == TYPE_int) llvmTy = i32;
        else if (type->getDataType() == TYPE_byte) llvmTy = i8;

        std::vector<int> sizes;
        if (type->getnumberofDims() > 0 && type->getNums() != nullptr) {
            sizes = type->getNums()->getValues(); 
            for (int j = sizes.size() - 1; j >= 0; j--) {
                llvmTy = llvm::ArrayType::get(llvmTy, sizes[j]);
            }
        }
        
        for (LValue* i : *ids) {
            // add type to frame struct
            std::vector<llvm::Type*> fields = currentFrameType->elements();
            int fieldIndex = fields.size();
            fields.push_back(llvmTy);
            currentFrameType->setBody(fields, false);
            // get pointer to field
            llvm::Value* gep = 
                    Builder.CreateStructGEP(currentFrameType,
                                        currentFrameAlloca,
                                        fieldIndex,
                                        i->getName());

            // store symbol entry
            SymbolEntry entry(type->getType());
            entry.kind = SYM_VAR;
            entry.depth = currentDepth;
            entry.frameIndex = fieldIndex;
            entry.llvmVal = gep;
            entry.frameType = currentFrameType;

            if (!sizes.empty())
                entry.multi_array_dim_list = sizes;

            st.insert(i->getName(), entry);
            DEBUG_LOG("[VAR DEF] Defined variable: '" << i->getName() << "' at Scope Depth: " << currentDepth << " | Frame Index: " << entry.frameIndex << " | LLVM Name: " << entry.llvmVal->getName().str());
        }

        return nullptr;
    }


private:
    IdList *ids;
    Type *type;
};

class Assign: public Stmt {
public:
    Assign(const Location& l, LValue *left, Expr *right): Stmt(l), var(left), expr(right) {}
    ~Assign() { delete expr; delete var;}
    virtual void print(std::ostream &out) const override {
        out << "Assign(";
        var->print(out);
        out << ", ";
        expr->print(out);
        out << ")";
    }
    virtual void sem() override {
        var->sem();
        DEBUG_LOG("sem assign: " << var->getName());
        SymbolType temp = var->getType();
        if (temp.dim >0) {
            semantic_error(loc,"Invalid assignment: Cannot assign an array variable\n");
        }
        expr->type_check_bool(var->getType());
    }

    virtual llvm::Value* codegen() override {
        DEBUG_LOG("[LLVM]: CODEGEN ASSIGN");
        llvm::Value* varPtr = var->getPointer();
        llvm::Value* exprVal = expr->codegen();
        return Builder.CreateStore(exprVal, varPtr);   
    }
private:
    LValue *var;
    Expr *expr;
};

class Const_char: public Expr {
public:
    Const_char(const Location& l, unsigned char c): Expr(l), ch(c) {}
    virtual void print(std::ostream &out) const override {
        out << "Const_char(" << ch << ")";
    }
    virtual void sem() override { 
        DEBUG_LOG("sem const char: " << ch);
        expr_type = TYPE_BYTE;
    }
    virtual llvm::Value* codegen() override {
        return c8(ch);
    }
    
private:
    unsigned char ch;
};

class Elif: public AST {
public:
    Elif(const Location& l ) : AST(l), elif_list() {}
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
        DEBUG_LOG("sem elif");
        for (auto elif : elif_list) {
            if (typeid(*elif.first) == typeid(Const_char)) {
                semantic_error(this->loc, "Expected CONDITIONAL BYTE for condition");
            }
            elif.first->type_check_bool(TYPE_BOOL);
            elif.second->sem();
        }
    }
    // elif needs to know where to merge -> codegen with merge block parameter
    llvm::Value* codegen_elif(llvm::BasicBlock* MergeBB) const {
        DEBUG_LOG("[LLVM]: CODEGEN ELIF");
        llvm::Function *TheFunction = Builder.GetInsertBlock()->getParent();

        for (const auto& elif_pair : elif_list) {
            Expr* elif_cond = elif_pair.first;
            Stmt* elif_body = elif_pair.second;
            llvm::Value *ElifCond = elif_cond->codegen();
            if (ElifCond->getType()->isIntegerTy(8)) {
                // Check: c <= 1  (unsigned compare)
                llvm::Value *isValid =
                    Builder.CreateICmpULE(ElifCond, Builder.getInt8(1), "is_bool");

                llvm::Function *F = Builder.GetInsertBlock()->getParent();

                llvm::BasicBlock *okBB =
                    llvm::BasicBlock::Create(TheContext, "bool.ok", F);
                llvm::BasicBlock *errBB =
                    llvm::BasicBlock::Create(TheContext, "bool.err", F);

                Builder.CreateCondBr(isValid, okBB, errBB);

                // ---- Error block ----
                Builder.SetInsertPoint(errBB);

                // You can call abort(), printf+exit, throw, etc.
                Builder.CreateCall(TheWriteString, CondError);
                Builder.CreateCall(TheExit, c32(1));
                Builder.CreateUnreachable();

                // ---- Continue here if valid ----
                Builder.SetInsertPoint(okBB);

                // c is guaranteed 0 or 1 here
                ElifCond = Builder.CreateICmpNE(ElifCond, Builder.getInt8(0), "lbool"); // i1

            }
            llvm::BasicBlock *ElifTrueBB = llvm::BasicBlock::Create(TheContext, "elif_true", TheFunction);
            llvm::BasicBlock *ElifFalseBB = llvm::BasicBlock::Create(TheContext, "elif_false", TheFunction);
            Builder.CreateCondBr(ElifCond, ElifTrueBB, ElifFalseBB);
            // true path
            Builder.SetInsertPoint(ElifTrueBB);
            elif_body->codegen();

            if (!Builder.GetInsertBlock()->getTerminator()) 
                Builder.CreateBr(MergeBB);
            
            // false path -> go to next elif
            Builder.SetInsertPoint(ElifFalseBB);
        }
        return nullptr;
    }


private:
    std::vector<std::pair<Expr *,Stmt *>> elif_list;
};

class If: public Stmt {
public:
    If(const Location& l, Expr *c, Stmt *stmt1, Elif *stmt2 = nullptr, Stmt *stmt3= nullptr) : Stmt(l), cond(c), stmt_if(stmt1), stmt_else(stmt3), stmt_elif(stmt2) {}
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
        DEBUG_LOG("sem if");
        cond->type_check_bool(TYPE_BOOL);
        if (typeid(*cond) == typeid(Const_char)) {
                semantic_error(this->loc, "Expected CONDITIONAL BYTE for condition");
            }
        stmt_if->sem();
        if (stmt_elif != nullptr) stmt_elif->sem();
        if (stmt_else != nullptr) {
            stmt_else->sem();
        }
    }

    virtual llvm::Value* codegen() override {
        DEBUG_LOG("[LLVM]: CODEGEN IF");
        // current function, when we create a new block, we use this to put it inside the current block
        llvm::Function *TheFunction = Builder.GetInsertBlock()->getParent();
        llvm::BasicBlock *MergeBB = llvm::BasicBlock::Create(TheContext, "endif");

        // main if
        llvm::Value *c = cond->codegen();

        if (c->getType()->isIntegerTy(8)) {
            // Check: c <= 1  (unsigned compare)
            llvm::Value *isValid =
                Builder.CreateICmpULE(c, Builder.getInt8(1), "is_bool");

            llvm::Function *F = Builder.GetInsertBlock()->getParent();

            llvm::BasicBlock *okBB =
                llvm::BasicBlock::Create(TheContext, "bool.ok", F);
            llvm::BasicBlock *errBB =
                llvm::BasicBlock::Create(TheContext, "bool.err", F);

            Builder.CreateCondBr(isValid, okBB, errBB);

            // ---- Error block ----
            Builder.SetInsertPoint(errBB);

            // You can call abort(), printf+exit, throw, etc.
            Builder.CreateCall(TheWriteString, CondError);
            Builder.CreateCall(TheExit, c32(1));
            Builder.CreateUnreachable();

            // ---- Continue here if valid ----
            Builder.SetInsertPoint(okBB);

            // c is guaranteed 0 or 1 here
            c = Builder.CreateICmpNE(c, Builder.getInt8(0), "lbool"); // i1

        }
        llvm::BasicBlock *trueIfBB = llvm::BasicBlock::Create(TheContext, "true_if", TheFunction);
        llvm::BasicBlock *falseIfBB = llvm::BasicBlock::Create(TheContext, "false_if", TheFunction);

        Builder.CreateCondBr(c, trueIfBB, falseIfBB);

        // compile main if body
        Builder.SetInsertPoint(trueIfBB);
        stmt_if->codegen();  
        if (!Builder.GetInsertBlock()->getTerminator()) {
            Builder.CreateBr(MergeBB); 
        }

        // go to false -> elif and else
        Builder.SetInsertPoint(falseIfBB); 
        if (stmt_elif != nullptr) {
            // call code gen for elif list but with merge bb 
            stmt_elif->codegen_elif(MergeBB); 
        }
        if (stmt_else != nullptr) {
            stmt_else->codegen();
        }
    
        if (!Builder.GetInsertBlock()->getTerminator()) {
            Builder.CreateBr(MergeBB); 
        }
        TheFunction->insert(TheFunction->end(), MergeBB);
        Builder.SetInsertPoint(MergeBB);
        return nullptr;
    }
private:
    Expr *cond;
    Stmt *stmt_if, *stmt_else;
    Elif *stmt_elif;
};

class Loop: public Stmt {
public:
    Loop(const Location& l, Stmt *s, LValue* v = nullptr) : Stmt(l), stmt(s), id(v) {}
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
        DEBUG_LOG("sem loop");
        st.openLoop(id ? id->getName() : "" );
        stmt->sem();
        st.closeLoop();
    }
    virtual llvm::Value* codegen() override {
        DEBUG_LOG("[LLVM]: CODEGEN LOOP");
        llvm::Function *TheFunction = Builder.GetInsertBlock()->getParent();
        llvm::BasicBlock *LoopBB = llvm::BasicBlock::Create(TheContext, "loop_body", TheFunction);
        llvm::BasicBlock *AfterBB = llvm::BasicBlock::Create(TheContext, "after_loop", TheFunction);
        Loopinfo loop = Loopinfo((id ? id->getName() : ""), LoopBB, AfterBB);
        st.openLoop(loop);
        Builder.CreateBr(LoopBB);
        Builder.SetInsertPoint(LoopBB);
        stmt->codegen();
        if (!Builder.GetInsertBlock()->getTerminator()) {
            Builder.CreateBr(LoopBB);
        }
        st.closeLoop();
        Builder.SetInsertPoint(AfterBB);
        return nullptr;
    }
private:
    Stmt *stmt;
    LValue *id;
};

class Break: public Stmt {
public:
    Break(const Location& l, LValue* v = nullptr) : Stmt(l), id(v){}
    ~Break() {}
    virtual void print(std::ostream &out) const override {
        out << "Break(";
        if (id!=nullptr) 
            out << "id: " << id->getName();
        out << ")";
    }
    virtual void sem() override {
        DEBUG_LOG("sem break: " << (id ? id->getName() : "" ));
        if (!st.isInsideLoop()) 
            semantic_error(this->loc,"break outside of loop\n");        
        if (! st.lookupLoop((id ? id->getName() : "" ))) 
            semantic_error(this->loc,"invalid name of break\n");
    }
    virtual llvm::Value* codegen() override {
        llvm::BasicBlock* breakTarget = st.findLoopExitBB((id ? id->getName() : "" ));
        Builder.CreateBr(breakTarget);
        llvm::BasicBlock* newBB =
            llvm::BasicBlock::Create(TheContext,"after_break",Builder.GetInsertBlock()->getParent());
        Builder.SetInsertPoint(newBB);
        return nullptr;
    }

private:
    LValue *id;
};

class Continue: public Stmt {
public:
    Continue(const Location& l, LValue* v = nullptr) : Stmt(l), id(v) {}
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
    virtual llvm::Value* codegen() override {
        llvm::BasicBlock* continueTarget = st.findLoopBodyBB((id ? id->getName() : "" ));
        Builder.CreateBr(continueTarget);
        llvm::BasicBlock* newBB =
            llvm::BasicBlock::Create(TheContext,"after_break",Builder.GetInsertBlock()->getParent());
        Builder.SetInsertPoint(newBB);
        return nullptr;
    }
private:
    LValue *id;
};

class Skip: public Stmt {
public:
    Skip(const Location& l) : Stmt(l) {}
    virtual void print(std::ostream &out) const override {
        out << "Skip()";
    }
    virtual llvm::Value* codegen() override { return nullptr; }
};

class Exit: public Stmt {
public:    
    Exit(const Location& l) : Stmt(l) {}
    virtual void print(std::ostream &out) const override {
        out << "Exit()";
    }
    virtual void sem() override { }
    virtual llvm::Value* codegen() override {
        Builder.CreateCall(TheExit, c32(0));
        Builder.CreateUnreachable();
        return nullptr;
    }
};

class Return: public Stmt {
public:
    Return(const Location& l, Expr *e) : Stmt(l), expr(e) {}
    ~Return() {delete expr;}
    virtual void print(std::ostream &out) const override {
        out << "Return(";
        expr->print(out);
        out << ")";
    }
    virtual void sem() override {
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

    virtual llvm::Value* codegen() override {
        if (expr) {
            llvm::Value *RetValue = expr->codegen();
            llvm::Function *TheFunction = Builder.GetInsertBlock()->getParent();
            llvm::Type *ExpectedRetTy = TheFunction->getReturnType();
            // casting to match return type 
            if (RetValue->getType() != ExpectedRetTy) {
                if (RetValue->getType()->isIntegerTy(1)) {
                    RetValue = Builder.CreateZExt(RetValue, ExpectedRetTy, "bool_to_byte_cast");
                }
                else if (RetValue->getType()->isIntegerTy(8) && ExpectedRetTy->isIntegerTy(32)) {
                    RetValue = Builder.CreateZExt(RetValue, ExpectedRetTy, "byte_to_int_cast");
                }
            }
            Builder.CreateRet(RetValue);
        } else {
            Builder.CreateRetVoid();
        }
        return nullptr;
    }

private:
    Expr *expr;
};

class CommaExpr: public Expr {
public:
    CommaExpr(const Location& l, Expr *e) : Expr(l), v() { v.push_back(e); }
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
        DEBUG_LOG("getListOfTypes in commaexpr called");
        std::vector<SymbolType> ret;
        for (auto expr: v) {
            expr->sem();
            ret.push_back(expr->getType());
        }
        return ret;
    }
    std::vector<Expr*>& getExprList() { return v; }

private:
    std::vector<Expr*> v;
};


// Ειναι οι λεξεις true false (αρα ο ειδικός χαρακτήρας)
class ConstBool: public Expr {
public:
    ConstBool(const Location& l, bool s) : Expr(l), b(s) {}
    virtual void print(std::ostream &out) const override {
        out << "ConstBool(" << (b ? "true" : "false") << ")";
    }   
    virtual void sem() override { 
        DEBUG_LOG("sem const bool true or false");
        expr_type.st = TYPE_BYTE;
        expr_type.dim = -1;
        expr_type.st = TYPE_BYTE;
        expr_type.dim = -1;
    }
    virtual llvm::Value* codegen() override {
        return c8(b ? 1 : 0);
    }
private:
    bool b;
};

class BinOp: public Expr {
public:
    BinOp(const Location& loc, Expr *l, char o[2], Expr *r) : Expr(loc), left(l), right(r) {
        op[0] = o[0];
        op[1] = o[1];
    }
    virtual void sem() override {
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
                    oss << "Type mismatch in binary operation: Left has type " << lType 
                        << " while Right has type " << rType << std::endl;
                    semantic_error(this->loc, oss.str());
                }
            }
            else {
                std::ostringstream oss;
                oss << "Type mismatch in binary operation: Left has type " << lType 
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
    virtual llvm::Value* codegen() override {
        llvm::Value *l = left->codegen();
        if (op[0] == '&' && op[1] == '&') {
            llvm::BasicBlock *CurrentBB = Builder.GetInsertBlock();
            llvm::Function *TheFunction = CurrentBB->getParent();
            llvm::BasicBlock *RhsBB =
                llvm::BasicBlock::Create(TheContext, "rhs", TheFunction);
            llvm::BasicBlock *EndandBB =
                llvm::BasicBlock::Create(TheContext, "endand", TheFunction);
            if (l->getType()->isIntegerTy(8)) {
                l = Builder.CreateICmpNE(l, Builder.getInt8(0), "lbool"); // i1
            }
            Builder.CreateCondBr(l, RhsBB, EndandBB);
            Builder.SetInsertPoint(RhsBB);
            llvm::Value *r = right->codegen();
            if (r->getType()->isIntegerTy(8)) {
                r = Builder.CreateICmpNE(r, Builder.getInt8(0), "rbool"); // i1
            }
            Builder.CreateBr(EndandBB);
            Builder.SetInsertPoint(EndandBB);
            llvm::PHINode *phi = Builder.CreatePHI(i1, 2, "lazyand");
            phi->addIncoming(Builder.getFalse(), CurrentBB);
            phi->addIncoming(r, RhsBB);
            return phi;
        }
        else if (op[0] == '|' && op[1] == '|') {
            llvm::BasicBlock *CurrentBB = Builder.GetInsertBlock();
            llvm::Function *TheFunction = CurrentBB->getParent();
            llvm::BasicBlock *RhsBB =
                llvm::BasicBlock::Create(TheContext, "rhs", TheFunction);
            llvm::BasicBlock *EndorBB =
                llvm::BasicBlock::Create(TheContext, "endor", TheFunction);
            if (l->getType()->isIntegerTy(8)) {
                l = Builder.CreateICmpNE(l, Builder.getInt8(0), "lbool"); // i1
            }
            Builder.CreateCondBr(l, EndorBB ,RhsBB);
            Builder.SetInsertPoint(RhsBB);
            llvm::Value *r = right->codegen();
            if (r->getType()->isIntegerTy(8)) {
                r = Builder.CreateICmpNE(r, Builder.getInt8(0), "lbool"); // i1
            }
            Builder.CreateBr(EndorBB);
            Builder.SetInsertPoint(EndorBB);
            llvm::PHINode *phi = Builder.CreatePHI(i1, 2, "lazyor");
            phi->addIncoming(Builder.getTrue(), CurrentBB);
            phi->addIncoming(r, RhsBB);
            return phi;
        }
        llvm::Value *r = right->codegen();
        if (op[1] == '\0') 
            switch (op[0]) {
                case '+': return Builder.CreateAdd(l, r, "addtmp");
                case '-': return Builder.CreateSub(l, r, "subtmp");
                case '*': return Builder.CreateMul(l, r, "multmp");
                case '/': return Builder.CreateSDiv(l, r, "divtmp");
                case '%': return Builder.CreateSRem(l, r, "modtmp");
                case '<': return Builder.CreateICmpSLT(l, r, "mintmp");
                case '>': return Builder.CreateICmpSGT(l, r, "maxtmp");
                case '=': return Builder.CreateICmpEQ(l, r, "eqtmp");
                case '&': return Builder.CreateAnd(l, r, "andtmp");
                case '|': return Builder.CreateOr(l, r, "ortmp");
            }
        else if (op[1] == '=') {
            switch (op[0]) {
                case '<': return Builder.CreateICmpSLE(l, r, "mineqtmp");
                case '>': return Builder.CreateICmpSGE(l, r, "maxtmp");
            }
        }
        else if (op[0] == '<' && op[1] == '>') {
            return Builder.CreateICmpNE(l, r, "neqtmp");
        }
        return nullptr;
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
    }
    virtual void print(std::ostream &out) const override {
        out << "UnOp(";
        out << "op: " << op << ", ";
        expr->print(out);
        out << ")";
    }
    virtual void sem() override {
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
    virtual llvm::Value* codegen() override {
        llvm::Value *e = expr->codegen();
        switch (op[0]) {
        case '+': return e;
        case '-': return Builder.CreateNeg(e, "negtemp");
        case '!': return Builder.CreateNot(e, "nottemp");
        }
        return nullptr;
        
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
            std::ostringstream oss;
            oss  << " Parameter mismatch. Expected " << st.getParams(name)
                << " and got " << p << std::endl;
            semantic_error(this->loc, oss.str());
        }
    }
    llvm::Value* codegen() override {
        std::string fnName = id->getName();
        SymbolEntry* se = st.lookup(fnName);
        std::string realLLVMName;
        auto it = runtimeMap.find(fnName);
        if (it != runtimeMap.end()) {
            // for stl
            realLLVMName = it->second;
        }
        else {
            DEBUG_LOG( "[ST LOOKUP] Attempting to call: '" << fnName << "' from Scope Depth: " << currentDepth);
            // for the rest procs
            realLLVMName = se->llvmFuncName;
        }
        llvm::Function *CalleeF = TheModule->getFunction(realLLVMName);
        if (!CalleeF) return nullptr; // this should never reach because we have sem()
        DEBUG_LOG("[ST SUCCESS] Resolved '" << fnName << "' to LLVM Function: " << CalleeF->getName().str());

        std::vector<llvm::Value*> ArgsV;
        std::vector<SymbolType> ArgTypes;
        std::vector<SymbolType> ParamTypes = st.getParams(id->getName());

        bool needsStaticLink = (CalleeF->arg_size() > ParamTypes.size());
        
        if (needsStaticLink) {
            llvm::Value* staticLink = nullptr;
            
            if (se->frameType == nullptr || currentFrameType == nullptr) {
                // global function -> static link is null
                staticLink = llvm::ConstantPointerNull::get(llvm::PointerType::getUnqual(TheContext));
            } else {
                // add static link args
                staticLink = currentFrameAlloca;
                llvm::StructType* frameTy = currentFrameType;
                // walk static links until we find function's frame
                while (frameTy && frameTy != se->frameType) {
                    llvm::Value* parentPtr =
                        Builder.CreateStructGEP(frameTy, staticLink, 0);
                    llvm::StructType* parentTy = parentFrameMap[frameTy];
                    staticLink =
                        Builder.CreateLoad(
                            llvm::PointerType::getUnqual(parentTy),
                            parentPtr);

                    frameTy = parentTy;
                }

                if (frameTy != se->frameType) {
                    std::cerr << "Static link resolution failed!\n";
                    exit(1);
                }
            }
            ArgsV.push_back(staticLink);

        }
        // add normal args
        if (expr != nullptr) {
            auto& ArgExprs = expr->getExprList();
            ArgTypes = expr->getListOfTypes();
            for (unsigned i = 0; i < ArgExprs.size(); i++) {
                SymbolType paramType = ParamTypes[i];
                Expr* argExpr = ArgExprs[i];
                llvm::Value* Arg = nullptr;
                // refs
                if (paramType.isRef) {

                    auto* lv = dynamic_cast<LValue*>(argExpr);
                    if (!lv) {
                        semantic_error(this->loc,
                            "Reference parameter requires lvalue");
                        return nullptr;
                    }
                    Arg = lv->getPointer();
                }
                // arrays
                else if (paramType.dim > 0) {
                    auto* lv = dynamic_cast<LValue*>(argExpr);
                    if (!lv) {
                        semantic_error(this->loc,
                            "Array parameter requires lvalue");
                        return nullptr;
                    }
                    Arg = lv->getPointer();
                }
                // rest lvalues
                else {
                    Arg = argExpr->codegen();;
                }
                ArgsV.push_back(Arg);
            }
        }
        return Builder.CreateCall(CalleeF, ArgsV, "");
    }
        
private:
    LValue *id;
    CommaExpr *expr;
};

class FunCall: public Expr {
public:    
    FunCall(const Location& l, LValue* i, CommaExpr *e = nullptr) : Expr(l), id(i), expr(e) {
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
            std::ostringstream oss;
            oss << " Parameter mismatch. Expected " << st.getParams(name)
                << " and got " << p << std::endl;
            semantic_error(this->loc, oss.str());
        }
        expr_type = se->retType;         
    }
    llvm::Value* codegen() override {
        std::string fnName = id->getName();
        SymbolEntry* se = st.lookup(fnName);
        std::string realLLVMName;

        auto it = runtimeMap.find(fnName);
        if (it != runtimeMap.end()) {
            realLLVMName = it->second;
        } else {
            DEBUG_LOG( "[ST LOOKUP] Attempting to call: '" << fnName << "' from Scope Depth: " << currentDepth);
            realLLVMName = se->llvmFuncName;
        }
        llvm::Function *CalleeF = TheModule->getFunction(realLLVMName);
        if (!CalleeF) return nullptr; // this should never reach -> sem()
        DEBUG_LOG("[ST SUCCESS] Resolved '" << fnName << "' to LLVM Function: " << CalleeF->getName().str());

        std::vector<llvm::Value*> ArgsV;
        std::vector<SymbolType> ArgTypes;
        std::vector<SymbolType> ParamTypes = st.getParams(fnName);
        bool needsStaticLink = (CalleeF->arg_size() > ParamTypes.size());

        if (needsStaticLink) {
            llvm::Value* staticLink = nullptr;
            
            if (se->frameType == nullptr || currentFrameType == nullptr) {
                staticLink = llvm::ConstantPointerNull::get(llvm::PointerType::getUnqual(TheContext));
            } else {
                staticLink = currentFrameAlloca;
                llvm::StructType* frameTy = currentFrameType;
                while (frameTy && frameTy != se->frameType) {
                    llvm::Value* parentPtr =
                        Builder.CreateStructGEP(frameTy, staticLink, 0);
                    llvm::StructType* parentTy = parentFrameMap[frameTy];
                    staticLink =
                        Builder.CreateLoad(
                            llvm::PointerType::getUnqual(parentTy),
                            parentPtr);

                    frameTy = parentTy;
                }
                if (frameTy != se->frameType) {
                    std::cerr << "Static link resolution failed!\n";
                    exit(1);
                }
            }
            
            ArgsV.push_back(staticLink);

        }
        if (expr != nullptr) {
            auto& ArgExprs = expr->getExprList();
            ArgTypes = expr->getListOfTypes();
            for (unsigned i = 0; i < ArgExprs.size(); i++) {
                SymbolType paramType = ParamTypes[i];
                Expr* argExpr = ArgExprs[i];
                llvm::Value* Arg = nullptr;
                if (paramType.isRef) {

                    auto* lv = dynamic_cast<LValue*>(argExpr);
                    if (!lv) {
                        semantic_error(this->loc,
                            "Reference parameter requires lvalue");
                        return nullptr;
                    }
                    Arg = lv->getPointer();
                }
                else if (paramType.dim > 0) {

                    auto* lv = dynamic_cast<LValue*>(argExpr);
                    if (!lv) {
                        semantic_error(this->loc,
                            "Array parameter requires lvalue");
                        return nullptr;
                    }
                    Arg = lv->getPointer();
                }
                else {
                    Arg = argExpr->codegen();;
                }
                ArgsV.push_back(Arg);
            }
        }
        return Builder.CreateCall(CalleeF, ArgsV, "functemp");
    }
private:
    LValue *id;
    CommaExpr *expr;
    
};

#endif
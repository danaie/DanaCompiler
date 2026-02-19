#include "ast.hpp"

llvm::LLVMContext AST::TheContext;
llvm::IRBuilder<> AST::Builder(TheContext);
std::unique_ptr<llvm::Module> AST::TheModule;
std::unique_ptr<llvm::legacy::FunctionPassManager> AST::TheFPM;

llvm::GlobalVariable *AST::TheNL;

llvm::Function *AST::TheWriteInteger;
llvm::Function *AST::TheWriteByte;
llvm::Function *AST::TheWriteChar;
llvm::Function *AST::TheWriteString;
llvm::Function *AST::TheReadInteger;
llvm::Function *AST::TheReadByte;
llvm::Function *AST::TheReadChar;
llvm::Function *AST::TheReadString;
llvm::Function *AST::TheExtend;
llvm::Function *AST::TheShrink;
llvm::Function *AST::TheStrlen;
llvm::Function *AST::TheStrcmp;
llvm::Function *AST::TheStrcpy;
llvm::Function *AST::TheStrcat;
llvm::Function *AST::TheExit;

llvm::StructType* AST::currentFrameType = nullptr;
llvm::StructType* AST::parentFrameType = nullptr;
llvm::AllocaInst* AST::currentFrameAlloca = nullptr;
std::unordered_map<llvm::StructType*,llvm::StructType*> AST::parentFrameMap;

int AST::currentDepth = 0;


llvm::Type *AST::i1  = llvm::Type::getInt1Ty(AST::TheContext);
llvm::Type *AST::i8  = llvm::Type::getInt8Ty(AST::TheContext);
llvm::Type *AST::i32 = llvm::Type::getInt32Ty(AST::TheContext);
llvm::Type *AST::i64 = llvm::Type::getInt64Ty(AST::TheContext);


//
// Created by vuk on 8/24/26.
//

#ifndef TELEIDOSCOPE_AST_VISITOR_H
#define TELEIDOSCOPE_AST_VISITOR_H


#include "teleidoscope_rulesVisitor.h"

#include "llvm/IR/LLVMContext.h"
#include "llvm/IR/Module.h"
#include "llvm/IR/IRBuilder.h"
#include "llvm/IR/BasicBlock.h"


//visitor class that is responsible for IR generation

class irGenerator : public teleidoscope_rulesVisitor {
    llvm::LLVMContext llvm_context;
    std::unique_ptr<llvm::Module> module;
    llvm::IRBuilder<> builder {llvm_context};


    bool erroneous = false; // has the generated code passed all the verifications?
    bool varDef = false; // is the current Assignment a definition?
    //the following pair of pointers is present to support continue/break control flow
    llvm::BasicBlock *for_update = nullptr; //update basic block for the current for loop statement
    llvm::BasicBlock *after_for = nullptr; //basic block for the epilogue of the current for statement

    std::string filename;


    std::unordered_map<std::string, llvm::Value*> variable_map;

    irGenerator () = default;

    std::any visitProg(teleidoscope_rulesParser::ProgContext *context) override;

    std::any visitDefinition(teleidoscope_rulesParser::DefinitionContext *context) override;

    std::any visitDeclaration(teleidoscope_rulesParser::DeclarationContext *context) override;

    std::any visitStatement(teleidoscope_rulesParser::StatementContext *context) override;

    std::any visitLeStatement(teleidoscope_rulesParser::LeStatementContext *context) override;

    std::any visitIfStatement(teleidoscope_rulesParser::IfStatementContext *context) override;

    std::any visitForStatement(teleidoscope_rulesParser::ForStatementContext *context) override;

    std::any visitAssignmentStatement(teleidoscope_rulesParser::AssignmentStatementContext *context) override;

    std::any visitVariableDefinition(teleidoscope_rulesParser::VariableDefinitionContext *context) override;

    std::any visitCallStatement(teleidoscope_rulesParser::CallStatementContext *context) override;

    std::any visitPrintRvalue(teleidoscope_rulesParser::PrintRvalueContext *context) override;

    std::any visitPrintString(teleidoscope_rulesParser::PrintStringContext *context) override;

    std::any visitReadStatement(teleidoscope_rulesParser::ReadStatementContext *context) override;

    std::any visitReturnStatement(teleidoscope_rulesParser::ReturnStatementContext *context) override;

    std::any visitRvalueVar(teleidoscope_rulesParser::RvalueVarContext *context) override;

    std::any visitMoreThan(teleidoscope_rulesParser::MoreThanContext *context) override;

    std::any visitSubtraction(teleidoscope_rulesParser::SubtractionContext *context) override;

    std::any visitUnequal(teleidoscope_rulesParser::UnequalContext *context) override;

    std::any visitDivision(teleidoscope_rulesParser::DivisionContext *context) override;

    std::any visitEqual(teleidoscope_rulesParser::EqualContext *context) override;

    std::any visitRvalueCall(teleidoscope_rulesParser::RvalueCallContext *context) override;

    std::any visitLessThan(teleidoscope_rulesParser::LessThanContext *context) override;

    std::any visitMoreEqual(teleidoscope_rulesParser::MoreEqualContext *context) override;

    std::any visitFloatLiteral(teleidoscope_rulesParser::FloatLiteralContext *context) override;

    std::any visitMultiplication(teleidoscope_rulesParser::MultiplicationContext *context) override;

    std::any visitLessEqual(teleidoscope_rulesParser::LessEqualContext *context) override;

    std::any visitAddition(teleidoscope_rulesParser::AdditionContext *context) override;

    std::any visitVariable(teleidoscope_rulesParser::VariableContext *context) override;

    std::any visitAssignment(teleidoscope_rulesParser::AssignmentContext *context) override;

    std::any visitFunctionSignature(teleidoscope_rulesParser::FunctionSignatureContext *context) override;

    std::any visitFunctionCall(teleidoscope_rulesParser::FunctionCallContext *context) override;

    std::any visitArguments(teleidoscope_rulesParser::ArgumentsContext *context) override;

    std::any visitParameters(teleidoscope_rulesParser::ParametersContext *context) override;

    std::any visitContinueStatement(teleidoscope_rulesParser::ContinueStatementContext *context) override;

    std::any visitBreakStatement(teleidoscope_rulesParser::BreakStatementContext *context) override;

    std::any visitNanLiteral(teleidoscope_rulesParser::NanLiteralContext *context) override;

    std::any visitParenthesizedRvalue(teleidoscope_rulesParser::ParenthesizedRvalueContext *context) override;
public:



    static irGenerator & getCodeGenVisitor();


    irGenerator(const irGenerator&) = delete;
    irGenerator& operator=(const irGenerator&) = delete;
    irGenerator(irGenerator&&) = delete;
    irGenerator& operator=(irGenerator&&) = delete;

    std::unique_ptr<llvm::Module> generateIR(antlr4::tree::ParseTree*, std::string);
};


#endif //TELEIDOSCOPE_AST_VISITOR_H

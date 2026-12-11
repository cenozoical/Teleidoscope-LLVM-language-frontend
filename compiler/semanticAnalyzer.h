//
// Created by vuk on 8/24/26.
//

#ifndef TELEIDOSCOPE_SEMANTICANALIZER_H
#define TELEIDOSCOPE_SEMANTICANALIZER_H

#include "teleidoscope_rulesVisitor.h"

class semanticAnalyzer : public teleidoscope_rulesVisitor {
    std::unordered_map<std::string, int> symbol_table; /*
    for functions, value is:
    2 if declared extern,
    1 if it returns
    0 if doesn't return definitely
    -
    the key is functionName.NumberOfParameters
    for variables, value equals to  scope's level of nesting
    since the functions entries are not their actual names, there can never be a variable/function collision
    */
    teleidoscope_rulesParser::DefinitionContext *currentDefinition;
    bool forLoop = false; // is the visitor currently inside the forLoop
    bool recursionRevisit = false; /*
    after reading function's body, now that it knows whether it returns a value or not,
    analyzer revisits nodes that represent recursive rvalue functionCall
    */
    bool erroneous = false; //does translation unit have semanticErrors
    char returns = -1; //current functions entry (to be) in a symbol table, -1 if not determined
    int scope = 0; //level of current scope
    bool varDef = false; /*
    true when defining a variable
    */

    semanticAnalyzer () = default;

    void printError ( size_t line,  size_t column, const std::string message) const;
    void printWarning ( size_t line,  size_t column, const std::string message) const;

    std::any visitProg(teleidoscope_rulesParser::ProgContext *context) override;

    std::any visitDefinition(teleidoscope_rulesParser::DefinitionContext *context) override;

    std::any visitAssignmentStatement(teleidoscope_rulesParser::AssignmentStatementContext *context) override;

    std::any visitDeclaration(teleidoscope_rulesParser::DeclarationContext *context) override;

    std::any visitCallStatement(teleidoscope_rulesParser::CallStatementContext *context) override;

    std::any visitPrintRvalue(teleidoscope_rulesParser::PrintRvalueContext *context) override;

    std::any visitPrintString(teleidoscope_rulesParser::PrintStringContext *context) override;

    std::any visitRvalueCall(teleidoscope_rulesParser::RvalueCallContext *context) override;

    std::any visitFunctionSignature(teleidoscope_rulesParser::FunctionSignatureContext *context) override;

    std::any visitReadStatement(teleidoscope_rulesParser::ReadStatementContext *context) override;

    std::any visitReturnStatement(teleidoscope_rulesParser::ReturnStatementContext *context) override;

    std::any visitIfStatement(teleidoscope_rulesParser::IfStatementContext *context) override;

    std::any visitForStatement(teleidoscope_rulesParser::ForStatementContext *context) override;

    std::any visitMoreThan(teleidoscope_rulesParser::MoreThanContext *context) override;

    std::any visitUnequal(teleidoscope_rulesParser::UnequalContext *context) override;

    std::any visitSubtraction(teleidoscope_rulesParser::SubtractionContext *context) override;

    std::any visitEqual(teleidoscope_rulesParser::EqualContext *context) override;

    std::any visitDivision(teleidoscope_rulesParser::DivisionContext *context) override;

    std::any visitFunctionCall(teleidoscope_rulesParser::FunctionCallContext *context) override;

    std::any visitLessThan(teleidoscope_rulesParser::LessThanContext *context) override;

    std::any visitVariable(teleidoscope_rulesParser::VariableContext *context) override;

    std::any visitMoreEqual(teleidoscope_rulesParser::MoreEqualContext *context) override;

    std::any visitFloatLiteral(teleidoscope_rulesParser::FloatLiteralContext *context) override;

    std::any visitLessEqual(teleidoscope_rulesParser::LessEqualContext *context) override;

    std::any visitMultiplication(teleidoscope_rulesParser::MultiplicationContext *context) override;

    std::any visitAddition(teleidoscope_rulesParser::AdditionContext *context) override;

    std::any visitAssignment(teleidoscope_rulesParser::AssignmentContext *context) override;

    std::any visitArguments(teleidoscope_rulesParser::ArgumentsContext *context) override;

    std::any visitParameters(teleidoscope_rulesParser::ParametersContext *context) override;

    std::any visitRvalueVar(teleidoscope_rulesParser::RvalueVarContext *context) override;

    std::any visitVariableDefinition(teleidoscope_rulesParser::VariableDefinitionContext *context) override;

    std::any visitStatement(teleidoscope_rulesParser::StatementContext *context) override;

    std::any visitLeStatement(teleidoscope_rulesParser::LeStatementContext *context) override;

    std::any visitContinueStatement(teleidoscope_rulesParser::ContinueStatementContext *context) override;

    std::any visitBreakStatement(teleidoscope_rulesParser::BreakStatementContext *context) override;

    std::any visitNanLiteral(teleidoscope_rulesParser::NanLiteralContext *context) override;

    std::any visitParenthesizedRvalue(teleidoscope_rulesParser::ParenthesizedRvalueContext *context) override;
public:



    static semanticAnalyzer & getSemanticAnalizer();

    semanticAnalyzer(const semanticAnalyzer&) = delete;
    semanticAnalyzer& operator=(const semanticAnalyzer&) = delete;
    semanticAnalyzer(semanticAnalyzer&&) = delete;
    semanticAnalyzer& operator=(semanticAnalyzer&&) = delete;

    bool traverseParseTree(antlr4::tree::ParseTree *root);

};


#endif //TELEIDOSCOPE_SEMANTICANALIZER_H

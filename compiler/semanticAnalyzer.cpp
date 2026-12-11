//
// Created by vuk on 8/24/26.
//

#include "semanticAnalyzer.h"

semanticAnalyzer & semanticAnalyzer::getSemanticAnalizer() {
     static semanticAnalyzer sa;
     return sa;
 }



bool semanticAnalyzer::traverseParseTree(antlr4::tree::ParseTree *root) {
     visit(root);
     return !erroneous;
}
//prints error in red
void semanticAnalyzer::printError (const size_t line, const size_t column, const std::string message) const {
     std::cerr << "\033[31mError at " << std::to_string(line) << ", " << std::to_string(column)<< ": " << message << "\033[0m"<< std::endl;
 }
//prints warning in yellow
void semanticAnalyzer::printWarning (const size_t line, const size_t column, const std::string message) const {
    std::cerr << "\033[33mWarning at " << std::to_string(line) << ", " << std::to_string(column)<< ": " << message  << "\033[0m"<< std::endl;
}
std::any semanticAnalyzer::visitProg(teleidoscope_rulesParser::ProgContext *context) {
    visitChildren(context);
    return std::any{};
}

std::any semanticAnalyzer::visitDefinition(teleidoscope_rulesParser::DefinitionContext *context) {

     currentDefinition = context;

     visit(context->functionSignature());
     if ( const auto &entry = context->functionSignature()->entry; !entry.empty()) {
         const std::unordered_map<std::string,int> oldTable = symbol_table;
         for (auto *var : context->functionSignature()->parameters()->ID())
             symbol_table[var->getText()] = scope;
         for (auto *st :context->statement()) visit(st);
        if (returns == -1) returns = 0;
         if (returns == 0 && !context->recursiveRvalueCalls.empty()) {
             recursionRevisit = true;
             for (auto *it: context->recursiveRvalueCalls) visit(it);
             recursionRevisit = false;
         }

         symbol_table = oldTable; //restore the context
         symbol_table[entry] = returns;
         returns = -1;

     }
    return std::any{};
}
std::any semanticAnalyzer::visitDeclaration(teleidoscope_rulesParser::DeclarationContext *context) {
     visitChildren(context);
     const auto &entry = context->functionSignature()->entry;
     if (!entry.empty()) symbol_table[entry] = 2;
     return std::any{};
}


//returns a sybmol table key if valid, empty string if not value
std::any semanticAnalyzer::visitFunctionSignature(teleidoscope_rulesParser::FunctionSignatureContext *context) {
    if (context->ID()->getText()  == "main") context->entry = "main";
     else  context->entry = context->ID()->getText() + std::string(".") + std::to_string(context->parameters()->ID().size());

     if (symbol_table.contains(context->entry )) {
         std::string cause;
         if (symbol_table[context->entry] == 2) cause = "declared as extern.";
         else cause = "defined.";
        erroneous = true;
        printError(context->ID()->getSymbol()->getLine(), context->ID()->getSymbol()->getCharPositionInLine(),
            std::string("function ") + context->ID()->getText() + std::string(" already ") + cause) ;
         context->entry = "";
     }
     else symbol_table[context->entry] = 0;
     return std::any{};

}
std::any semanticAnalyzer::visitFunctionCall(teleidoscope_rulesParser::FunctionCallContext *context) {
     context->entry = context->ID()->getText() + std::string(".") + std::to_string(context->arguments()->rvalue().size());
     if (!symbol_table.contains(context->entry)) {
         erroneous = true;
         printError(context->ID()->getSymbol()->getLine(), context->ID()->getSymbol()->getCharPositionInLine(),
             std::string("function ") + context->ID()->getText() + std::string(" not specified."));
     }
     visitChildren(context);
     return std::any{};
 }

std::any semanticAnalyzer::visitVariable(teleidoscope_rulesParser::VariableContext *context) {
     if (!symbol_table.contains(context->ID()->getText())) {
         erroneous = true;
         printError(context->ID()->getSymbol()->getLine(), context->ID()->getSymbol()->getCharPositionInLine(),
    std::string("variable ") + context->ID()->getText() + std::string(" not defined."));
     }
     return std::any{};
 }

std::any semanticAnalyzer::visitAssignment(teleidoscope_rulesParser::AssignmentContext *context) {
    bool symbol_present = symbol_table.contains(context->ID()->getText());
    char table_entry = symbol_present? symbol_table[context->ID()->getText()] : -1;

    if (varDef) {
          if (symbol_present && table_entry == scope ) {
             erroneous = true;
             printError(context->ID()->getSymbol()->getLine(), context->ID()->getSymbol()->getCharPositionInLine(),
std::string("variable ") + context->ID()->getText() + std::string(" already defined in this scope."));
         }
         else symbol_table[context->ID()->getText()] = scope;
     }
     else if (!symbol_present) {
         erroneous = true;
         printError(context->ID()->getSymbol()->getLine(), context->ID()->getSymbol()->getCharPositionInLine(),
    std::string("variable ") + context->ID()->getText() + std::string(" not defined."));
     }
     visitChildren(context);
     return std::any{};
 }

std::any semanticAnalyzer::visitVariableDefinition(teleidoscope_rulesParser::VariableDefinitionContext *context) {
     varDef = true;
     visitChildren(context);
     varDef = false;
     return std::any{};
}

std::any semanticAnalyzer::visitCallStatement(teleidoscope_rulesParser::CallStatementContext *context) {
     visitChildren(context);
     return std::any{};
 }



std::any semanticAnalyzer::visitRvalueCall(teleidoscope_rulesParser::RvalueCallContext *context) {
     bool recursiveCall = false;
     if (!recursionRevisit) {
         visit(context->functionCall());
         /*
          * all that is left to do is inspect whether, function called returns value.
          * if the call is recursive one, the decision msut wait the end of current's function definiton
          */
         if ( recursiveCall = context->functionCall()->entry == currentDefinition->functionSignature()->entry; recursiveCall) {
             currentDefinition->recursiveRvalueCalls.push_back(context);
         }
     }
     if (recursionRevisit || (!recursiveCall && symbol_table.contains(context->functionCall()->entry) && symbol_table[context->functionCall()->entry] == 0)){
         printWarning(context->functionCall()->ID()->getSymbol()->getLine(), context->functionCall()->ID()->getSymbol()->getCharPositionInLine(),
    std::string("function ") + context->functionCall()->ID()->getText() + std::string(" doesn't return a value."));
     }

     return  std::any{};
 }

std::any semanticAnalyzer::visitAssignmentStatement(teleidoscope_rulesParser::AssignmentStatementContext *context) {
    visitChildren(context);
    return std::any{};
}

std::any semanticAnalyzer::visitRvalueVar(teleidoscope_rulesParser::RvalueVarContext *context) {
     visitChildren(context);
     return std::any{};
}

std::any semanticAnalyzer::visitPrintRvalue(teleidoscope_rulesParser::PrintRvalueContext *context) {
     visitChildren(context);
     return std::any{};
 }

std::any semanticAnalyzer::visitPrintString(teleidoscope_rulesParser::PrintStringContext *context) {
     visitChildren(context);
     return std::any{};
 }
std::any semanticAnalyzer::visitReadStatement(teleidoscope_rulesParser::ReadStatementContext *context) {
    visitChildren(context);
    return std::any{};
}

std::any semanticAnalyzer::visitReturnStatement(teleidoscope_rulesParser::ReturnStatementContext *context) {
    visitChildren(context);
     if (context->rvalue() == nullptr)
         if (returns == 1)
             printWarning(context->start->getLine(), context->start->getCharPositionInLine(),
    std::string("no return value for a function that returns real number"));
         else returns = 0;
    else if (returns == 0)
        printWarning(context->start->getLine(), context->start->getCharPositionInLine(),
std::string("return value for a function with empty return statement(s)"));
        else returns = 1;
    return std::any{};
}



std::any semanticAnalyzer::visitIfStatement(teleidoscope_rulesParser::IfStatementContext *context) {
     scope ++;
     const std::unordered_map<std::string,int> oldTable = symbol_table; /*
     variables introduced inside if else blocks are out of scope outside their block
     */

     visit(context->rvalue());

     for (auto *st:context->if_) visit(st);
     if (context->if_single) visit(context->if_single);

     symbol_table = oldTable;
     for (auto *st: context->else_) visit(st);
     if (context->else_single) visit(context->else_single);

     symbol_table = oldTable;
     scope --;

     return std::any{};
}

std::any semanticAnalyzer::visitForStatement(teleidoscope_rulesParser::ForStatementContext *context) {
    const std::unordered_map<std::string, int> oldTable = symbol_table;
     const bool old_forLoop = forLoop;

     forLoop = true;
     scope++;

     varDef = true;
     for (auto *entryStatement:context->entry)
         visit(entryStatement);
     varDef = false;

     visit(context->rvalue());


     for (auto *updateStatement: context->update)
         visit(updateStatement);


     for (auto *statement: context->statement())
         visit(statement);

     symbol_table = oldTable;
     forLoop = old_forLoop;
     scope --;
     return std::any{};
}

std::any semanticAnalyzer::visitContinueStatement(teleidoscope_rulesParser::ContinueStatementContext *context) {

     if (!forLoop) {
         erroneous = true;
         printError(context->start->getLine(), context->start->getCharPositionInLine(),
std::string("continue statement cannot reside outside the for loop "));
     }
     return {};
}

std::any semanticAnalyzer::visitBreakStatement(teleidoscope_rulesParser::BreakStatementContext *context) {
     if (!forLoop) {
         erroneous = true;
         printError(context->start->getLine(), context->start->getCharPositionInLine(),
std::string("break statement cannot reside outside the for loop "));
     }
     return {};
}

std::any semanticAnalyzer::visitMoreThan(teleidoscope_rulesParser::MoreThanContext *context) {
    visitChildren(context);
    return std::any{};
}

std::any semanticAnalyzer::visitUnequal(teleidoscope_rulesParser::UnequalContext *context) {
    visitChildren(context);
    return std::any{};
}

std::any semanticAnalyzer::visitSubtraction(teleidoscope_rulesParser::SubtractionContext *context) {
    visitChildren(context);
    return std::any{};
}

std::any semanticAnalyzer::visitEqual(teleidoscope_rulesParser::EqualContext *context) {
    visitChildren(context);
    return std::any{};
}

std::any semanticAnalyzer::visitDivision(teleidoscope_rulesParser::DivisionContext *context) {
    visitChildren(context);
     if (auto * rightOp = dynamic_cast<teleidoscope_rulesParser::FloatLiteralContext*>(context->rvalue()[1]))
         if (rightOp->literalValue == 0) {
             erroneous = true;
             printError(rightOp->NUMBER()->getSymbol()->getLine(), rightOp->NUMBER()->getSymbol()->getCharPositionInLine(),
    std::string("division by zero"));
         }
    return std::any{};
}



std::any semanticAnalyzer::visitLessThan(teleidoscope_rulesParser::LessThanContext *context) {
     visitChildren(context);
     return std::any{};
}


std::any semanticAnalyzer::visitMoreEqual(teleidoscope_rulesParser::MoreEqualContext *context) {
     visitChildren(context);
     return std::any{};
}

std::any semanticAnalyzer::visitNanLiteral(teleidoscope_rulesParser::NanLiteralContext *context) {
    return std::any{};
}

//possible limit that llvm will allow
std::any semanticAnalyzer::visitFloatLiteral(teleidoscope_rulesParser::FloatLiteralContext *context) {
    std::string floatString;
    if (context->MINUS() != nullptr) floatString.push_back('-');
    floatString+= context->NUMBER()->getText();
     try {
         context->literalValue = std::stod(floatString);
     }
      catch (const std::out_of_range& e) {
          erroneous = true;
          printError(context->NUMBER()->getSymbol()->getLine(), context->NUMBER()->getSymbol()->getCharPositionInLine(),
std::string("double literal is out of range."));
     }
     catch (const std::invalid_argument& e) {
         erroneous = true;
         printError(context->NUMBER()->getSymbol()->getLine(), context->NUMBER()->getSymbol()->getCharPositionInLine(),
std::string("should have been caught by a lexer: invalid double literal.")); //should never happen
         exit(9);
     }
     return std::any{};
}

std::any semanticAnalyzer::visitLessEqual(teleidoscope_rulesParser::LessEqualContext *context) {
     visitChildren(context);
     return std::any{};
}

std::any semanticAnalyzer::visitMultiplication(teleidoscope_rulesParser::MultiplicationContext *context) {
     visitChildren(context);
     return std::any{};
}

std::any semanticAnalyzer::visitAddition(teleidoscope_rulesParser::AdditionContext *context) {
     visitChildren(context);
     return std::any{};
}


std::any semanticAnalyzer::visitArguments(teleidoscope_rulesParser::ArgumentsContext *context) {
     visitChildren(context);
     return std::any{};
}

std::any semanticAnalyzer::visitParameters(teleidoscope_rulesParser::ParametersContext *context) {
     return std::any{};
}

std::any semanticAnalyzer::visitStatement(teleidoscope_rulesParser::StatementContext *context) {
     visitChildren(context);
     return {};
}

std::any semanticAnalyzer::visitLeStatement(teleidoscope_rulesParser::LeStatementContext *context) {
     visitChildren(context);
     return {};
}

std::any semanticAnalyzer::visitParenthesizedRvalue(teleidoscope_rulesParser::ParenthesizedRvalueContext *context) {
    visitChildren(context);
    return {};
}

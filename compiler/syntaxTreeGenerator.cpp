//
// Created by vuk on 12/9/26.
//

#include "syntaxTreeGenerator.h"
#include "generated/teleidoscope_rulesLexer.h"

antlr4::tree::ParseTree * syntaxTreeGenerator::getSyntaxTree( std::stringstream &stream) {
    antlr4::tree::ParseTree* tree ;
    //antlr4 objects must not die before tree is parsed
    static antlr4::ANTLRInputStream input(stream);
    static teleidoscope_rulesLexer lexer(&input);
    static antlr4::CommonTokenStream tokens(&lexer);
    static teleidoscope_rulesParser parser(&tokens);
    tree = parser.prog();

    if (parser.getNumberOfSyntaxErrors() != 0) return nullptr;
    return tree;
}

syntaxTreeGenerator & syntaxTreeGenerator::getSyntaxTreeGenerator() {
    static syntaxTreeGenerator stg;
    return stg;
}

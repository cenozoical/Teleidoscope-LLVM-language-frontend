//
// Created by vuk on 12/9/26.
//

#ifndef TELEIDOSCOPE_SYNTAXTREEGENERATOR_H
#define TELEIDOSCOPE_SYNTAXTREEGENERATOR_H

#include "generated/teleidoscope_rulesParser.h"
class syntaxTreeGenerator {
syntaxTreeGenerator () = default;
public:

antlr4::tree::ParseTree*  getSyntaxTree(  std::stringstream&);

static syntaxTreeGenerator & getSyntaxTreeGenerator();

syntaxTreeGenerator(const syntaxTreeGenerator&) = delete;
syntaxTreeGenerator& operator=(const syntaxTreeGenerator&) = delete;
syntaxTreeGenerator(syntaxTreeGenerator&&) = delete;
syntaxTreeGenerator& operator=(syntaxTreeGenerator&&) = delete;
};


#endif //TELEIDOSCOPE_SYNTAXTREEGENERATOR_H

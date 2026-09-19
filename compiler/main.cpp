#include <iostream>// TIP To <b>Run</b> code, press <shortcut actionId="Run"/> or click the <icon src="AllIcons.Actions.Execute"/> icon in the gutter.
#include <filesystem>

#include "machineCodeGenerator.h"
#include "irGenerator.h"
#include "irOptimizer.h"
#include "machineInfo.h"
#include "generated/teleidoscope_rulesLexer.h"
#include "generated/teleidoscope_rulesParser.h"
#include "semanticAnalyzer.h"
#include "preprocessor.h"
int main(int argc, const char * argv[]) {
    try //checking if specified target architecture is valid
    {
        machineInfo::getMachineInfo();
    }
    catch (std::runtime_error &e) {
        std::cerr << e.what();
        return -1;
    }

    if (argc != 2 ) {
        std::cerr << "expected input file path argument";
        return -1;
    }

    std::filesystem::path input_path, output_path;
    {
        input_path= argv[1];
        output_path = input_path;
        output_path.replace_extension(".o");
    }
    std::stringstream stream = preprocessor::getPreprocessor().process(input_path.string());


    antlr4::tree::ParseTree* tree ;
            //antlr4 objects must not die before tree is parsed
            antlr4::ANTLRInputStream input(stream);
            teleidoscope_rulesLexer lexer(&input);
            antlr4::CommonTokenStream tokens(&lexer);
            teleidoscope_rulesParser parser(&tokens);
            tree = parser.prog();
    if (parser.getNumberOfSyntaxErrors() != 0) {
        std::cerr << "input file syntactically incorrect";
        return -1;
    }
    //running semantic analysis, ir generation, ir optimizer and machine code generator
    if (!semanticAnalyzer::getSemanticAnalizer().traverseParseTree(tree)) return -1;
    auto ir =  irGenerator::getCodeGenVisitor().generateIR(tree, input_path.filename());
    // ir->print(llvm::outs(),nullptr);
    ir = irOptimizer::getIrOptimizer().optimizeModule(std::move(ir));
    // ir->print(llvm::outs(),nullptr);
    if (!machineCodeGenerator::getCodeGenerator().generateCode(std::move(ir), output_path))
    {
        std::cerr << "trouble generating machine code" << std::endl;
        return -1;
    }
}



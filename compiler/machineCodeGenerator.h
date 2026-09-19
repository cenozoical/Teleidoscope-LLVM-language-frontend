//
// Created by vuk on 9/13/26.
//

#ifndef TELEIDOSCOPE_CODEGENERATOR_H
#define TELEIDOSCOPE_CODEGENERATOR_H
#include "llvm/IR/Module.h"
#include <memory>
#include <string>


class machineCodeGenerator {

    machineCodeGenerator () = default;
public:


    static machineCodeGenerator & getCodeGenerator();


    machineCodeGenerator(const machineCodeGenerator&) = delete;
    machineCodeGenerator& operator=(const machineCodeGenerator&) = delete;
    machineCodeGenerator(machineCodeGenerator&&) = delete;
    machineCodeGenerator& operator=(machineCodeGenerator&&) = delete;

    bool generateCode(std::unique_ptr<llvm::Module>,  const std::string &);
};


#endif //TELEIDOSCOPE_CODEGENERATOR_H

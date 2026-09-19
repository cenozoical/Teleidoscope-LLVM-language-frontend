//
// Created by vuk on 9/13/26.
//

#include "machineCodeGenerator.h"
#include <iostream>

#include "machineInfo.h"
#include "llvm/IR/LegacyPassManager.h"
#include "llvm/Support/FileSystem.h"
#include "llvm/Support/TargetSelect.h"
#include "llvm/Support/raw_ostream.h"
#include "llvm/Target/TargetMachine.h"



machineCodeGenerator & machineCodeGenerator::getCodeGenerator() {
    static machineCodeGenerator machineCodeGenerator;
    return machineCodeGenerator;
}

bool machineCodeGenerator::generateCode(std::unique_ptr<llvm::Module>module, const std::string &output_path) {


    // opening a file stream for the destination object file
    std::error_code errorCode;
    llvm::raw_fd_ostream destFile(output_path, errorCode, llvm::sys::fs::OF_None);
    if (errorCode) {
        llvm::errs() << "LLVM CodeGen Error: Could not open file: " << errorCode.message() << "\n";
        return false;
    }

    // setting up the legacy PassManager to handle object emission passes
    llvm::legacy::PassManager passManager;
    auto fileType = llvm::CodeGenFileType::ObjectFile; // Tells LLVM to emit a binary object file (.o)

    if (machineInfo::getMachineInfo().getTargetMachine()->addPassesToEmitFile(passManager, destFile, nullptr, fileType)) {
        llvm::errs() << "LLVM CodeGen Error: TargetMachine cannot emit a file of this type\n";
        return false;
    }

    // running the code generation pass and flushing the generated code to file sysyem
    passManager.run(*module);
    destFile.flush();

    return true;
}

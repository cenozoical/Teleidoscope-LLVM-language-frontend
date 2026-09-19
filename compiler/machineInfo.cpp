//
// Created by vuk on 9/16/26.
//

#include "machineInfo.h"
#include "llvm/Target/TargetOptions.h"
#include "llvm/TargetParser/Host.h"
#include "llvm/MC/TargetRegistry.h"
#include "llvm/Support/TargetSelect.h"
#include <iostream>
machineInfo::machineInfo() {
#ifndef MANUAL_TARGET_TRIPLE
    llvm::InitializeNativeTarget();
    llvm::InitializeNativeTargetAsmParser();
    llvm::InitializeNativeTargetAsmPrinter();
    targetTriple = llvm::sys::getDefaultTargetTriple();
#else

    llvm::InitializeAllTargetInfos();
    llvm::InitializeAllTargets();
    llvm::InitializeAllTargetMCs();
    llvm::InitializeAllAsmParsers();
    llvm::InitializeAllAsmPrinters();
    targetTriple = MANUAL_TARGET_TRIPLE;
#endif

    /*
     Throws a runtime exception  if the requested target can't be found.
     From LLVM.org: "This generally occurs if we've forgotten to initialise the
     TargetRegistry or we have a bogus target triple."
 */
 std::string error;
    const llvm::Target* target = llvm::TargetRegistry::lookupTarget(targetTriple, error);
    if (!target) throw std::runtime_error(error);

    // Configuring the target machine specifications
    const std::string cpu = "generic";
    const std::string features;
    const llvm::TargetOptions options;

    targetMachine.reset(target->createTargetMachine(targetTriple, cpu, features, options, llvm::Reloc::PIC_));

}

machineInfo & machineInfo::getMachineInfo() {
    static machineInfo machine_info;
    return machine_info;
}

llvm::TargetMachine * machineInfo::getTargetMachine() {
    return targetMachine.get();
}

std::string& machineInfo::getTargetTriple() {
    return targetTriple;
}

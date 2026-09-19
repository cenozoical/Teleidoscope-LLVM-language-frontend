//
// Created by vuk on 9/16/26.
//

#ifndef TELEIDOSCOPE_MACHINEINFO_H
#define TELEIDOSCOPE_MACHINEINFO_H
#include <string>
#include "llvm/Target/TargetMachine.h"

class machineInfo {
    std::string targetTriple;
    std::unique_ptr<llvm::TargetMachine> targetMachine;

    machineInfo();
public :
    static machineInfo & getMachineInfo();



    machineInfo(const machineInfo&) = delete;
    machineInfo& operator=(const machineInfo&) = delete;
    machineInfo(machineInfo&&) = delete;
    machineInfo& operator=(machineInfo&&) = delete;

    llvm::TargetMachine * getTargetMachine();
    std::string& getTargetTriple();
};


#endif //TELEIDOSCOPE_MACHINEINFO_H

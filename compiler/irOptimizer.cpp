//
// Created by vuk on 9/15/26.
//

#include "irOptimizer.h"

#include "machineInfo.h"
#include "llvm/IR/PassManager.h"
#include "llvm/Passes/PassBuilder.h"
#include "llvm/Transforms/InstCombine/InstCombine.h"
#include "llvm/Transforms/Scalar/Reassociate.h"
#include "llvm/Transforms/Scalar/GVN.h"
#include "llvm/Transforms/Scalar/SimplifyCFG.h"
#include "llvm/Target/TargetMachine.h"
#include "llvm/Transforms/Utils/Mem2Reg.h"
#include "llvm/Analysis/TargetTransformInfo.h"

irOptimizer & irOptimizer::getIrOptimizer() {
    static irOptimizer irOptimizer;
    return irOptimizer;
}

std::unique_ptr<llvm::Module> irOptimizer::optimizeModule(std::unique_ptr<llvm::Module> module) {

    // creating analysis Managers
    llvm::LoopAnalysisManager LAM;
    llvm::FunctionAnalysisManager FAM;
    llvm::CGSCCAnalysisManager CGAM;
    llvm::ModuleAnalysisManager MAM;


    //analysis pass builder
    llvm::PassBuilder PB(machineInfo::getMachineInfo().getTargetMachine());

    //linking target info with passes
    FAM.registerPass([&] { return machineInfo::getMachineInfo().getTargetMachine()->getTargetIRAnalysis();});
    
    PB.registerModuleAnalyses(MAM);
    PB.registerCGSCCAnalyses(CGAM);
    PB.registerFunctionAnalyses(FAM);
    PB.registerLoopAnalyses(LAM);
    PB.crossRegisterProxies(LAM, FAM, CGAM, MAM);

    // building function level transform pass

    llvm::FunctionPassManager FPM;

    FPM.addPass(llvm::PromotePass());
    FPM.addPass(llvm::InstCombinePass());
    FPM.addPass(llvm::ReassociatePass());
    FPM.addPass(llvm::GVNPass());
    FPM.addPass(llvm::SimplifyCFGPass());

    // defining module pass manager and linking it to function level transform pass
    llvm::ModulePassManager MPM;
    MPM.addPass(createModuleToFunctionPassAdaptor(std::move(FPM)));

    // should runt the fpm on every function
    MPM.run(*module, MAM);

    return std::move(module);
}

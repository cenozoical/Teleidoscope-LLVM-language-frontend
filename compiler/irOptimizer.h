//
// Created by vuk on 9/15/26.
//

#ifndef TELEIDOSCOPE_IROPTIMIZER_H
#define TELEIDOSCOPE_IROPTIMIZER_H
#include "llvm/IR/Module.h"

class irOptimizer {
    irOptimizer () = default;
public:


    static irOptimizer & getIrOptimizer();

    std::unique_ptr<llvm::Module> optimizeModule(std::unique_ptr<llvm::Module>);

    irOptimizer(const irOptimizer&) = delete;
    irOptimizer& operator=(const irOptimizer&) = delete;
    irOptimizer(irOptimizer&&) = delete;
    irOptimizer& operator=(irOptimizer&&) = delete;
};


#endif //TELEIDOSCOPE_IROPTIMIZER_H

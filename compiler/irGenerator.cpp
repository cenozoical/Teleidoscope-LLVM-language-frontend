//
// Created by vuk on 8/24/26.
//

#include "irGenerator.h"

#include <llvm/ADT/PostOrderIterator.h>

#include "utilities.h"
#include "llvm/IR/Verifier.h"
#include "llvm/IR/Type.h"
#include "llvm/IR/Instructions.h"
#include "llvm/IR/Constants.h"
#include "llvm/IR/Function.h"
#include "machineInfo.h"

irGenerator & irGenerator::getCodeGenVisitor() {
    static irGenerator irGenerator;
    return irGenerator;
}

std::unique_ptr<llvm::Module> irGenerator::generateIR(antlr4::tree::ParseTree *root, std::string moduleName) {
    module = std::make_unique<llvm::Module>(moduleName, llvm_context);

    // specifying module's data layout and target
    module->setDataLayout(machineInfo::getMachineInfo().getTargetMachine()->createDataLayout());
    module->setTargetTriple(machineInfo::getMachineInfo().getTargetTriple());


    visit(root);
    // module->print(llvm::outs(), nullptr);

    return std::move(module);
}

std::any irGenerator::visitProg(teleidoscope_rulesParser::ProgContext *context) {
    visitChildren(context);
    return {};

}

std::any irGenerator::visitDefinition(teleidoscope_rulesParser::DefinitionContext *context) {
    auto* signature=utilities::any_cast<llvm::Function*>(visit(context->functionSignature())) ;


    {//setting up an entry block
        auto * entry_block= llvm::BasicBlock::Create(llvm_context, "entry", signature);
        builder.SetInsertPoint(entry_block);
    }

    for (auto &arg : signature->args())
        variable_map[std::string(arg.getName())] = builder.CreateAlloca(arg.getType(), nullptr, arg.getName());

    for (auto *st: context->statement()) {
        visit(st);
        if (builder.GetInsertBlock()->getTerminator() != nullptr) break;
    }

    if (builder.GetInsertBlock()->getTerminator() == nullptr) {
        auto *val = llvm::PoisonValue::get(signature->getReturnType());
        builder.CreateRet(val);
    }
    if (llvm::verifyFunction(*signature,&llvm::errs())) erroneous = true;
    variable_map.clear();

    return {};



}

std::any irGenerator::visitDeclaration(teleidoscope_rulesParser::DeclarationContext *context) {
    visitChildren(context);
    return {};
}
std::any irGenerator::visitFunctionSignature(teleidoscope_rulesParser::FunctionSignatureContext *context) {
    const std::vector<llvm::Type*> param_type (context->parameters()->ID().size(), llvm::Type::getDoubleTy(llvm_context));
    llvm::FunctionType *FT = llvm::FunctionType::get(llvm::Type::getDoubleTy(llvm_context), param_type, false);

    llvm::Function *function = llvm::Function::Create(FT, llvm::GlobalValue::ExternalLinkage, context->entry, module.get());

    for (uint64_t i = 0;auto &arg:function->args())
        arg.setName(context->parameters()->ID()[i++]->getText());

    return function;
}
std::any irGenerator::visitStatement(teleidoscope_rulesParser::StatementContext *context) {
    visitChildren(context);
    return {};
}

std::any irGenerator::visitLeStatement(teleidoscope_rulesParser::LeStatementContext *context) {
    visitChildren(context);
    return {};
}

std::any irGenerator::visitIfStatement(teleidoscope_rulesParser::IfStatementContext *context) {
    llvm::Function * current_f = builder.GetInsertBlock()->getParent();

    llvm::BasicBlock * ifBlock = llvm::BasicBlock::Create(llvm_context, "if", current_f);
    llvm::BasicBlock * elseBlock = llvm::BasicBlock::Create(llvm_context, "else", current_f);
    llvm::BasicBlock * afterBLock = llvm::BasicBlock::Create(llvm_context, "after", current_f);

    auto * rvalue = utilities::any_cast<llvm::Value*>(visit(context->rvalue()));

    auto *cmp = builder.CreateFCmpONE(rvalue, llvm::ConstantFP::get(llvm::Type::getDoubleTy(llvm_context), 0));

    builder.CreateCondBr(cmp, ifBlock,elseBlock);

    builder.SetInsertPoint(ifBlock);
    for (auto *st : context->if_) {
        visit(st);
        if (builder.GetInsertBlock()->getTerminator() != nullptr)   break;
    }
    if (context->if_single != nullptr) visit(context->if_single);
    if (builder.GetInsertBlock()->getTerminator() == nullptr) builder.CreateBr(afterBLock);

    builder.SetInsertPoint(elseBlock);
    for (auto *st : context->else_) {
        visit(st);
        if (builder.GetInsertBlock()->getTerminator() != nullptr) break;
    }
    if (context->else_single != nullptr) visit(context->else_single);
    if (builder.GetInsertBlock()->getTerminator() == nullptr) builder.CreateBr(afterBLock);

    builder.SetInsertPoint(afterBLock);
    return {};
}

std::any irGenerator::visitForStatement(teleidoscope_rulesParser::ForStatementContext *context) {
    auto * const old_update = for_update;
    auto * const old_after = after_for;
    const auto old_variable_map = variable_map;

    llvm::Function * current_f = builder.GetInsertBlock()->getParent();
    llvm::BasicBlock * forLoop = llvm::BasicBlock::Create(llvm_context, "for", current_f);
    llvm::BasicBlock * condBlock = llvm::BasicBlock::Create(llvm_context, "condition", current_f);
    llvm::BasicBlock * update = llvm::BasicBlock::Create(llvm_context, "update", current_f);
    llvm::BasicBlock * forEnd = llvm::BasicBlock::Create(llvm_context, "after", current_f);

    for_update = update;
    after_for = forEnd;

    {   // entry block
        varDef = true;
        for (auto *assignment: context->entry) visit(assignment);
        varDef = false;

        builder.CreateBr(condBlock);
    }
    {   //condition block
        builder.SetInsertPoint(condBlock);
        auto *condVal = utilities::any_cast<llvm::Value*>(visit(context->rvalue()));
        auto *cond = builder.CreateFCmpONE(condVal,llvm::ConstantFP::get(llvm::Type::getDoubleTy(llvm_context), 0));
        builder.CreateCondBr(cond, forLoop, forEnd);
    }
    {   //loop block
        builder.SetInsertPoint(forLoop);
        for (auto *st: context->statement()) {
            visit(st);
            if (builder.GetInsertBlock()->getTerminator() != nullptr) break;
        }
        if (builder.GetInsertBlock()->getTerminator() == nullptr) builder.CreateBr(update);

    }
    {   //update block
        builder.SetInsertPoint(update);
        for (auto *assignment : context->update) visit(assignment);
        builder.CreateBr(condBlock);
    }
    builder.SetInsertPoint(forEnd);

    for_update = old_update;
    after_for = old_after;
    variable_map = old_variable_map;

    return {};
}

std::any irGenerator::visitContinueStatement(teleidoscope_rulesParser::ContinueStatementContext *context) {
    builder.CreateBr(for_update);
    return {};
}

std::any irGenerator::visitBreakStatement(teleidoscope_rulesParser::BreakStatementContext *context) {
    builder.CreateBr(after_for);
    return {};
}
std::any irGenerator::visitAssignment(teleidoscope_rulesParser::AssignmentContext *context) {
    llvm::Value *var;
    if (varDef) {
        var = builder.CreateAlloca(llvm::Type::getDoubleTy(llvm_context),nullptr, context->ID()->getText());
        variable_map[context->ID()->getText()] = var;
    }
    else var = variable_map[context->ID()->getText()] ;
    auto *rvalue = utilities::any_cast<llvm::Value*>(visit(context->rvalue()));

    builder.CreateStore(rvalue, var);
    return {};
}
std::any irGenerator::visitAssignmentStatement(teleidoscope_rulesParser::AssignmentStatementContext *context) {
    visitChildren(context);
    return {};
}

std::any irGenerator::visitVariableDefinition(teleidoscope_rulesParser::VariableDefinitionContext *context) {
    varDef = true;
    visitChildren(context);
    varDef = false;

    return {};
}

std::any irGenerator::visitPrintRvalue(teleidoscope_rulesParser::PrintRvalueContext *context) {
    const std::string entry = "print.n";
    auto * f = module->getFunction(entry);
    if (f == nullptr) {
        const std::vector<llvm::Type*> param_type (1, llvm::Type::getDoubleTy(llvm_context));
        llvm::FunctionType *FT = llvm::FunctionType::get(llvm::Type::getVoidTy(llvm_context), param_type, false);
        f = llvm::Function::Create(FT, llvm::GlobalValue::ExternalLinkage, entry, module.get());
    }
    auto *rvalue = utilities::any_cast<llvm::Value*>(visit(context->rvalue()));
    std::vector <llvm::Value*> arg = {rvalue};
    builder.CreateCall(f, rvalue);

    return {};



}

std::any irGenerator::visitPrintString(teleidoscope_rulesParser::PrintStringContext *context) {
    const std::string entry = "print.s";
    auto * f = module->getFunction(entry);
    if (f == nullptr) {
        const std::vector<llvm::Type*> param_type (1, llvm::PointerType::getUnqual(llvm_context));
        llvm::FunctionType *FT = llvm::FunctionType::get(llvm::Type::getVoidTy(llvm_context), param_type, false);
        f = llvm::Function::Create(FT, llvm::GlobalValue::ExternalLinkage, entry, module.get());
    }
    std::string literal = context->STRING()->getText();
    literal = literal.substr(1, literal.size() - 2);
    const std::vector <llvm::Value*> arg = {builder.CreateGlobalStringPtr(literal)};
    builder.CreateCall(f, arg);

    return {};

}

std::any irGenerator::visitReadStatement(teleidoscope_rulesParser::ReadStatementContext *context) {
    const std::string entry = "read";
    auto * f = module->getFunction(entry);
    if (f == nullptr) {
        llvm::FunctionType *FT = llvm::FunctionType::get(llvm::Type::getDoubleTy(llvm_context), {}, false);
        f = llvm::Function::Create(FT, llvm::GlobalValue::ExternalLinkage, entry, module.get());
    }

    auto * ret = builder.CreateCall(f);
    auto * var = utilities::any_cast<llvm::Value*>(visit(context->variable()));
    builder.CreateStore(ret, var);

    return {};
}

std::any irGenerator::visitReturnStatement(teleidoscope_rulesParser::ReturnStatementContext *context) {
    if (context->rvalue() != nullptr) {
        auto *val = utilities::any_cast<llvm::Value*>(visit(context->rvalue()));
        builder.CreateRet(val);
    }
    else {
        llvm::Type * retType = builder.GetInsertBlock()->getParent()->getReturnType();
        auto *val = llvm::PoisonValue::get(retType);
        builder.CreateRet(val);
    }
    return {};
}



std::any irGenerator::visitUnequal(teleidoscope_rulesParser::UnequalContext *context) {
    auto *left = utilities::any_cast<llvm::Value *>(visit(context->rvalue()[0]));
    auto *right = utilities::any_cast<llvm::Value *>(visit(context->rvalue()[1]));

    auto * ui1_temp =  builder.CreateFCmpONE(left, right);// ui1_temp is a 1bit integer in the generated IR
    return std::make_any<llvm::Value*>(builder.CreateUIToFP(ui1_temp, llvm::Type::getDoubleTy(llvm_context)));
}
std::any irGenerator::visitEqual(teleidoscope_rulesParser::EqualContext *context) {
    auto *left = utilities::any_cast<llvm::Value *>(visit(context->rvalue()[0]));
    auto *right = utilities::any_cast<llvm::Value *>(visit(context->rvalue()[1]));

    auto * ui1_temp =  builder.CreateFCmpOEQ(left, right);// ui1_temp is a 1bit integer in the generated IR
    return std::make_any<llvm::Value*>(builder.CreateUIToFP(ui1_temp, llvm::Type::getDoubleTy(llvm_context)));
}
std::any irGenerator::visitMoreThan(teleidoscope_rulesParser::MoreThanContext *context) {
    auto *left = utilities::any_cast<llvm::Value *>(visit(context->rvalue()[0]));
    auto *right = utilities::any_cast<llvm::Value *>(visit(context->rvalue()[1]));

    auto * ui1_temp =  builder.CreateFCmpOGT(left, right);// ui1_temp is a 1bit integer in the generated IR
    return std::make_any<llvm::Value*>(builder.CreateUIToFP(ui1_temp, llvm::Type::getDoubleTy(llvm_context)));
}

std::any irGenerator::visitLessThan(teleidoscope_rulesParser::LessThanContext *context) {
    auto *left = utilities::any_cast<llvm::Value *>(visit(context->rvalue()[0]));
    auto *right = utilities::any_cast<llvm::Value *>(visit(context->rvalue()[1]));

    auto * ui1_temp =  builder.CreateFCmpOLT(left, right);// ui1_temp is a 1bit integer in the generated IR
    return std::make_any<llvm::Value*>(builder.CreateUIToFP(ui1_temp, llvm::Type::getDoubleTy(llvm_context)));
}

std::any irGenerator::visitMoreEqual(teleidoscope_rulesParser::MoreEqualContext *context) {
    auto *left = utilities::any_cast<llvm::Value *>(visit(context->rvalue()[0]));
    auto *right = utilities::any_cast<llvm::Value *>(visit(context->rvalue()[1]));

    auto * ui1_temp =  builder.CreateFCmpOGE(left, right);// ui1_temp is a 1bit integer in the generated IR
    return std::make_any<llvm::Value*>(builder.CreateUIToFP(ui1_temp, llvm::Type::getDoubleTy(llvm_context)));
}
std::any irGenerator::visitLessEqual(teleidoscope_rulesParser::LessEqualContext *context) {
    auto *left = utilities::any_cast<llvm::Value *>(visit(context->rvalue()[0]));
    auto *right = utilities::any_cast<llvm::Value *>(visit(context->rvalue()[1]));

    auto * ui1_temp =  builder.CreateFCmpOLE(left, right);// ui1_temp is a 1bit integer in the generated IR
    return std::make_any<llvm::Value*>(builder.CreateUIToFP(ui1_temp, llvm::Type::getDoubleTy(llvm_context)));
}


std::any irGenerator::visitSubtraction(teleidoscope_rulesParser::SubtractionContext *context) {
    auto *left = utilities::any_cast<llvm::Value *>(visit(context->rvalue()[0]));
    auto *right = utilities::any_cast<llvm::Value *>(visit(context->rvalue()[1]));

    return std::make_any<llvm::Value*>(builder.CreateFSub(left, right));
}


std::any irGenerator::visitDivision(teleidoscope_rulesParser::DivisionContext *context) {
    auto *left = utilities::any_cast<llvm::Value *>(visit(context->rvalue()[0]));
    auto *right = utilities::any_cast<llvm::Value *>(visit(context->rvalue()[1]));

    return std::make_any<llvm::Value*>(builder.CreateFDiv(left, right));
}





std::any irGenerator::visitMultiplication(teleidoscope_rulesParser::MultiplicationContext *context) {
    auto *left = utilities::any_cast<llvm::Value *>(visit(context->rvalue()[0]));
    auto *right = utilities::any_cast<llvm::Value *>(visit(context->rvalue()[1]));

    return std::make_any<llvm::Value*>(builder.CreateFMul(left, right));
}



std::any irGenerator::visitAddition(teleidoscope_rulesParser::AdditionContext *context) {
    auto *left = utilities::any_cast<llvm::Value *>(visit(context->rvalue()[0]));
    auto *right = utilities::any_cast<llvm::Value *>(visit(context->rvalue()[1]));

    return std::make_any<llvm::Value*>(builder.CreateFAdd(left, right));
}

std::any irGenerator::visitFloatLiteral(teleidoscope_rulesParser::FloatLiteralContext *context) {
    return std::make_any<llvm::Value*>(llvm::ConstantFP::get(llvm::Type::getDoubleTy(llvm_context), context->literalValue));
}

std::any irGenerator::visitNanLiteral(teleidoscope_rulesParser::NanLiteralContext *context) {
    return std::make_any<llvm::Value*>(llvm::ConstantFP::get(llvm::Type::getDoubleTy(llvm_context), -11111111111));
}

std::any irGenerator::visitRvalueVar(teleidoscope_rulesParser::RvalueVarContext *context) {
    auto * var = utilities::any_cast<llvm::Value * >(visit(context->variable()));
    return  std::make_any<llvm::Value*>(builder.CreateLoad(llvm::Type::getDoubleTy(llvm_context), var));
}
std::any irGenerator::visitVariable(teleidoscope_rulesParser::VariableContext *context) {
    return variable_map[context->ID()->getText()];
}




std::any irGenerator::visitCallStatement(teleidoscope_rulesParser::CallStatementContext *context) {
    visitChildren(context);
    return {};
}

std::any irGenerator::visitRvalueCall(teleidoscope_rulesParser::RvalueCallContext *context) {
    return visit(context->functionCall());
}
std::any irGenerator::visitFunctionCall(teleidoscope_rulesParser::FunctionCallContext *context) {
    const std::string entry = context->ID()->getText() + '.' + std::to_string(context->arguments()->rvalue().size());
    llvm::Function *f = module->getFunction(entry);

    const auto args = utilities::any_cast<std::vector<llvm::Value*>>(visit(context->arguments()));
    return std::make_any<llvm::Value*>(builder.CreateCall(f, args));
}

std::any irGenerator::visitArguments(teleidoscope_rulesParser::ArgumentsContext *context) {
    std::vector <llvm::Value*> args;
    for (auto *arg:context->rvalue())
        args.push_back(utilities::any_cast<llvm::Value*>(visit(arg)));
    return args;
}

std::any irGenerator::visitParameters(teleidoscope_rulesParser::ParametersContext *context) {
    return {};
}

std::any irGenerator::visitParenthesizedRvalue(teleidoscope_rulesParser::ParenthesizedRvalueContext *context) {
    return visit(context->rvalue());
}

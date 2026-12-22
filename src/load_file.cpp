#include "load_file.hpp"

#include <llvm/Support/Errc.h>
#include <llvm/Support/FileSystem.h>

#include <cstddef>
#include <expected>
#include <memory>
#include <optional>
#include <sstream>
#include <string>
#include <system_error>
#include <vector>

#include "llvm/IR/LLVMContext.h"
#include "llvm/IR/Module.h"
#include "llvm/IR/PassManager.h"
#include "llvm/IRReader/IRReader.h"
#include "llvm/Passes/PassBuilder.h"
#include "llvm/Support/Path.h"
#include "llvm/Support/Program.h"
#include "llvm/Support/SourceMgr.h"
#include "llvm/Transforms/Utils/Mem2Reg.h"

std::unique_ptr<llvm::Module> load_file::load_llvm_ir_to_memory(
    const std::string& llvm_ir_file, llvm::LLVMContext& ctx) {
  // err string builder

  std::error_code err;

  // Load module into memory

  llvm::SMDiagnostic diag;
  return llvm::parseIRFile(llvm_ir_file, diag, ctx);
}

// llvm mem2reg SSA run
std::unique_ptr<llvm::Module> load_file::mem2reg(
    std::unique_ptr<llvm::Module> module) {
  if (!module) return std::nullptr_t();

  llvm::LoopAnalysisManager LAM;
  llvm::FunctionAnalysisManager FAM;
  llvm::CGSCCAnalysisManager CGAM;
  llvm::ModuleAnalysisManager MAM;

  llvm::PassBuilder PB;
  PB.registerModuleAnalyses(MAM);
  PB.registerCGSCCAnalyses(CGAM);
  PB.registerFunctionAnalyses(FAM);
  PB.registerLoopAnalyses(LAM);
  PB.crossRegisterProxies(LAM, FAM, CGAM, MAM);

  llvm::FunctionPassManager FPM;
  FPM.addPass(llvm::PromotePass());

  llvm::ModulePassManager MPM;
  MPM.addPass(llvm::createModuleToFunctionPassAdaptor(std::move(FPM)));
  MPM.run(*module, MAM);

  return module;
}

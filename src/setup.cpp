#include "setup.h"

#include <llvm/Support/Errc.h>
#include <llvm/Support/FileSystem.h>

#include <expected>
#include <memory>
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

std::expected<std::string, std::string> SETUP::cpp_to_llvm_ir(
    std::string input_file, std::string options) {
  // err string builder
  std::ostringstream err_str_builder;
  std::error_code err;

  // Search for clang++
  llvm::ErrorOr<std::string> clang_path =
      llvm::sys::findProgramByName("clang++");

  if (!clang_path) {
    err_str_builder << "Cannot find clang++" << std::endl;
    return std::unexpected(err_str_builder.str());
  }

  // output file name: /tmp/cbounded++/<name>.ll
  llvm::StringRef stem = llvm::sys::path::stem(input_file);
  std::string output_file = "/tmp/cbounded++/" + stem.str() + ".ll";

  std::vector<llvm::StringRef> args = {
      *clang_path,           "-S",       "-emit-llvm", "-Xclang",
      "-disable-O0-optnone", input_file, "-o",         output_file};

  // Create directory if not exists
  err = llvm::sys::fs::create_directories("/tmp/cbounded++");
  if (err) {
    err_str_builder << "Cannot create temporary directory /tmp/cbounded++:"
                    << err.message() << std::endl;
    return std::unexpected(err_str_builder.str());
  }
  err = llvm::sys::fs::remove(output_file);
  if (err) {
    err_str_builder << "Cannot remove temporary directory /tmp/cbounded++:"
                    << err.message() << std::endl;
    return std::unexpected(err_str_builder.str());
  }

  // Run clang on file to generate the .ll file
  std::string err_msg;

  int rc = llvm::sys::ExecuteAndWait(*clang_path, args,
                                     /*Env=*/std::nullopt,
                                     /*Redirects=*/{},
                                     /*SecondsToWait=*/0,
                                     /*MemoryLimit=*/0, &err_msg);

  if (rc != 0) {
    err_str_builder << "clang++ failure (exit code " << rc << ")" << std::endl;
    if (!err_msg.empty()) err_str_builder << ": " << err_msg;
    err_str_builder << "\n";
    return std::unexpected(err_str_builder.str());
  }

  return output_file;
}

std::expected<std::unique_ptr<llvm::Module>, std::string>
SETUP::load_llvm_ir_to_memory(std::string llvm_ir_file,
                              llvm::LLVMContext& ctx) {
  // err string builder

  std::ostringstream err_str_builder;
  std::error_code err;

  // Load module into memory

  llvm::SMDiagnostic diag;
  std::unique_ptr<llvm::Module> module =
      llvm::parseIRFile(llvm_ir_file, diag, ctx);
  if (!module) {
    err_str_builder << "Cannot parse IR file: " << diag.getMessage().str()
                    << std::endl;
    return std::unexpected(err_str_builder.str());
  }

  // llvm mem2reg SSA run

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

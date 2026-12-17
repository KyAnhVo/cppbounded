#ifndef SETUP_H
#define SETUP_H

#include <llvm/IR/LLVMContext.h>
#include <llvm/IR/Module.h>

#include <expected>
#include <string>

namespace SETUP {
/**
 * From the input file path and the options, construct the llvm .ll file without
 * being an ssa necessarily
 */
std::expected<std::string, std::string> cpp_to_llvm_ir(
    std::string input_file_path, std::string options);

/**
 * From the llvm ir file (.ll), load it into memory via llvm::Module
 */
std::expected<std::unique_ptr<llvm::Module>, std::string>
load_llvm_ir_to_memory(std::string llvm_ir_file, llvm::LLVMContext& ctx);
}  // namespace SETUP

#endif

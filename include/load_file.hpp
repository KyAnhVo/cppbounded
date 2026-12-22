#ifndef CPPBOUNDED_LOAD_FILE_H
#define CPPBOUNDED_LOAD_FILE_H

#include <llvm/ADT/SmallString.h>
#include <llvm/IR/LLVMContext.h>
#include <llvm/IR/Module.h>

#include <memory>
#include <optional>
#include <string>
#include <vector>

namespace load_file {

/** Each entry maps to an element in the compile_commands.json entry */
struct CompileEntry {
    /** Working directory of the original compile command */
    std::string dir;
    /** source file path */
    std::string file;
    /** full argv (compiler at argv[0]) */
    std::vector<std::string> args;
};

/**
 * Find the compilation database (compile_commands.json) from the build
 * directory and parse it
 */
std::optional<std::vector<CompileEntry>>
load_compilation_database(const std::string& build_dir);

/** From the CompileEntry, construct the llvm .ll file */
std::optional<std::string> cpp_to_llvm_ir(const CompileEntry&);

/**
 * From the llvm ir file (.ll), load it into memory via llvm::Module.
 */
std::unique_ptr<llvm::Module>
load_llvm_ir_to_memory(const std::string& llvm_ir_file, llvm::LLVMContext& ctx);

/**
 * Link the modules together, use the ctx passed in as the context of the
 * linked module
 */
std::unique_ptr<llvm::Module>
link_modules(std::vector<std::unique_ptr<llvm::Module>>&& modules,
             llvm::LLVMContext& ctx);

/**
 * Perform mem2reg (turn to ssa) on an llvm module. Returns nullptr
 * if the passed in module is a null ptr.
 */
std::unique_ptr<llvm::Module> mem2reg(std::unique_ptr<llvm::Module>);
} // namespace load_file

#endif

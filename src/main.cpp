#include <llvm/ADT/StringRef.h>
#include <llvm/IR/LLVMContext.h>
#include <llvm/IR/Module.h>
#include <llvm/Support/FileSystem.h>

#include <expected>
#include <iostream>
#include <memory>
#include <string>
#include <system_error>

#include "setup.h"

int main(int argc, char* argv[]) {
  // Get the file name
  if (argc < 2) {
    std::cerr << "Usage: cbounded++ <input>.cpp [-I <options>]" << std::endl;
    exit(1);
  }
  std::string input_file = argv[1];

  // setup
  llvm::LLVMContext ctx;
  std::error_code err;

  // read the file
  std::string output_file =
      SETUP::cpp_to_llvm_ir(input_file, "")
          .or_else([](const std::string& err)
                       -> std::expected<std::string, std::string> {
            std::cerr << err << std::endl;
            exit(1);
            return "";
          })
          .value();

  // and load the llvm ssa ir
  std::unique_ptr<llvm::Module> module =
      SETUP::load_llvm_ir_to_memory(output_file, ctx)
          .or_else(
              [](const std::string& err)
                  -> std::expected<std::unique_ptr<llvm::Module>, std::string> {
                std::cerr << err << std::endl;
                exit(1);
                return nullptr;
              })
          .value();

  err = llvm::sys::fs::remove(output_file);
  if (err) {
    std::cerr << "Cannot remove temp item" << std::endl;
    return 1;
  }

  return 0;
}

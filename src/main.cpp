#include <llvm/ADT/StringRef.h>
#include <llvm/IR/LLVMContext.h>
#include <llvm/IR/Module.h>
#include <llvm/Support/FileSystem.h>

#include <iostream>
#include <string>

#include "ssa_navigator.hpp"

int main(int argc, char* argv[]) {
  // Get the file name
  if (argc < 2) {
    std::cerr << "Usage: cbounded++ [build_dir]" << std::endl;
    exit(1);
  }
  std::string build_dir = argv[1];
  ssa_nav::SSAModule module(build_dir);

  return 0;
}

#include "ssa_navigator.h"

#include <llvm/IR/LLVMContext.h>
#include <llvm/IR/Module.h>
#include <llvm/Support/raw_os_ostream.h>

void SSA_NAVIGATOR::check_include() {
  llvm::LLVMContext ctx;
  llvm::Module m("test", ctx);
  llvm::outs() << "LLVM module: " << m.getName() << "\n";
}

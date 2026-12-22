#ifndef CPPBOUNDED_SSA_NAVIGATOR_H
#define CPPBOUNDED_SSA_NAVIGATOR_H

#include <llvm/IR/LLVMContext.h>
#include <llvm/IR/Module.h>

#include <cstddef>
#include <memory>
#include <string>

namespace ssa_nav {

/**
 * Represents a program's module, consists of all the cpp files of the program.
 *
 * @Note: Only movable, non-copyable
 */
class SSAModule {
    llvm::LLVMContext ctx;
    std::unique_ptr<llvm::Module> module;

  public:
    // ================== Constructors / Destructors =====================

    SSAModule() = delete;
    SSAModule(const SSAModule& other) = delete;
    SSAModule& operator=(const SSAModule&) = delete;

    /**
     * Construct via a build path
     *
     * @Note If construction fails, is_error() is true.
     */
    SSAModule(std::string build_path);

    ~SSAModule();
    SSAModule(SSAModule&& other);
    SSAModule& operator=(SSAModule&& other);

    // ====================== conversion operators ======================

    explicit operator bool() const noexcept
    {
        return this->module != std::nullptr_t();
    }

    // ======================= Actual logics ============================
};

}; // namespace ssa_nav

#endif

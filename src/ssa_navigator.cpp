#include "ssa_navigator.hpp"

#include <llvm/IR/LLVMContext.h>

#include <string>

#include "load_file.hpp"

ssa_nav::SSAModule::SSAModule(std::string build_dir) : ctx(), module()
{
    // setup
    llvm::LLVMContext ctx;
    std::error_code err;

    std::optional<std::vector<load_file::CompileEntry>> compile_entries =
        load_file::load_compilation_database(build_dir);
    if (!compile_entries.has_value()) {
        return;
    }

    std::vector<std::unique_ptr<llvm::Module>> modules;
    for (auto& compile_entry : compile_entries.value()) {
        auto ll_path = load_file::cpp_to_llvm_ir(compile_entry);
        if (!ll_path.has_value())
            return;

        auto module = load_file::load_llvm_ir_to_memory(ll_path.value(), ctx);
        if (!module)
            return;

        modules.push_back(std::move(module));
    }

    this->module =
        load_file::mem2reg(load_file::link_modules(std::move(modules), ctx));
}

# Compile options of recompiled guest code (the generated shards), Mac and Switch.
# nxfpc: PowerPC fuses only fmadd/fmsub/fnmadd/fnmsub (std::fma in the semantics). A separate guest
# fmul + fadd must round twice. GCC's GNU C++ default (-ffp-contract=fast) fuses them across
# statements, clang's default (on) within one expression.
function(nwiiu_generated_compile_options target)
    target_compile_options(${target} PRIVATE $<$<NOT:$<CXX_COMPILER_ID:MSVC>>:-ffp-contract=off>)
endfunction()

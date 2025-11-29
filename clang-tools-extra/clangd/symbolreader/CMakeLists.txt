set(LLVM_LINK_COMPONENTS
    Support
    )

add_clang_executable(clangd-symbol-reader
  SymbolReaderMain.cpp
  )

clang_target_link_libraries(clangd-symbol-reader
  PRIVATE
  clangAST
  clangBasic
  clangFrontend
  clangIndex
  clangLex
  clangTooling
)
target_link_libraries(clangd-symbol-reader
  PRIVATE
  clangDaemon
  clangdSupport
)

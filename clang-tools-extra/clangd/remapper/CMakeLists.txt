set(LLVM_LINK_COMPONENTS
    Support
    )

add_clang_executable(clangd-index-remapper
  IndexPathMapperMain.cpp
  )

clang_target_link_libraries(clangd-index-remapper
  PRIVATE
  clangAST
  clangBasic
  clangFrontend
  clangIndex
  clangLex
  clangTooling
)
target_link_libraries(clangd-index-remapper
  PRIVATE
  clangDaemon
  clangdSupport
)

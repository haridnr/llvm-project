//===--- SymbolReaderMain.cpp -----------------------------------------*- C++-*-===//
//
// Part of the LLVM Project, under the Apache License v2.0 with LLVM Exceptions.
// See https://llvm.org/LICENSE.txt for license information.
// SPDX-License-Identifier: Apache-2.0 WITH LLVM-exception
//
//===----------------------------------------------------------------------===//
//
// clangd-symbol-reader is a tool to gather index data (symbols, xrefs) from source.
//
//===----------------------------------------------------------------------===//

#include "CompileCommands.h"
#include "Compiler.h"
#include "index/IndexAction.h"
#include "index/Merge.h"
#include "index/Ref.h"
#include "index/Serialization.h"
#include "index/Symbol.h"
#include "index/SymbolCollector.h"
#include "support/Logger.h"
#include "clang/Tooling/ArgumentsAdjusters.h"
#include "clang/Tooling/Execution.h"
#include "clang/Tooling/Tooling.h"
#include "llvm/Support/CommandLine.h"
#include "llvm/Support/Signals.h"
#include <utility>

namespace clang {
namespace clangd {
namespace {

static constexpr char Overview[] = R"(
  Prints out the symbols from a clangd static index file
  Works for both .idx and .yaml based static index

  Example usage:

  $ clangd-symbol-reader --path-to-static-index=clangd.idx
  )";

static llvm::cl::opt<std::string> StaticIndexPath{
    "path-to-static-index",
    llvm::cl::desc("path to the static index file."),
    llvm::cl::Required
};
}
  // namespace
} // namespace clangd
} // namespace clang

int main(int argc, const char **argv) {
  using namespace clang::clangd;
  llvm::sys::PrintStackTraceOnErrorSignal(argv[0]);
  
  llvm::cl::ParseCommandLineOptions(argc, argv, Overview);

  auto Buffer = llvm::MemoryBuffer::getFile(StaticIndexPath);
  if (!Buffer) {
      clang::clangd::elog("Can't open {0}: {1}", StaticIndexPath, Buffer.getError().message());
      return 1;
  }

  auto filePathStrMatch = "";
  if (auto I = readIndexFile(Buffer->get()->getBuffer(), clang::clangd::SymbolOrigin::Static)) {
      if (I->Symbols) {
          for (const auto &Sym : *I->Symbols) {
              auto& loc = Sym.Definition;
              auto filePath = std::string(loc.FileURI);
              if(filePath.find(filePathStrMatch)!=std::string::npos) {
                  auto path = filePath.substr(filePath.find(":")+3, filePath.length()); // the +3 is to remove file:/// in the URI
                  llvm::outs() << Sym.Scope<<Sym.Name << " , " << path << "," << loc.Start.line()+1 << ":" << loc.Start.column()+1 << "\n";
              }
          }
      }
  }
  return 0;
}

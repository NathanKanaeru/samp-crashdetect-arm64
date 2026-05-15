// Copyright (c) 2011-2020 Zeex
// All rights reserved.
//
// Redistribution and use in source and binary forms, with or without
// modification, are permitted provided that the following conditions are met:
//
// 1. Redistributions of source code must retain the above copyright notice,
//    this list of conditions and the following disclaimer.
// 2. Redistributions in binary form must reproduce the above copyright notice,
//    this list of conditions and the following disclaimer in the documentation
//    and/or other materials provided with the distribution.
//
// THIS SOFTWARE IS PROVIDED BY THE COPYRIGHT HOLDERS AND CONTRIBUTORS "AS IS"
// AND ANY EXPRESS OR IMPLIED WARRANTIES, INCLUDING, BUT NOT LIMITED TO, THE
// IMPLIED WARRANTIES OF MERCHANTABILITY AND FITNESS FOR A PARTICULAR PURPOSE
// ARE DISCLAIMED. IN NO EVENT SHALL THE COPYRIGHT OWNER OR CONTRIBUTORS BE
// LIABLE FOR ANY DIRECT, INDIRECT, INCIDENTAL, SPECIAL, EXEMPLARY, OR
// CONSEQUENTIAL DAMAGES (INCLUDING, BUT NOT LIMITED TO, PROCUREMENT OF
// SUBSTITUTE GOODS OR SERVICES; LOSS OF USE, DATA, OR PROFITS; OR BUSINESS
// INTERRUPTION) HOWEVER CAUSED AND ON ANY THEORY OF LIABILITY, WHETHER IN
// CONTRACT, STRICT LIABILITY, OR TORT (INCLUDING NEGLIGENCE OR OTHERWISE)
// ARISING IN ANY WAY OUT OF THE USE OF THIS SOFTWARE, EVEN IF ADVISED OF THE
// POSSIBILITY OF SUCH DAMAGE.

#ifndef OS_H
#define OS_H

#include <string>
#include <vector>

#if defined __GNUC__ || (defined _MSC_VER && _MSC_VER >= 1600)
  #include <stdint.h>
  namespace os {
    using ::int32_t;
    using ::uint32_t;
    using ::uintptr_t;
  }
#elif defined _WIN32
  namespace os {
    typedef signed __int32 int32_t;
    typedef unsigned __int32 uint32_t;
  }
#endif

namespace os {

class Context;

typedef void (*CrashHandler)(const Context &context);
typedef void (*InterruptHandler)(const Context &context);

class Context {
 public:
  struct Registers {
#if defined __i386__ || defined _M_IX86
    uint32_t eax, ebx, ecx, edx, esi, edi, ebp, esp, eip, eflags;
#elif defined __amd64__ || defined _M_AMD64
    uint64_t rax, rbx, rcx, rdx, rsi, rdi, rbp, rsp, rip, rflags;
#elif defined __aarch64__ || defined _M_ARM64
    uint64_t x[31];
    uint64_t sp;
    uint64_t pc;
    uint64_t pstate;
#endif
  };

  Context(): native_context_(nullptr) {}
  Context(void *native_context): native_context_(native_context) {}
  Context(const Context &) = delete;
  Context &operator=(const Context &) = delete;

  void *native_context() const {
    return native_context_;
  }

  Registers GetRegisters() const;

 private:
  void *native_context_;
};

class Module {
 public:
  Module(const std::string &name, uintptr_t base_address, uintptr_t size)
    : name_(name),
      base_address_(base_address),
      size_(size)
  {
  }

  const std::string &name() const {
    return name_;
  }

  uintptr_t base_address() const {
    return base_address_;
  }

  uintptr_t size() const {
    return size_;
  }

 private:
  std::string name_;
  uintptr_t base_address_;
  uintptr_t size_;
};

void GetLoadedModules(std::vector<Module> &modules);
std::string GetModuleName(void *address);

void SetCrashHandler(CrashHandler handler);
void SetInterruptHandler(InterruptHandler handler);

} // namespace os

#endif // !OS_H

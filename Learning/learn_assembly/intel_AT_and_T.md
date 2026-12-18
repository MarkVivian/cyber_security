# INTEL VS AT&T SYNTAX

---
## Table of content
- [INTEL VS AT\&T SYNTAX](#intel-vs-att-syntax)
  - [Table of content](#table-of-content)
  - [1. How to recognise one over the other](#1-how-to-recognise-one-over-the-other)
    - [Operand size](#operand-size)
  - [2. Memory operands side by side](#2-memory-operands-side-by-side)
    - [Other common differences](#other-common-differences)
  - [3. The example program](#3-the-example-program)
  - [4. AT\&T syntax, 32-bit MinGW](#4-att-syntax-32-bit-mingw)
    - [What each instruction does](#what-each-instruction-does)
    - [The stack frame this builds (32-bit)](#the-stack-frame-this-builds-32-bit)
    - [The `.cfi_*` lines (debugger and unwinder information)](#the-cfi_-lines-debugger-and-unwinder-information)
    - [Other directives in the listing](#other-directives-in-the-listing)
  - [5. Intel syntax, 64-bit MinGW](#5-intel-syntax-64-bit-mingw)
    - [What each instruction does](#what-each-instruction-does-1)
    - [The `.seh_*` lines](#the-seh_-lines)
    - [The 48 bytes: shadow space plus locals](#the-48-bytes-shadow-space-plus-locals)
    - [Why 48 (64-bit) and why 16 (32-bit)?](#why-48-64-bit-and-why-16-32-bit)
  - [6. Producing these listings yourself](#6-producing-these-listings-yourself)
  - [Quick rules](#quick-rules)
---

Both syntaxes describe the **same machine code**. They are two ways of writing the same instructions. Tools you will meet in reverse engineering use both: `gcc -S` and `gdb` default to AT&T on Linux, while IDA, Ghidra, most Windows tools and the NASM you write by hand use Intel.

## 1. How to recognise one over the other

| Signal | AT&T syntax | Intel syntax |
|--------|-------------|---|
| Register | `%eax`, `%ebx` | `eax`, `ebx` |
| Immediate (constant) | `$0x1`, `$23` | `0x1`, `23` |
| Memory access | `(%eax)`, `12(%ebx)` | `[eax]`, `[ebx+12]` |
| Operand size | suffix on the mnemonic: `movl`, `addl` | keyword on the memory operand: `DWORD PTR [ebx]` |
| Operand order | `source, destination` | `destination, source` |

> **Fact-check:** the original wrote the Intel memory access as `(eax)`. Intel syntax uses **square brackets**: `[eax]`. Round brackets are the AT&T form.

The order is the one that causes the most mistakes. `mov eax, ebx` in Intel copies EBX into EAX. The same instruction in AT&T is `mov %ebx, %eax`, so the **last** operand is the destination. A good trick is to read AT&T "left to right as English": move *this* to *that*.

### Operand size

1. **AT&T** puts the size in the mnemonic: `b` = byte (1), `w` = word (2), `l` = long (4), `q` = quad (8).
2. **Intel** puts the size on the memory operand: `BYTE PTR`, `WORD PTR`, `DWORD PTR`, `QWORD PTR`.
3. When a register already fixes the size, the suffix can be dropped in AT&T (`mov %esp, %ebp` is accepted). Compiler output almost always keeps it (`movl`, `pushl`).

## 2. Memory operands side by side

- The original showed three equivalences. In full:

    | Intel | AT&T |
    |---|---|
    | `[eax]` | `(%eax)` |
    | `[ebx+12]` | `12(%ebx)` |
    | `[ebx-12]` | `-12(%ebx)` |
    | `[ebx + ecx*4 + 8]` | `8(%ebx,%ecx,4)` |
    | `[ecx*4]` | `(,%ecx,4)` |
    | `[label]` (contents) | `label` (contents) |
    | address of `label` | `$label` |

- The general shapes are:

    ```text
    Intel:   [ base + index*scale + displacement ]
    AT&T:    displacement ( base , index , scale )
    ```

- The original also said that `12[ebx]` is equal to `[ebx+12]` in Intel syntax (and `-12[ebx]` to `[ebx-12]`). That is true for the GNU assembler's Intel mode and for MASM, and it is the form GCC prints, as in the listing later (`DWORD PTR -4[rbp]`).

> **Fact-check:** the `disp[reg]` form is **not** accepted by NASM. NASM wants the displacement inside the brackets: `[rbp-4]`. When you write your own NASM code, use `[rbp-4]`, and expect to read `-4[rbp]` in compiler output.

### Other common differences

| Intel | AT&T | Meaning |
|---|---|---|
| `mov eax, ebx` | `movl %ebx, %eax` | copy |
| `mov rax, rbx` | `movq %rbx, %rax` | copy, 64-bit |
| `mov BYTE PTR [ebx], 2` | `movb $2, (%ebx)` | store a byte |
| `mov DWORD PTR [ebx], 2` | `movl $2, (%ebx)` | store 4 bytes |
| `mov QWORD PTR [rbx], 2` | `movq $2, (%rbx)` | store 8 bytes |
| `movzx eax, BYTE PTR [ebx]` | `movzbl (%ebx), %eax` | load a byte, zero-extend |
| `movsx eax, BYTE PTR [ebx]` | `movsbl (%ebx), %eax` | load a byte, sign-extend |
| `movsxd rax, ebx` | `movslq %ebx, %rax` | sign-extend 32 to 64 bits |
| `cdq` | `cltd` | sign-extend EAX into EDX:EAX |
| `cqo` | `cqto` | sign-extend RAX into RDX:RAX |
| `cdqe` | `cltq` | sign-extend EAX into RAX |
| `jmp rax` | `jmp *%rax` | indirect jump (note the `*`) |
| `mov rax, fs:[0x28]` | `movq %fs:0x28, %rax` | segment-relative load |

The last row is worth remembering: `%fs:0x28` is where Linux x86-64 programs read the **stack canary**, so you will see it at the start and end of any function compiled with stack protection.

In AT&T, `$` means "a constant", and it also means "the address of this label". Without `$`, a bare label means the memory at that label, like the NASM `[var]` versus `var` difference you already know, but written the opposite way round.

---

## 3. The example program

```c
#include <stdio.h>
int main(){
    int age = 23;
    return 0;
}
```

- The two listings below are not from Linux. Both come from **MinGW** (GCC on Windows). You can see this from the leading extra underscores (`_main`, `___main`), from the `.def ... .endef` lines, and from `.seh_*` directives. They are also compiled **without optimisation**, which is why the program bothers to store `age` even though nobody reads it. With `-O2` the compiler would remove the store.

> **Fact-check (context for the next two sections):** the first listing is **32-bit** (`pushl %ebp`, `%esp`, 4-byte pushes), and the second is **64-bit** (`rbp`, `rsp`, `sub rsp, 48`). They are different programs for different ABIs. They do the same job, which is why comparing them is useful.

## 4. AT&T syntax, 32-bit MinGW

```asm
        .file   "test.c"
        .def    ___main;        .scl    2;      .type   32;     .endef
        .text
        .globl  _main
        .def    _main;  .scl    2;      .type   32;     .endef
_main:
LFB10:
        .cfi_startproc
        pushl   %ebp
        .cfi_def_cfa_offset 8
        .cfi_offset 5, -8
        movl    %esp, %ebp
        .cfi_def_cfa_register 5
        andl    $-16, %esp
        subl    $16, %esp
        call    ___main
        movl    $23, 12(%esp)
        movl    $0, %eax
        leave
        .cfi_restore 5
        .cfi_def_cfa 4, 4
        ret
        .cfi_endproc
LFE10:
        .ident  "GCC: (MinGW.org GCC-6.3.0-1) 6.3.0"
```

### What each instruction does

| Line | Meaning |
|---|---|
| `pushl %ebp` | Save the caller's frame pointer on the stack |
| `movl %esp, %ebp` | EBP = ESP: the new frame base (AT&T order: source first, so ESP is copied **into** EBP) |
| `andl $-16, %esp` | Round ESP **down** to a multiple of 16 (`-16` is `0xFFFFFFF0`, so the AND clears the low 4 bits) |
| `subl $16, %esp` | Reserve 16 bytes for locals |
| `call ___main` | Windows-only startup call (explained below) |
| `movl $23, 12(%esp)` | `age = 23`. The 4 bytes at ESP + 12 receive the constant 23 |
| `movl $0, %eax` | Set the return value of `main` to 0 (the `return 0;`) |
| `leave` | Undo the frame: `movl %ebp, %esp` then `popl %ebp` |
| `ret` | Pop the return address into EIP |

> **Fact-check (three fixes):**
> 1. The original said `andl $-16, %esp` aligns ESP "to the nearest multiple of 16". It always rounds **down** to the next lower multiple of 16 (or leaves it alone if it is already one). It also said "the CPU requires" this. It is the **calling convention** (and the needs of SSE instructions) that require it, not a hardware rule for every call. And the phrase "in AT&T syntax" is misplaced: the alignment has nothing to do with the syntax.
> 2. The original said `movl $0, %eax` "tells the OS that the program executed successfully". It only sets the return value of `main`. The C startup code that called `main` takes that value and passes it to `exit()`, and **that** hands the exit status to the OS. The OS does not read EAX from `main` directly. (Exit code 0 meaning success is a convention shared by C and the OS.)
> 3. The original called `___main` "a windows specific function that performs some initialization". That is right: in MinGW and Cygwin it runs global constructors and related setup. It does not exist on Linux.

### The stack frame this builds (32-bit)

- Suppose ESP is `E` on entry to `main`, which holds the return address.

    ```text
    higher addresses
    +-----------------------+
    |   return address      |   at E          (pushed by CALL)       <- CFA is E + 4
    +-----------------------+
    |   saved EBP           |   at E - 4      <- EBP points here
    +-----------------------+
    |   0 to 12 bytes of    |
    |   padding from andl   |
    +-----------------------+
    |   12 unused bytes     |   12 bytes of the block
    +-----------------------+
    |   age = 23            |   at 12(%esp)
    +-----------------------+   <- ESP points to the bottom of the 16-byte block
    lower addresses
    ```

    - Notice that the distance between EBP and ESP is no longer fixed, because `andl` removes a variable amount (0 to 12 bytes). That is exactly why the next section makes the debugger track the frame with **EBP** instead of ESP.

### The `.cfi_*` lines (debugger and unwinder information)

- **CFI** stands for Call Frame Information. These directives are not code. They write a table that a debugger or an exception unwinder uses to walk up the call stack, which is why the original said you can ignore them for now. They are still worth recognising, because they are the first lines of noise you will want to filter out when you read compiler output.

    | Directive | Meaning |
    |---|---|
    | `.cfi_startproc` / `.cfi_endproc` | The function's frame information starts / ends here |
    | `.cfi_def_cfa_offset 8` | The **CFA** (Canonical Frame Address: the value of ESP just *before* the `call` pushed the return address) is now ESP + 8. It is 8 because the return address (4 bytes) and the pushed EBP (4 bytes) are both on the stack |
    | `.cfi_offset 5, -8` | Register number 5 (EBP) is saved at CFA - 8 |
    | `.cfi_def_cfa_register 5` | From now on the CFA is computed from register 5 (EBP) rather than ESP |
    | `.cfi_restore 5` | Register 5 (EBP) has been restored to its caller's value (after `leave`) |
    | `.cfi_def_cfa 4, 4` | The CFA is now register 4 (ESP) + 4: only the return address is left on the stack |

    > **Fact-check:** the original said "register 5 is rbp, rsp is 4 and rax is 0". In this **32-bit** listing, those numbers are the 32-bit registers: **EBP = 5, ESP = 4, EAX = 0**. Also, in 64-bit code the DWARF numbering is **different** (it is not the same as the hardware order): to my knowledge rbp is 6 and rsp is 7 there. So these numbers are only valid for this 32-bit listing. The original also left `.cfi_offset 5, -8` and `.cfi_def_cfa 4, 4` unexplained, which the table now covers.

### Other directives in the listing

| Line | Meaning |
|---|---|
| `.file "test.c"` | The source file name |
| `.def ...; .scl 2; .type 32; .endef` | A Windows (COFF) symbol-table entry: storage class 2 is "external" and type 32 is "function" |
| `.text` | Switch to the code section |
| `.globl _main` | Export the symbol `_main` so the linker can see it |
| `LFB10:` / `LFE10:` | Local labels GCC places at the Function Beginning and Function End |
| `.ident "..."` | The compiler's version string |

---

## 5. Intel syntax, 64-bit MinGW

```asm
        .file   "test.c"
        .intel_syntax noprefix
        .text
        .globl  "main"
        .def    "main"; .scl    2;      .type   32;     .endef
        .seh_proc       "main"
"main":
        push    rbp
        .seh_pushreg    rbp
        mov     rbp, rsp
        .seh_setframe   rbp, 0
        sub     rsp, 48
        .seh_stackalloc 48
        .seh_endprologue
        call    "__main"
        mov     DWORD PTR -4[rbp], 23
        mov     eax, 0
        add     rsp, 48
        pop     rbp
        ret
        .seh_endproc
        .def    "__main";       .scl    2;      .type   32;     .endef
        .ident  "GCC: (x86_64-win32-seh-rev1, Built by MinGW-Builds project) 16.1.0"
```

### What each instruction does

| Line | Meaning |
|---|---|
| `.intel_syntax noprefix` | Tell the GNU assembler to read Intel syntax, with registers written **without** the `%` prefix |
| `push rbp` | Save the caller's frame pointer |
| `mov rbp, rsp` | RBP = RSP: the new frame base (Intel order: destination first) |
| `sub rsp, 48` | Reserve 48 bytes: 32 for the shadow space plus 16 for locals |
| `call "__main"` | The same Windows startup call as before |
| `mov DWORD PTR -4[rbp], 23` | `age = 23`, stored at the address RBP - 4 |
| `mov eax, 0` | The return value of `main` |
| `add rsp, 48` | Give the 48 bytes back |
| `pop rbp` | Restore the caller's RBP |
| `ret` | Return |

`add rsp, 48` followed by `pop rbp` does the same job as the single `leave` instruction used in the 32-bit listing: it puts RSP back where the saved RBP sits.

### The `.seh_*` lines

- These are the Windows x64 equivalent of the `.cfi_*` lines: they describe the prologue so Windows can unwind the stack when an exception happens. (SEH = Structured Exception Handling.) They emit data, not code.

    | Directive | Meaning |
    |---|---|
    | `.seh_proc` / `.seh_endproc` | The function's unwind information starts / ends |
    | `.seh_pushreg rbp` | The prologue pushed RBP |
    | `.seh_setframe rbp, 0` | RBP is the frame pointer, set at offset 0 from the current RSP |
    | `.seh_stackalloc 48` | The prologue allocated 48 bytes |
    | `.seh_endprologue` | The prologue is complete |

### The 48 bytes: shadow space plus locals

```text
   higher addresses
   +-----------------------+
   |   return address      |   at E
   +-----------------------+
   |   saved RBP           |   at E - 8      <- RBP points here
   +-----------------------+
   |   age (4 bytes)       |   at RBP - 4    --+
   |   12 bytes of padding |                   |  16 bytes of locals
   +-----------------------+                 --+
   |   shadow space        |                     32 bytes, for the callee
   |   (32 bytes)          |
   +-----------------------+   <- RSP points here (E - 56)
   lower addresses
```

- **32 bytes** are the Windows x64 **shadow space** (also called home space).
- **16 bytes** hold the local variables: `age` is 4 bytes, so there are 12 bytes of padding.

> **Fact-check (shadow space description):** the original said the shadow space "is used to store the return address and the first four arguments of the called function". That is not right. The **return address is not in the shadow space**: `call` pushes it separately, just below it. The shadow space is 32 bytes that the **caller** must always reserve, directly above the return address, so the **callee** has a place to spill the four register arguments (RCX, RDX, R8 and R9) if it wants to. The caller must reserve it for **every** call, even to a function with fewer than four arguments. Linux (System V) has no shadow space.

### Why 48 (64-bit) and why 16 (32-bit)?

- The original asked "why are we subtracting 16 instead of any other number?" and placed it under the 64-bit listing, which actually subtracts **48**. The 16 belongs to the 32-bit listing. Both come from the same rule: the stack pointer must be a multiple of 16 **at the moment of a `call`**.

    1. **64-bit listing.** On entry to `main`, RSP is 8 bytes off a multiple of 16 (the `call` that got us here pushed an 8-byte return address). `push rbp` pushes 8 more bytes, so RSP is aligned again. The `sub` must therefore be a **multiple of 16**, or the `call __main` would happen on a misaligned stack. 48 = 32 shadow + 16 locals and padding.
    2. **32-bit listing.** Here the compiler does not rely on the entry alignment. It forces alignment with `andl $-16, %esp` and then subtracts a multiple of 16 (`16`) to keep it aligned. `age` takes 4 of those 16 bytes, so 12 bytes are padding.

> **Fact-check:** the original said "as long as the value is a multiple of 16, it will work". That is true for the alignment, but the value must also be **large enough** to hold everything the function needs (locals, plus 32 bytes of shadow space in 64-bit Windows). A multiple of 16 that is too small corrupts the stack.

---

## 6. Producing these listings yourself

- On Linux with GCC:

    ```bash
    gcc -S -O0 -masm=att   test.c -o test_att.s      # AT&T syntax (the default)
    gcc -S -O0 -masm=intel test.c -o test_intel.s    # Intel syntax
    objdump -d -M intel ./a.out                      # disassemble a finished binary in Intel syntax
    ```

    1. `-S` stops after producing assembly. `-O0` turns optimisation off so the output is easy to follow.
    2. On Linux, adding `-fno-asynchronous-unwind-tables` should remove most of the `.cfi_*` noise.
    3. In gdb, `set disassembly-flavor intel` switches to Intel syntax.
    4. Expect Linux output to differ from the listings above. There is no `___main` call, no extra leading underscores, no `.def`/`.seh_*` lines, and (for 64-bit) arguments go in RDI, RSI, RDX, RCX rather than RCX, RDX, R8, R9. Linux also has no shadow space, but it does allow a 128-byte "red zone" below RSP.

---

## Quick rules

1. AT&T: `%reg`, `$constant`, `disp(base,index,scale)`, **source first**, size in the mnemonic (`movl`).
2. Intel: `reg`, `constant`, `[base+index*scale+disp]`, **destination first**, size on the memory operand (`DWORD PTR`).
3. Memory in Intel uses **square** brackets. Round brackets mean AT&T.
4. In AT&T, `$label` is the address of a label and a bare `label` is the memory at it.
5. `.cfi_*` (Linux and 32-bit MinGW) and `.seh_*` (64-bit Windows) describe how to unwind the stack. They are data for debuggers, not instructions.
6. The stack pointer must be a multiple of 16 at every `call`. Compilers achieve that with `and`-masking (32-bit listing) or by choosing a multiple of 16 for the `sub` (64-bit listing).
7. On Windows x64, the caller reserves 32 bytes of shadow space above the return address for every call.
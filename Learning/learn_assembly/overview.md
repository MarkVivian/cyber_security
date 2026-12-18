# ASSEMBLY THINGS TO KNOW
---
## table of content
- [ASSEMBLY THINGS TO KNOW](#assembly-things-to-know)
  - [table of content](#table-of-content)
  - [1. Stack alignment (and where `andl $-16, %esp` comes from)](#1-stack-alignment-and-where-andl--16-esp-comes-from)
  - [2. CFI (Call Frame Information) directives](#2-cfi-call-frame-information-directives)
  - [3. The `leave` instruction](#3-the-leave-instruction)
  - [4. Shadow space (the `sub rsp, 48` on Windows x64)](#4-shadow-space-the-sub-rsp-48-on-windows-x64)
  - [5. Fixed-width integer types (`stdint.h`)](#5-fixed-width-integer-types-stdinth)
  - [6. How data is stored on the stack](#6-how-data-is-stored-on-the-stack)
  - [7. How many values fit in a number of bytes](#7-how-many-values-fit-in-a-number-of-bytes)
  - [8. Common `printf` format specifiers](#8-common-printf-format-specifiers)
  - [9. Argument registers: Linux versus Windows x64](#9-argument-registers-linux-versus-windows-x64)
  - [10. Strings in C](#10-strings-in-c)
  - [11. Bytes versus bits, characters versus integers](#11-bytes-versus-bits-characters-versus-integers)
  - [12. Memory sections: `.text`, `.rodata`, `.data`, `.bss`, `.LC0`, heap](#12-memory-sections-text-rodata-data-bss-lc0-heap)
    - [`.LC0`: labels for string literals](#lc0-labels-for-string-literals)
    - [The heap](#the-heap)
  - [13. The float rule (Linux only)](#13-the-float-rule-linux-only)
  - [14. `leave` on Linux and Windows](#14-leave-on-linux-and-windows)
  - [15. C runtime initialisation](#15-c-runtime-initialisation)
  - [16. `stdin`, `stdout`, `stderr`, and `write()`](#16-stdin-stdout-stderr-and-write)
    - [The null terminator and `write()`](#the-null-terminator-and-write)
  - [17. Recursion and stack overflow](#17-recursion-and-stack-overflow)
  - [18. Return values](#18-return-values)
  - [19. AT\&T parentheses versus Intel brackets](#19-att-parentheses-versus-intel-brackets)
  - [Quick rules](#quick-rules)
---

## 1. Stack alignment (and where `andl $-16, %esp` comes from)

1. When a function is **called**, the stack pointer (RSP/ESP) must be a multiple of 16 at the moment of the `call` instruction.
2. In the 32-bit AT&T listing, `andl $-16, %esp` is the instruction that enforces this. `-16` is `0xFFFFFFF0`, so the AND clears the low 4 bits of ESP and rounds it **down** to a multiple of 16.
3. "Aligned" means the address is a multiple of 16.

> **Fact-check (four corrections):**
> 1. The original called this "a requirement of the x86-64 architecture". It is a requirement of the **calling convention** (the System V ABI on Linux, the Windows x64 ABI), not of the CPU. The CPU does not stop you from calling with a misaligned stack.
> 2. The original said it is needed so the function "can access its arguments and local variables correctly". That is not the reason. Locals are reached through RBP or RSP regardless. The real reasons are that SSE/AVX instructions such as `movaps` **fault on a misaligned address**, and that aligned accesses are faster. A misaligned stack crashing inside `printf` is a famous symptom.
> 3. The original said the alignment code "is not visible in Intel syntax because the compiler handles it". **Syntax has nothing to do with it.** Intel and AT&T are two notations for the same instructions, so you would see `and esp, -16` in Intel syntax. The 64-bit Intel listing in your notes simply was 64-bit code, where the compiler achieves alignment with the size of the `sub`.
> 4. The original said `andl` "is not found in 64-bit systems since it's already aligned during a function call". More precisely: in 64-bit code the ABI **guarantees** RSP is aligned at each `call`. So after `push rbp`, a `sub` by a multiple of 16 keeps it aligned, and no `and` is needed. You **can** still see `and rsp, -16` in 64-bit code, for example in functions with over-aligned locals (`alignas(32)`, AVX), in startup code, or with `-mstackrealign`.

**Entry alignment, recap:** at the first instruction of a function, RSP is `16n + 8` (the return address has just been pushed). `push rbp` brings it back to a multiple of 16.

---

## 2. CFI (Call Frame Information) directives

1. `.cfi_*` directives provide information about the call stack and how to **unwind** it during exceptions or debugging. They help the debugger restore the previous state of the program.
2. They emit data, not code. You can ignore them while learning.

(The full table of each directive is in the Intel vs AT&T notes.)

---

## 3. The `leave` instruction

If you see `leave` at the end of a function, it is shorthand for these two instructions.

```asm
; AT&T, 32-bit
movl %ebp, %esp         ; restore the stack pointer to the value of the base pointer
popl %ebp               ; restore the old base pointer from the stack

; Intel, 64-bit
mov rsp, rbp
pop rbp
```

> **Fact-check:** the original wrote `move %ebp, %esp` and `pop %ebp`. `move` is not an instruction (it is `mov`, or `movl` in AT&T), and AT&T `pop` normally carries the size suffix (`popl`, `popq`).

---

## 4. Shadow space (the `sub rsp, 48` on Windows x64)

1. On Windows x64 there is a **shadow space** rule (Linux has none). The caller must reserve **32 bytes** on the stack before it calls any function.
2. For the example with `int age`, the 48 bytes are:
    - **32 bytes**: Windows' shadow space.
    - **16 bytes**: local variables (`age` is 4 bytes, plus padding to keep the total a multiple of 16).

> **Fact-check:** the original said the shadow space "is used to store the return address and the first four arguments". The **return address is not in it**: `call` pushes that separately. The 32 bytes sit directly **above the return address** and exist so the **callee** has somewhere to spill the four register arguments (RCX, RDX, R8, R9) if it wants to. It must be reserved for every call, even to a function with fewer than four arguments, and only functions that **make calls** need to reserve it.

**How the compiler sizes the frame:** the local variables are rounded **up** to a multiple of 16. Then, on Windows x64, 32 bytes of shadow space are added.

> **Fact-check:** the original said the compiler pads to "the closest multiple of 16". It rounds **up**, never down. The original's own example shows it: 17 bytes pads to 32, but the *closest* multiple of 16 to 17 is 16.

**Example**

```c
#include <stdint.h>             /* needed for uint64_t, uint32_t, int8_t */

int main() {
    int age = 23;                       // 4 bytes
    uint64_t big_number = 9000000000000000000;  // 8 bytes
    uint32_t medium_number = 2000000000;        // 4 bytes
    int8_t small_number = 120;          // 1 byte
    return 0;
}
// total size of variables: 4 + 8 + 4 + 1 = 17 bytes -> rounded up to 32
```

```asm
; Windows x64 frame
sub rsp, 64             ; 32 bytes of locals + 32 bytes of shadow space
```

One possible layout inside that frame (the compiler chooses the order). Offsets are from RBP, after `push rbp` and `mov rbp, rsp`:

```text
[rbp - 8]    big_number      8 bytes   occupies rbp-8  .. rbp-1
[rbp - 12]   age             4 bytes   occupies rbp-12 .. rbp-9
[rbp - 16]   medium_number   4 bytes   occupies rbp-16 .. rbp-13
[rbp - 17]   small_number    1 byte    occupies rbp-17
[rbp - 32 .. rbp - 18]       15 bytes of padding
[rbp - 64 .. rbp - 33]       32 bytes of shadow space      <- RSP points at rbp - 64
```

> **Fact-check (small):** the original program used `uint64_t` and friends without `#include <stdint.h>`, so it would not compile. I added the include. Also, without optimisation the compiler keeps these variables, but with `-O2` it would remove the unused ones entirely.

---

## 5. Fixed-width integer types (`stdint.h`)

The original advised using `stdint.h` types instead of the standard ones.

```c
#include <stdint.h>

int8_t  char_similar  = 120;                    // 1 byte
int16_t short_similar = 30000;                  // 2 bytes
int32_t int_similar   = 2000000000;             // 4 bytes
int64_t long_similar  = 9000000000000000000;    // 8 bytes
```

**Why it is worth it (added):** the size of the standard types varies by platform, and `stdint.h` types do not.

| Type | 64-bit Linux | 64-bit Windows |
|---|---|---|
| `char` | 1 byte | 1 byte |
| `short` | 2 bytes | 2 bytes |
| `int` | 4 bytes | 4 bytes |
| **`long`** | **8 bytes** | **4 bytes** |
| `long long` | 8 bytes | 8 bytes |
| pointer | 8 bytes | 8 bytes |

> **Fact-check:** "better practice" is true when you need a **specific size** (file formats, protocols, reverse engineering). It is a judgement call otherwise. Also note that `int8_t` is `signed char`, not plain `char`: whether plain `char` is signed depends on the platform (signed on x86, unsigned on many ARM systems). And `int64_t` is `long` on Linux but `long long` on Windows, which matters for printf in section 8.

---

## 6. How data is stored on the stack

**Memory is addressed byte by byte.** A variable of size N at `[rbp - k]` occupies the N consecutive bytes from `rbp - k` up to `rbp - k + N - 1`. It is **one** variable, named by its **lowest** address.

> **Fact-check (the original's diagram was wrong):** it listed `long_similar` (8 bytes) as seven separate entries at `[rbp - 2]` to `[rbp - 8]`, with `char_similar` at `[rbp - 1]`. That describes one 8-byte variable as many variables and puts them on top of the 1-byte one. Each `[rbp - k]` is a single byte address. An 8-byte value lives at one address and **covers** eight bytes.

A correct example for `char_similar` (1 byte) and `long_similar` (8 bytes):

```text
[rbp - 1]            char_similar   1 byte     occupies rbp-1
[rbp - 8 .. rbp - 2]   padding      7 bytes
[rbp - 16]           long_similar   8 bytes    occupies rbp-16 .. rbp-9
```

1. An 8-byte variable is placed at an address that is a **multiple of 8** (its "natural alignment"). That is why there are padding bytes between the two variables.
2. Several 8-byte variables sit in consecutive 8-byte blocks: `[rbp - 8]`, `[rbp - 16]`, `[rbp - 24]`...
3. Inside the 8 bytes, x86 is little-endian: the lowest byte of the value sits at the lowest address.
4. The compiler decides the order and the padding.

---

## 7. How many values fit in a number of bytes

The count is **2 raised to the number of bits**, and bits = bytes x 8.

```text
values = 2^(bits) = 2^(8 x bytes) = 256^(bytes)
unsigned range:  0  to  2^bits - 1
signed range:   -2^(bits-1)  to  2^(bits-1) - 1
```

> **Fact-check (the original's equation and several numbers were wrong):**
> 1. The original wrote `2^(byte count)`, but its examples used `2^8` for **1** byte, which is the *bit* count. The formula as written would give `2^1 = 2` for one byte.
> 2. `2^16` is **65,536** values, not 65,535. The number 65,535 is the **largest** unsigned value.
> 3. `2^32` is about **4.3 billion**, not million. The signed range is about **±2.1 billion**.
> 4. `2^64` is about **18.4 quintillion** (1.8 x 10^19), not "18 billion". The signed range is about **±9.2 quintillion**. (The original's own `9000000000000000000` literal in section 5 is 9 quintillion.)

| Size | Bits | Total values | Unsigned | Signed |
|---|---|---|---|---|
| 1 byte | 8 | 256 | 0 to 255 | -128 to 127 |
| 2 bytes | 16 | 65,536 | 0 to 65,535 | -32,768 to 32,767 |
| 4 bytes | 32 | 4,294,967,296 (4.3 billion) | 0 to 4,294,967,295 | -2,147,483,648 to 2,147,483,647 |
| 8 bytes | 64 | 18,446,744,073,709,551,616 (18.4 quintillion) | 0 to 18,446,744,073,709,551,615 | -9,223,372,036,854,775,808 to 9,223,372,036,854,775,807 |

The signed range is half of the total, shifted so that it starts at a negative number.

> **Fact-check:** the original example `uint16_t int_similar = 6300000;` **does not fit** in 16 bits (the maximum is 65,535). The value would wrap to `6300000 mod 65536 = 8544` (the compiler normally warns). The other examples (`43`, `1234`, `123435453534534`) fit in their types.

---

## 8. Common `printf` format specifiers

| Specifier | Argument type | Notes |
|---|---|---|
| `%d` / `%i` | `int` (32-bit signed) | |
| `%u` | `unsigned int` (32-bit) | |
| `%x` | `unsigned int` | hex, lowercase |
| `%X` | `unsigned int` | hex, uppercase |
| `%c` | `char` (passed as an `int`) | one byte; printed as a character |
| `%s` | `char *` | address of a string; reads bytes until the null terminator |
| `%p` | `void *` | pointer, printed as a hex address. The argument must be a `void *` (the generic object pointer type), so cast other pointers |
| `%f` | `double` | a `float` is promoted to `double` when passed to `printf` |
| `%ld` / `%lu` | `long` / `unsigned long` | 64-bit on Linux, **32-bit on Windows** |
| `%lld` / `%llu` | `long long` / `unsigned long long` | 64-bit on both Linux and Windows |
| `%hd` / `%hu` | `short` / `unsigned short` | 16-bit |
| `%hhd` / `%hhu` | `signed char` / `unsigned char` | 8-bit |
| `%td` | `ptrdiff_t` | the result of subtracting two pointers |
| `%zu` | `size_t` | the result of `sizeof` |

> **Fact-check (four corrections):**
> 1. The original said `%p`, `%s`, `%c`, `%ld`, `%d` come "from RSI" or "from ESI". The register depends on **the argument's position**: RSI is only the *second* argument on Linux. The first is RDI, the third RDX, and so on (section 9).
> 2. `%llu` was listed as `uint16_t`. It is a 64-bit unsigned: `uint64_t` (or `unsigned long long`).
> 3. `%ld` is listed as safe for `int64_t` on Linux, which holds because `int64_t` is `long` there. On Windows `long` is 32 bits, so `%ld` is wrong for 64-bit values. `%lld` has the right size on both, but `int64_t` is not literally `long long` on Linux, so strict code uses the portable macros from `<inttypes.h>`:
>
> ```c
> #include <inttypes.h>
> printf("%" PRId64 "\n", big);     // correct for int64_t on every platform
> printf("%" PRIu64 "\n", ubig);    // uint64_t
> ```
> 4. `%c`, `%hd` and `%hhd` arguments are all **promoted to `int`** before the call, so they travel in a 32-bit register slot even though the value is smaller. `printf` converts it back.

**Also worth knowing (added):** `%o` (octal), `%e`/`%g` (floating-point forms), `%%` (a literal percent sign), `%08x` (width 8, zero padded), `%-5d` (left-aligned) and `%jd` (`intmax_t`).

**Security note (added):** never pass user-controlled text as the *format string* (`printf(user_input)`). An attacker who controls the format can read the stack with `%x` and `%s`, and **write** memory with `%n`. Always write `printf("%s", user_input)`. This is the "format string vulnerability" you will meet in exploit development.

---

## 9. Argument registers: Linux versus Windows x64

| Argument | Linux (System V) | Windows x64 |
|---|---|---|
| 1st | RDI | RCX |
| 2nd | RSI | RDX |
| 3rd | RDX | R8 |
| 4th | RCX | R9 |
| 5th | R8 | stack |
| 6th | R9 | stack |
| 7th and later | stack | stack |
| Floating-point | XMM0 to XMM7 | XMM0 to XMM3 |

The last three rows are **(added)**.

```c
#include <stdio.h>

int main() {
    int x = 23;                 // 32-bit, 4 bytes
    printf("x = %d\n", x);      // two arguments
    return 0;
}
```

On **Linux**:

1. The format string `"x = %d\n"` is a pointer (an address). It goes in **RDI**.
2. The value of `x` is a 32-bit `int`, so it goes in **ESI** (the low 32 bits of RSI). Only 32 bits are needed, and writing ESI also clears the upper half of RSI.

On **Windows** the same call uses **RCX** for the format string and **EDX** for `x`.

> **Fact-check:** the original's example was missing the `#include`, the `return`, and the semicolon after `printf(...)`. It also described the registers for Linux without saying so.

---

## 10. Strings in C

1. A **string literal** (and an array initialised from one) gets a **null terminator** (`\0`, the byte `0x00`) added automatically. So `"HELLO"`, with 5 characters, takes **6 bytes**:

```text
48 45 4C 4C 4F 00
 H  E  L  L  O  NUL
```

2. C does not store the length of a string, so it has no other way to know where it ends.
3. A string is stored as a continuous array of characters, and you receive a **pointer to its first byte** (the `H`).
4. When you pass the pointer to a function like `printf`, that function starts at the address and walks forward byte by byte until it reads `0x00`.
5. Modern languages (Python, Java, Rust, C++'s `std::string`) wrap strings in a structure that stores the characters **and** an integer length.

> **Fact-check (two corrections):**
> 1. The original said hitting `0x00` "tells the **CPU** to stop reading". The CPU knows nothing about strings. It is the **library code** (a loop in `printf`, `strlen`, `strcpy`) that checks each byte for 0.
> 2. The terminator is added for **string literals** and for `char s[] = "..."`. It is **not** added to arbitrary buffers: `char s[5] = "HELLO"` has no room for it, and functions such as `strncpy` can leave a buffer unterminated. Missing terminators are a real source of over-reads in C.

The original's stub about "null terminator and `write()`" is covered in full in section 16.

---

## 11. Bytes versus bits, characters versus integers

1. A **bit** is one binary digit: 0 or 1. A **byte** is 8 bits.
2. In ASCII (and in C's `char`), 1 character = 1 byte: `A` is 1 byte, `AB` is 2 bytes.
3. For integers, the size depends on the **type** you choose.

```c
int     age = 23;       // 4 bytes / 32 bits.  signed max 2,147,483,647
int8_t  age = 24;       // 1 byte  / 8 bits.   signed max 127
uint8_t age = 24;       // 1 byte  / 8 bits.   unsigned max 255
```

> **Fact-check (two wrong maximums, and one caveat):**
> 1. The original said `int` has a "max of 65535". An `int` is 32 bits on modern systems: the signed maximum is **2,147,483,647** (unsigned: 4,294,967,295). 65,535 is the maximum of a 16-bit *unsigned* value.
> 2. The original said `int8_t` has "a max of 255". `int8_t` is **signed**: its maximum is **127**. The 255 belongs to `uint8_t`.
> 3. "1 byte = 1 character" holds for ASCII only. In **UTF-8** a character can take 1 to 4 bytes (`é` is 2 bytes, most emoji are 4), and in Python or Java a "character" is not a byte at all. C's `char` is always one byte, but one *character* may be several `char`s.

---

## 12. Memory sections: `.text`, `.rodata`, `.data`, `.bss`, `.LC0`, heap

A compiled program (a Windows `.exe` or a Linux ELF file) is divided into **named sections**. When the OS loads it, the sections are grouped and mapped into RAM with different permissions (set per memory page).

| Section | Holds | Permissions | In the file? |
|---|---|---|---|
| `.text` | machine code (every `push rbp`, every `call printf`) | read + execute | yes |
| `.rodata` | read-only constants: string literals, `switch` jump tables, floating-point constants | read only | yes |
| `.data` | **initialised** globals and statics, for example `int global_score = 100;` | read + write | yes |
| `.bss` | **uninitialised** (and zero-initialised) globals and statics, for example `int counter;` | read + write | **no** (only its size is recorded) |

1. **`.text`**: the OS maps it as read-only and executable. Writes are not allowed at runtime, which blocks accidental self-modifying code.
2. **`.rodata`**: any write to it triggers an immediate segmentation fault. That is why modifying a string literal crashes your program:

```c
char *p = "hello";      // p points into .rodata
p[0] = 'H';             // CRASH: writing to read-only memory

char s[] = "hello";     // a writable COPY is created on the stack
s[0] = 'H';             // fine
```

3. **`.data`**: global and static variables that exist for the whole program lifetime and have an initial value.
4. **`.bss`**: takes **no space in the file**. The OS allocates a region of RAM, filled with zeros, at load time.

> **Fact-check (important):** the original described `.data` as holding "**uninitialised** global and static variables". That is wrong, and its own example (`int global_score = 100;`) is initialised. `.data` is **initialised** data. `.bss` is the uninitialised one, which is what the original said correctly a few lines later.
> **Also:** on Windows (PE format) the read-only data section is called **`.rdata`**, not `.rodata`. Local (non-static) variables are on the stack, not in these sections. A `static` variable *inside* a function lives in `.data` or `.bss`.

### `.LC0`: labels for string literals

1. When the compiler sees a string literal, it stores the bytes in `.rodata` and puts a **label** on the first byte.
2. The `.L` prefix marks an assembler-local label (not in the symbol table). `LC` is usually read as "Local Constant".
3. The number is a **counter**: the next string literal in the file gets `.LC1`, the next `.LC2`, and so on.
4. The label lets the compiler refer back to the literal by name.

```asm
# 64-bit:
lea rdi, .LC0[rip]          ; RIP (which points at the next instruction) + offset = the address of .LC0

# 32-bit (i386):
mov edi, OFFSET FLAT:.LC0   ; the 32-bit address is baked into the instruction
```

> **Fact-check (the last bullet of the original was wrong):** it said "the CPU will send back the address of the first letter (.LC0) and we can move along (`.LC1`...) to get the entire string". Two errors:
> 1. `lea` does not "send back" anything. It **computes** the address and puts it in a register.
> 2. `.LC1` is the **next string literal**, not the next character of the same string. Within one string you move forward by byte offsets (`.LC0 + 1`), or the function you called walks forward itself until it reaches the `0x00`.
> The original contradicted itself here, since step 3 above says the number is a counter of literals.
> Also, the original wrote `.LCO` (a letter O) in the code. The label is `.LC0` (a zero). And "x32 systems" should read "32-bit (i386) systems", because **x32** is the name of a different ABI (64-bit mode with 32-bit pointers).

### The heap

The **heap** is memory you request at runtime:

```c
int *p = malloc(sizeof(int));   // request
free(p);                        // release
```

The related functions are `malloc`, `calloc`, `realloc` and `free`.

> **Fact-check (added):** the heap (and the stack) are not sections of the file. They are regions created at **runtime** (the allocator obtains memory from the OS with `brk` or `mmap`). Also, `free` gives memory back, it does not request it.

---

## 13. The float rule (Linux only)

1. **The float rule does not exist on Windows.**
2. Before any **variadic** function call (`printf`, `scanf`: functions that take a variable number of arguments), the Linux ABI requires you to set **AL** (the low byte of RAX) to the number of vector registers (XMM) used for floating-point arguments.
3. That is the `mov eax, 0` you see before `printf` on Godbolt.

```asm
; Linux - before printf("x = %d\n", x);
lea rdi, .LC0[rip]              ; arg 1: format string
mov esi, DWORD PTR [rbp-4]      ; arg 2: x
mov eax, 0                      ; Linux only: 0 floating-point arguments in XMM
call printf

; Windows - the same call
lea rax, .LC0[rip]
mov rcx, rax                    ; arg 1 goes to RCX
mov edx, DWORD PTR [rbp-4]      ; arg 2 goes to EDX
call printf                     ; no AL setup
```

With one double argument, you would see:

```asm
movsd xmm0, QWORD PTR [rbp-8]   ; the double goes in XMM0
lea   rdi, .LC0[rip]
mov   eax, 1                    ; one vector register is used
call  printf
```

> **Fact-check (precision):** AL is an **upper bound** on the number of vector registers used, not necessarily an exact count. `printf` itself uses it to decide whether it must save the XMM registers (you will often see `test al, al` at the top of variadic functions). On Windows x64, floating-point arguments to variadic functions are instead **duplicated in the integer registers**.

---

## 14. `leave` on Linux and Windows

1. Linux GCC often ends a function with `leave` (in place of `mov rsp, rbp` and `pop rbp`).
2. Windows GCC uses the explicit form, for example `add rsp, N` then `pop rbp`.

> **Fact-check:** this is a tendency, not an OS rule. GCC picks `leave` or the explicit form depending on the function (for example, a function with no stack allocation needs only `pop rbp`). On Windows x64 there is a real reason to avoid `leave`: the OS unwinder recognises epilogues only in a restricted form (`add rsp, N`, then pops, then `ret`). To my knowledge, that is why Windows output looks different. Treat "`leave` implies Linux" as a hint, not proof.

---

## 15. C runtime initialisation

1. MinGW (GCC on Windows) emits `call __main` near the start of `main()`. It runs the setup GCC needs, such as global constructors.
2. On Linux there is no `__main`.
3. If you see `call __main`, you are looking at a **MinGW or Cygwin-built Windows binary**.

> **Fact-check (two corrections):**
> 1. The original said Linux does this "transparently through the dynamic linker before `main()` runs". The **dynamic linker** (`ld.so`) loads shared libraries and applies relocations. Execution then begins at `_start` (from the C runtime), which calls `__libc_start_main`. That function initialises libc, runs constructors (the `.init_array` section), and then calls `main`.
> 2. On Windows, most C-runtime initialisation also happens **before** `main`, in the CRT startup code. MinGW's `__main` is the extra piece for GCC's static constructors. MSVC-built programs do not call `__main`, so "call `__main` means Windows" is true only for MinGW and Cygwin.

---

## 16. `stdin`, `stdout`, `stderr`, and `write()`

Every process starts with 3 pre-opened **file descriptors** (small integers the OS uses to identify open I/O channels). A process inherits them from its parent (for example the shell).

| Number | Name | Default |
|---|---|---|
| 0 | `stdin` (standard input) | keyboard / terminal |
| 1 | `stdout` (standard output) | terminal |
| 2 | `stderr` (standard error) | terminal, but a **separate** stream |

1. `scanf()` ends up calling `read(0, buffer, n)`. It blocks, waiting for input on fd 0.
2. `printf()` ends up calling `write(1, buffer, n)`.
3. `fprintf(stderr, ...)` ends up calling `write(2, ...)`.

> **Fact-check (added detail):** stdio **buffers**. `stdout` is line-buffered when connected to a terminal and **fully buffered** when redirected to a file, so output may not appear until a newline, a flush, or program exit. `stderr` is unbuffered. And in `read(0, buffer, n)` the `n` is the size of stdio's internal buffer, not the amount you asked `scanf` for.

**The two output streams matter when you redirect:**

```bash
./prog > out.txt            # stdout to a file, stderr still on the terminal
./prog 2> err.txt           # stderr to a file, stdout on the terminal
./prog > out.txt 2>&1       # both streams to the same file
```

The order matters: `./prog 2>&1 > out.txt` does something different (stderr goes to the terminal, because `2>&1` was evaluated before stdout was redirected).

### The null terminator and `write()`

1. `write()` has **no concept of C strings**.
2. It writes **exactly** the byte count you give it, and stops. It does no null-terminator processing.
3. The null byte exists at the end of every string literal in `.rodata`, but you should not count it unless you specifically want to send a null byte to the terminal.
4. `printf()` is different: it walks its **format string** until it reaches `0x00`.

```c
write(1, "hello\n", 6);     // sends exactly 6 bytes: h e l l o \n
write(1, "hello\n", 7);     // sends 7 bytes, including the \0
```

> **Fact-check:** the original wrote the first line's bytes as "h e l l **0** \n" (a zero). It is the letter **o**: `h e l l o \n`.

---

## 17. Recursion and stack overflow

1. The stack is a region of memory the OS sets up at process start, with a **size limit**:
    - Linux default: **8 MB** (`ulimit -s` shows it in KB).
    - Windows default: **1 MB**.
2. Every function call adds a **frame**: the return address (8 bytes), the saved RBP (8 bytes), and the locals (plus any padding and saved registers).
3. A recursive function with one `int` local uses roughly **32 to 48 bytes per call** on 64-bit Linux (without optimisation).
4. At 8 MB and 48 bytes per frame, the stack runs out after about **175,000** recursive calls (8,388,608 / 48 = 174,762). At 32 bytes per frame it is about 262,000.
5. When the stack grows past its limit into unmapped memory, the OS stops the program: it sends **SIGSEGV** on Linux and raises a **structured exception** on Windows. This is the hardware memory protection (the MMU) at work.

> **Fact-check (three clarifications):**
> 1. On Linux, the main thread's stack **grows on demand** up to the limit, so "fixed-size region" really means "fixed *maximum*".
> 2. On Linux you normally just see `Segmentation fault (core dumped)`, not a message saying "stack overflow". Windows reports it explicitly (exception code `0xC00000FD`, "stack overflow").
> 3. Optimisation can change everything: with `-O2` the compiler may turn a tail-recursive function into a **loop**, and the stack never grows.

---

## 18. Return values

1. On both systems, **integer and pointer** return values go in **RAX** before the function returns:

```asm
; return 0;
mov eax, 0

; return x;
mov eax, DWORD PTR [rbp-4]

; return &x;
lea rax, [rbp-4]
```

2. The compiler uses the narrowest register that fits the return type:

| Return type | Register |
|---|---|
| `int` | EAX (32-bit). In practice, writing EAX zero-extends into RAX |
| `char` | AL (8-bit) |
| pointer, `int64_t` | the full 64-bit RAX |
| `float`, `double` | XMM0, on both platforms |

3. **This is why, in 64-bit code, you often see a 32-bit register used instead of its 64-bit counterpart:** the type is a 32-bit `int`. (The 32-bit instruction is also shorter, because it needs no REX.W prefix.)
4. The calling function reads RAX immediately after the `call` returns.
5. `return 0` signals success. Any non-zero value is an error code, readable with `echo $?` on Linux or `echo %ERRORLEVEL%` on Windows (cmd.exe; in PowerShell it is `$LASTEXITCODE`). On Linux the exit status is only the low 8 bits (0 to 255).

> **Fact-check (three fixes):**
> 1. The original said "the OS reads RAX from `main()` as the process exit code". The OS does not read RAX from `main`. The C runtime that called `main` takes the return value and passes it to `exit()`, and **that** gives the status to the OS.
> 2. The original's capitalised note said a 32-bit register is used "instead of its **32-bit** variant". It should say "instead of its **64-bit** variant".
> 3. `return x -> mov, eax, [rbp - 4]` had a stray comma. Also, `return &x;` for a **local** `x` is a bug in real code: the pointer refers to a stack slot that no longer exists after the function returns. It is fine only as an illustration of `lea`.
>
> For types smaller than 32 bits (`char`, `short`), the ABI does **not** guarantee what is in the upper bits of EAX, so the caller should read only AL or AX.

---

## 19. AT&T parentheses versus Intel brackets

1. The `()` in AT&T is exactly equivalent to the `[]` in Intel.
2. Both mean "go to the address in memory".
3. AT&T format: `offset(register)`. (The full form is `offset(base, index, scale)`.)

| Intel | AT&T | Meaning |
|---|---|---|
| `mov eax, [rbp - 4]` | `movl -4(%rbp), %eax` | read 4 bytes from the address `rbp - 4` |
| `mov eax, [rsp + 12]` | `movl 12(%rsp), %eax` | read 4 bytes from the address `rsp + 12` |
| `mov eax, [rbx + rcx*4 + 8]` | `movl 8(%rbx,%rcx,4), %eax` | base + index x scale + displacement |

> **Fact-check:** the original wrote the second Intel example as `move eax, [rsp + 12]` (`move` is not an instruction) and the AT&T version as `movl 12(%rsp), eax` (missing the `%` before `eax`). Both are fixed above. Remember that the **operand order is reversed**: AT&T is source first, Intel is destination first.

---

## Quick rules

1. Alignment is an **ABI** rule: RSP must be a multiple of 16 at every `call`. It matters because of SSE (`movaps`) faults. Syntax does not change it.
2. Windows x64: the caller reserves 32 bytes of shadow space, above the return address, for every call. Locals are rounded **up** to a multiple of 16.
3. A variable is named by its **lowest** address and covers its whole size. Alignment padding appears between variables.
4. Number of values = `2^(bits)`, and bits = bytes x 8. `2^32` is 4.3 **billion**, `2^64` is 18.4 **quintillion**.
5. `.data` = initialised, `.bss` = uninitialised (not stored in the file), `.rodata` = read-only constants (`.rdata` on Windows).
6. `.LC1` is the next **string literal**, not the next character.
7. Argument registers: Linux RDI, RSI, RDX, RCX, R8, R9. Windows RCX, RDX, R8, R9.
8. Linux variadic calls set AL to the number of XMM arguments. Windows does not.
9. `main`'s return value goes to the C runtime, which calls `exit()`. The OS never reads RAX itself.
10. `write()` sends exactly the byte count you give it. `printf()` stops at the first `0x00`.
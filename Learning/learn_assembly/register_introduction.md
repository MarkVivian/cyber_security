# x86 / x86-64 REGISTERS: INTRODUCTION
---
## Table of content
- [x86 / x86-64 REGISTERS: INTRODUCTION](#x86--x86-64-registers-introduction)
  - [Table of content](#table-of-content)
  - [Terminology](#terminology)
  - [Registers](#registers)
    - [The classic 32-bit registers](#the-classic-32-bit-registers)
    - [Sub-registers](#sub-registers)
    - [The 64-bit register table](#the-64-bit-register-table)
    - [Size terms and data directives](#size-terms-and-data-directives)
    - [Classic registers (RAX, RBX, RCX, RDX)](#classic-registers-rax-rbx-rcx-rdx)
    - [Index and pointer registers (RSI, RDI, RBP, RSP)](#index-and-pointer-registers-rsi-rdi-rbp-rsp)
    - [The new registers (R8 to R15)](#the-new-registers-r8-to-r15)
    - [All sub-registers share the same physical bits](#all-sub-registers-share-the-same-physical-bits)
    - [The 32-bit zero-extension trap](#the-32-bit-zero-extension-trap)
  - [General-purpose registers](#general-purpose-registers)
    - [RAX / EAX / AX / AH / AL (the accumulator)](#rax--eax--ax--ah--al-the-accumulator)
    - [RBX / EBX / BX / BH / BL (the base register)](#rbx--ebx--bx--bh--bl-the-base-register)
    - [RCX / ECX / CX / CH / CL (the counter)](#rcx--ecx--cx--ch--cl-the-counter)
    - [RDX / EDX / DX / DH / DL (the data register)](#rdx--edx--dx--dh--dl-the-data-register)
    - [RSI / ESI / SI / SIL (source index)](#rsi--esi--si--sil-source-index)
    - [RDI / EDI / DI / DIL (destination index)](#rdi--edi--di--dil-destination-index)
    - [RSP / ESP / SP / SPL (stack pointer)](#rsp--esp--sp--spl-stack-pointer)
    - [RBP / EBP / BP / BPL (base pointer)](#rbp--ebp--bp--bpl-base-pointer)
    - [R8 through R15 (the extended registers)](#r8-through-r15-the-extended-registers)
  - [RIP (the instruction pointer)](#rip-the-instruction-pointer)
    - [RIP-relative addressing](#rip-relative-addressing)
    - [RIP for security research](#rip-for-security-research)
  - [RFLAGS (the flags register)](#rflags-the-flags-register)

---

## Terminology

1. **"In memory"**

    - "In memory" or "stored in memory" always means stored in RAM.
        ```asm
        mov rax, [0x1000]   ; reads the value from RAM address 0x1000
        ```
    - Variables are stored in memory: they live in RAM, not on disk.
    - Loading from memory is slow: slow relative to registers, still fast relative to disk.

2. **Registers are NOT in RAM**
    Registers sit inside the CPU core itself. When the CPU needs to read or write RAM, it must: 
    - Send a request out of the core, through the cache levels, to the memory controller and the RAM chips (physical electrical connections called the memory bus).
    - Wait for the RAM to respond (RAM has its own internal timing requirements).
    - Receive the data back across the bus.

        | Where the data is | Approximate cost (CPU clock cycles) |
        |-------------------|-------------------------------------|
        | Register          | about 1 or less |
        | L1 cache          | about 4-5 |
        | L2 cache          | about 12-15 |
        | L3 cache          | about 30-50 |
        | RAM (missed every cache) | about 100-300+ (roughly 50-100 ns) |

    > **Fact-check:** the original said "60-200+ cycles depending on whether the data is in cache". That figure only applies when the data is **not** in cache. A cache hit is far cheaper. Exact numbers differ per CPU, so treat the table as orders of magnitude, not exact values.

3. **Why the stack (which is in RAM) can feel faster than general RAM use**

    1. **CPU cache**
        - Modern CPUs have small, extremely fast memory banks called cache (L1, L2, L3) sitting between the CPU and RAM.
        - The CPU automatically copies recently used RAM locations into cache.
        - The stack is used constantly (every function call, every local variable, every saved register), so the top of it almost always sits in L1 or L2 cache.
        - Cache access costs a handful to a few dozen cycles (table above), against 100+ for a trip to RAM.

    2. **Allocation is almost free**
        - Using the stack just means subtracting a number from one register (RSP). That is one instruction.
        - Allocating on the heap (the general-purpose pool used by `malloc` / `new`) means the allocator must find a free block and track it before handing it back. That typically costs tens to hundreds of instructions.
        - The stack's win is not just speed, it is simplicity.

    > **Fact-check:** the original heading said "zero overhead" (it is one instruction, so "almost free"). It also said the *operating system* finds the free block. In reality `malloc` is run by a library allocator in your own process (glibc, for example). It only asks the OS (via `brk` or `mmap`) when it runs out of memory to hand out.

4. **Stack direction: "growing down" and what RSP decreasing means**
    - The stack grows toward **lower** memory addresses.
    - Pushing data makes RSP smaller (it moves toward address 0).
    - Popping data makes RSP larger (it moves back toward higher addresses).
    - The top of the stack is the **lowest address currently in use**, which is where RSP points. In diagrams with high addresses at the top of the page, the top of the stack therefore appears at the *bottom* of the stack region, which is confusing.

        ```asm
        ; PUSH = RSP decreases, then the data is written there
        ; POP  = the data is read from RSP, then RSP increases
        ```

5. **Memory offsets: sequential vs overlapping**
    - Writing two 8-byte values back to back means the second one goes at `+8`, not less.

        ```asm
        mov rbx, 0x1000                       ; RBX holds the address 0x1000
        mov rax, 0xAABBCCDDEEFF0011           ; a 64-bit constant must go through a register
        mov qword [rbx], rax                  ; write 8 bytes at 0x1000..0x1007
        mov rax, 0x1122334455667788
        mov qword [rbx + 8], rax              ; write 8 bytes at 0x1008..0x100F
        ```

        When a register is in square brackets, the register holds an **address**, and the instruction reads or writes the RAM at that address.

    > **Fact-check (three fixes):**
    > 1. The original wrote `0xAABBCCDDEEFFGGHH`. `G` and `H` are not hex digits. I replaced `GG` and `HH` with `00` and `11` so the example is real.
    > 2. The original wrote `mov qword [rbx], <64-bit constant>` directly. x86-64 cannot do that: a memory store can only take a 32-bit immediate (sign-extended). A full 64-bit constant must first be loaded into a register, as above.
    > 3. The original value `0x112233445667788` has only 15 digits (a `55` is missing). It should be `0x1122334455667788`. The same typo appears again in the sub-register example further down.

6. **What the RAM looks like.** x86 is **little-endian**: the *least* significant byte of a value goes at the *lowest* address. That is why the value's last two digits come first.

    | Address | Byte | Belongs to |
    |---|---|---|
    | 0x1000 | 11 | value A (lowest byte) |
    | 0x1001 | 00 | A |
    | 0x1002 | FF | A |
    | 0x1003 | EE | A |
    | 0x1004 | DD | A |
    | 0x1005 | CC | A |
    | 0x1006 | BB | A |
    | 0x1007 | AA | A (highest byte) |
    | 0x1008 | 88 | value B (lowest byte) |
    | 0x1009 | 77 | B |
    | ... | ... | ... |

    - Imagine RAM is a long row of parking spots.
    - Each spot has an address (0x1000, 0x1001, 0x1002...) and holds exactly one byte (two hex characters).
    - If you used `+2` instead of `+8`, B would overwrite part of A:

        | Address | Byte | Belongs to |
        |---|---|---|
        | 0x1000 | 11 | A (survives) |
        | 0x1001 | 00 | A (survives) |
        | 0x1002 | 88 | B (overwrote FF) |
        | 0x1003 | 77 | B (overwrote EE) |
        | 0x1004 | 66 | B (overwrote DD) |
        | 0x1005 | 55 | B (overwrote CC) |
        | 0x1006 | 44 | B (overwrote BB) |
        | 0x1007 | 33 | B (overwrote AA) |
        | 0x1008 | 22 | B |
        | 0x1009 | 11 | B |

    > **Fact-check:** the original said address 1002 "deletes the AA". The byte at 1002 was `FF`. `AA` lived at 1007 and was overwritten by `33`. In fact the six bytes `FF EE DD CC BB AA` are all destroyed.

    > **Note on address notation:** this section uses hex addresses (0x1000). The stack examples later in this file use decimal (1000, 992, 984) because the subtraction is easier to follow. Do not mix the two: decimal 1000 is 0x3E8, not 0x1000.

---

## Registers

### The classic 32-bit registers

- Modern x86 processors (386 and later, in 32-bit mode) have 8 general-purpose registers, each 32 bits wide.
- They are named EAX, EBX, ECX, EDX, ESI, EDI, EBP and ESP.
- The names are mostly historical:
    - EAX was the **accumulator**, used by many arithmetic operations.
    - ECX was the **counter**, used to hold a loop index.
- Most registers have lost their special purposes in the modern instruction set, but two are reserved by convention:
    - the stack pointer (ESP)
    - the base pointer (EBP)

        ```text
                                                <--------- 16 bits -------->
                                                    8 bits        8 bits
                |-------------------------------|-------------|-------------|   <---|
             EAX|                             AX|      AH     |     AL      |       |
                |-------------------------------|-------------|-------------|       |
             EBX|                             BX|      BH     |     BL      |       |
                |-------------------------------|-------------|-------------|       |
             ECX|                             CX|      CH     |     CL      |       |-- General-purpose
                |-------------------------------|-------------|-------------|       |   registers
             EDX|                             DX|      DH     |     DL      |       |
                |-------------------------------|-------------|-------------|       |
             ESI|                                                           |       |
                |-----------------------------------------------------------|       |
             EDI|                                                           |       |
                |-----------------------------------------------------------|   <---|
             ESP|                                                           |   (Stack Pointer)
                |-----------------------------------------------------------|
             EBP|                                                           |   (Base pointer)
                |-----------------------------------------------------------|
                <----------------------- 32 bits --------------------------->
        ```

        > **Fact-check:** ESI, EDI, ESP and EBP also have 16-bit forms (SI, DI, SP, BP) in 32-bit mode. The diagram only omits them. What they lack is an 8-bit form in 32-bit mode.

### Sub-registers

- For EAX, EBX, ECX and EDX, parts of the register can be used on their own.

    1. The least significant 2 bytes of EAX can be used as a 16-bit register called **AX**.
    2. The least significant byte of AX is the 8-bit register **AL**.
    3. The most significant byte of AX is the 8-bit register **AH**.

- Rules to remember:

    1. These names refer to the **same physical register**.
    2. When a two-byte quantity is placed into DX, the update affects DH, DL and EDX.
    3. The sub-registers are mainly hold-overs from the older 16-bit instruction set.
    4. They are still convenient for data smaller than 32 bits (for example 1-byte ASCII characters).
    5. Register names are not case-sensitive in assembly: `EAX` and `eax` are the same register. (Labels and variable names usually *are* case-sensitive.)
    6. On x86-32 the registers are 32 bits wide. On x86-64 they are 64 bits wide.

### The 64-bit register table
- The table lists RAX, RCX, RDX, RBX, RSP, RBP, RSI, RDI in this order because that is their **hardware encoding order** (0 to 7).

    | 64-bit    | 32-bit        | 16-bit      | 8-bit high | 8-bit low   | Classic role |
    |-----------|---------------|-------------|------------|-------------|-------------------------------------|
    | RAX       | EAX           | AX          | AH         | AL          | Function return values, arithmetic |
    | RCX       | ECX           | CX          | CH         | CL          | Counter for string and loop operations |
    | RDX       | EDX           | DX          | DH         | DL          | Data (I/O port, multiply/divide high half) |
    | RBX       | EBX           | BX          | BH         | BL          | Base register for memory access |
    | RSP       | ESP           | SP          | none       | SPL         | Stack pointer: points to the top of the stack |
    | RBP       | EBP           | BP          | none       | BPL         | Base pointer: base of the current stack frame |
    | RSI       | ESI           | SI          | none       | SIL         | Source index for string operations |
    | RDI       | EDI           | DI          | none       | DIL         | Destination index for string operations |
    | RIP       | EIP           | IP          | none       | none        | Instruction pointer: next instruction to execute |
    | R8 to R15 | R8D to R15D   | R8W to R15W | none       | R8B to R15B | New in x86-64, no special role |

    > **Fact-check:** the original also wrote the first eight as `R0` to `R7` (and `R0D`, `R0W`, `R0B`). Those numbers match the encoding order, but to my knowledge common assemblers (NASM, GAS, MASM) do **not** accept `r0` to `r7` as register names, so do not type them in code. `R8` to `R15` are real names.

    > **Fact-check:** the original explained `RAX` as "Really Wide AX". That is an unofficial mnemonic. The usual explanation is that `R` marks a 64-bit register ("register"), and later in the original `RAX` is also explained that way ("Register A eXtended"). The two explanations contradicted each other. A safe version:
    > - **AX** = A eXtended (the 16-bit register, extended from 8-bit AL/AH)
    > - **EAX** = Extended AX (32-bit)
    > - **RAX** = the 64-bit register (the `R` prefix)
    > - Suffixes for R8 to R15: **D** = double word, **W** = word, **B** = byte

### Size terms and data directives
| Assembly term | Directive | Bits | Bytes | Hex digits | Example |
|---|---|---|---|---|---|
| Byte | `db` | 8 | 1 | 2 | `db 0xFF` |
| Word | `dw` | 16 | 2 | 4 | `dw 0x1234` |
| Double word | `dd` | 32 | 4 | 8 | `dd 0xDEADBEEF` |
| Quad word | `dq` | 64 | 8 | 16 | `dq 0x123456789ABCDEF0` |

> **Fact-check:** the original example was `dq 0x1234566789ABCDEF0`, which has 17 hex digits and cannot fit in 64 bits. I corrected it to 16 digits.
> **Note:** a "word" in x86 means 16 bits for historical reasons, even on a 64-bit CPU. The `W` in `WORD PTR`, `dw`, and register names like `R8W` always means 16 bits.

- Data can be written as decimal, an ASCII character, or hex (NASM syntax):

    ```asm
    var1 db 65          ; decimal 65, which is the letter 'A'
    var2 db 'A'         ; the character A (the assembler converts it to 65)
    var3 db 0x41        ; hex 41, also decimal 65, also 'A'
    var4 db 0x6D, 0x6B  ; the bytes 6D then 6B, same as db 'mk' or db 'm', 'k'
    ```

    > **Fact-check (three fixes):**
    > 1. The original wrote `var1 DB A`. A bare `A` is a symbol name to the assembler. A character must be quoted: `'A'`.
    > 2. The original said `0x6D, 0x41` are "m and k". `0x41` is `A`. The letter `k` is `0x6B`.
    > 3. The original used the name `var1` three times. Two data labels cannot share a name in one file, so I renamed them.

### Classic registers (RAX, RBX, RCX, RDX)

- These four have the most complex naming because they existed in 8-bit and 16-bit processors before the 64-bit era, so they accumulated names over generations.

    | 64-bit | 32-bit | 16-bit | 8-bit low | 8-bit high | Original purpose |
    |---|---|---|---|---|---|
    | RAX | EAX | AX | AL | AH | Accumulator |
    | RBX | EBX | BX | BL | BH | Base |
    | RCX | ECX | CX | CL | CH | Counter |
    | RDX | EDX | DX | DL | DH | Data |

### Index and pointer registers (RSI, RDI, RBP, RSP)

- There is no high-byte access.

    | 64-bit | 32-bit | 16-bit | 8-bit low | 8-bit high | Original purpose |
    |---|---|---|---|---|---|
    | RSI | ESI | SI | SIL | none | Source index |
    | RDI | EDI | DI | DIL | none | Destination index |
    | RBP | EBP | BP | BPL | none | Base pointer |
    | RSP | ESP | SP | SPL | none | Stack pointer |

### The new registers (R8 to R15)

| 64-bit | 32-bit | 16-bit | 8-bit low | 8-bit high |
|---|---|---|---|---|
| R8 | R8D | R8W | R8B | none |
| R9 | R9D | R9W | R9B | none |
| R10 | R10D | R10W | R10B | none |
| R11 | R11D | R11W | R11B | none |
| R12 | R12D | R12W | R12B | none |
| R13 | R13D | R13W | R13B | none |
| R14 | R14D | R14W | R14B | none |
| R15 | R15D | R15W | R15B | none |

- Added in x86-64. They do not exist in 32-bit mode.
- D = double word, W = word, B = byte.
- No high-byte (H) access on any of them.
- R12 to R15 are callee-saved in both Linux and Windows (explained below).

    > **Fact-check:** `SPL`, `BPL`, `SIL`, `DIL` and `R8B` to `R15B` exist only in 64-bit mode. They are encoded with a REX prefix, and an instruction that uses a REX prefix **cannot** also use `AH`, `BH`, `CH` or `DH`. So `mov ah, r8b` is invalid.

### All sub-registers share the same physical bits

```text
RAX = 0x 11 22 33 44 55 66 77 88   (all 64 bits = 8 bytes = 16 hex digits)
EAX = 0x             55 66 77 88   (lower 32 bits only)
 AX = 0x                   77 88   (lower 16 bits only)
 AH = 0x                   77      (bits 8-15, second byte from the bottom)
 AL = 0x                      88   (bits 0-7, lowest byte)
```

```asm
mov rax, 0x1122334455667788

mov al, 0xFF            ; change only the lowest byte
; RAX is now 0x11223344556677FF (only AL changed)

mov ah, 0x00            ; change only bits 8-15
; RAX is now 0x11223344556600FF (only AH changed)

mov ax, 0xBAEF          ; change the lowest 16 bits (bits 0-15)
; RAX is now 0x112233445566BAEF (only AX changed)

mov eax, 0xABCDEF01     ; write to 32-bit EAX
; RAX is now 0x00000000ABCDEF01   (UPPER 32 BITS WERE ZEROED)
```

### The 32-bit zero-extension trap

1. Writing to a 32-bit register (like EAX) automatically **zeroes the upper 32 bits** of the full register (RAX).
2. Writing to a 16-bit or 8-bit sub-register does **not** clear the upper bits.

    ```asm
    ; Scenario: RAX currently holds 0xAAAAAAAABBBBBBBB

    mov eax, 0x12345678     ; write to 32-bit EAX
    ; RAX is now 0x0000000012345678   (upper 32 bits zeroed automatically)

    mov ax, 0xBEEF          ; write to 16-bit AX
    ; RAX is now 0x000000001234BEEF   (only AX changed)

    mov al, 0xFF            ; write to 8-bit AL
    ; RAX is now 0x000000001234BEFF   (only AL changed)
    ```

    > **Fact-check:** the original wrote `mov eax, 0x123455678`, which has 9 hex digits and does not fit in 32 bits. It should be `0x12345678`, which matches the result the original showed.
    > **Teaching note:** because the first line already zeroes the top half, this example does not show that the 16-bit and 8-bit writes leave the top half alone. To see the trap clearly, start from `mov rax, 0xAAAAAAAABBBBBBBB`, run only `mov ax, 0xBEEF`, and notice that `0xAAAAAAAA` survives.

---

## General-purpose registers

### RAX / EAX / AX / AH / AL (the accumulator)

- `RAX` is "Register A eXtended": the `R` marks 64 bits and the `X` comes from the AX lineage.

- **Specific uses**
    1. **Function return values**
        - When a function returns a value, it is placed in RAX before the function returns.
        - The caller reads RAX after the call.

    2. **MUL and IMUL (one-operand form)**
        - RAX is the implicit source and destination.
        - `mul rbx` multiplies RAX x RBX. The low 64 bits of the result go into RAX, the high 64 bits go into RDX.
        - Analogy: two buckets that each hold 2 digits. You multiply 50 x 50 = 2500. The low bucket (RAX) holds `00`, the high bucket (RDX) holds `25`. Read together, RDX:RAX gives 2500.
        - `imul` also has two- and three-operand forms that do not use RAX or RDX.

    3. **DIV and IDIV**
        - The dividend is the 128-bit value RDX:RAX (RDX holds the high 64 bits, RAX the low 64 bits).
        - After the division, the quotient is in RAX and the remainder is in RDX.
        - If the divisor is zero, or the quotient does not fit in 64 bits, the CPU raises a divide error (`#DE`, shown by Linux as SIGFPE).

    4. **Linux system calls**
        - The syscall number goes into RAX before the `syscall` instruction.
        - `RAX = 60` is `exit()`, `RAX = 1` is `write()`, `RAX = 0` is `read()`.
        - The result of the syscall comes back in RAX.

    ```asm
    ; Return value lands in RAX
    ; call a function that returns 42
    ; after the call, RAX = 42
    mov rbx, rax            ; save the return value before RAX gets overwritten


    ; MUL overflowing into RDX:RAX
    mov rax, 0xFFFFFFFFFFFFFFFF     ; RAX = maximum unsigned 64-bit value
    mov rbx, 2
    mul rbx                 ; multiply RAX by RBX
    ; the result is 128 bits: RDX:RAX
    ; RDX = 0x0000000000000001   (high 64 bits, the overflow)
    ; RAX = 0xFFFFFFFFFFFFFFFE   (low 64 bits)


    ; Linux exit() syscall using RAX as the syscall number
    mov rax, 60             ; syscall number 60 = exit()
    mov rdi, 0              ; first argument: exit code 0 (success)
    syscall                 ; the kernel takes over, the program terminates
    ```

    > **Fact-check (added detail, important for reverse engineering):** Linux **syscalls** do not use exactly the same argument registers as normal function calls. The syscall arguments are RDI, RSI, RDX, **R10**, R8, R9 (R10 replaces RCX, because `syscall` overwrites RCX and R11 with the return address and flags).

### RBX / EBX / BX / BH / BL (the base register)

- `RBX` is "Register B eXtended". Historically B stood for **base**.

    1. **Callee-saved register**
        - RBX must be preserved by any function that uses it.
        - If your function uses RBX, push it at the start and pop it at the end.
        - That makes it safe to hold long-lived values.
    2. **Base address for arrays** (a common habit, not a hardware rule)
        - Load the start address of an array into RBX, then access elements as `[rbx + 8]`, `[rbx + 16]`, and so on.
        - RBX stays stable as an anchor while other registers do the indexing.

    ```asm
    ; Using RBX to hold an array base address that survives a function call
    lea rbx, [rel array_start]  ; RBX = address of the first element
    call some_other_function    ; this function may use RAX, RCX, RDX freely
    ; RBX still holds array_start after the call (callee-saved guarantee)
    mov rax, [rbx]              ; first element (RBX is still valid)
    mov rax, [rbx + 8]          ; second element (8 bytes per element)
    ```

    > **Fact-check:** I used `lea rbx, [rel array_start]` because it works in position-independent programs. The original `mov rbx, array_start` only works when the address is fixed at link time.

### RCX / ECX / CX / CH / CL (the counter)

- `RCX` is "Register C eXtended". Historically C stood for **counter**.

    1. **LOOP instruction**: `loop label` decrements RCX by 1, then jumps to the label if RCX is not zero.
    2. **REP prefix**: `rep movsb`, `rep stosb` and similar string instructions repeat RCX times, decrementing RCX each iteration. (The comparing forms `repe` / `repne` can also stop early.)
    3. **Variable shift count**: `shl rax, cl` and `shr rax, cl` shift RAX by the number of positions in CL. It must be CL, no other 8-bit register works.
    4. **Function argument**
        - Windows x64: RCX holds the **first** argument.
        - Linux (System V AMD64): the first argument is in RDI instead, and RCX holds the fourth.

    ```asm
    ; LOOP: repeat a block exactly 5 times
    mov rcx, 5              ; set the loop counter to 5
    top_of_loop:
        ; ... your code here ...
        loop top_of_loop    ; decrement RCX; if RCX != 0, jump to top_of_loop
    ; after this, RCX = 0 and the loop ran 5 times


    ; REP MOVSB: copy memory using RCX as the byte count
    lea rsi, [source_data]  ; RSI = address to copy FROM
    lea rdi, [dest_buffer]  ; RDI = address to copy TO
    mov rcx, 64             ; RCX = how many bytes to copy
    rep movsb               ; copy 64 bytes: after each byte RSI++, RDI++, RCX--


    ; Variable shift using CL
    mov rax, 0b00001111     ; RAX = 0x0F
    mov rcx, 3              ; CL = 3 (shift left by 3 positions)
    shl rax, cl             ; shift RAX left by CL
    ; RAX = 0b01111000 = 0x78
    ```

    > **Fact-check (four fixes):**
    > 1. The original label `top of loop:` contained spaces (invalid) and a stray `top_of_loop` line sat after the loop. Both are cleaned up.
    > 2. One comment said `RDI--`. The string instructions **increment** RSI and RDI when the direction flag (DF) is 0, which is the normal state. They only decrement when DF = 1.
    > 3. The original said binary `1111` represents "7" in hex. `1111` is `F`. So `0b00001111` is `0x0F`.
    > 4. `loop` is slow on modern CPUs. Compilers normally use `dec rcx` followed by `jnz` instead. It is still worth knowing because you will see `loop` in older code.

### RDX / EDX / DX / DH / DL (the data register)

- `RDX` is "Register D eXtended". Historically D stood for **data**.

    1. **MUL overflow**: after `mul rbx`, the product is in RDX:RAX (RDX = high 64 bits).
    2. **DIV dividend**: before `div rbx`, supply the 128-bit dividend in RDX:RAX.
        - For **unsigned** division, clear RDX first (`xor edx, edx`) unless you have a real 128-bit value.
        - For **signed** division (`idiv`), do **not** clear RDX. Use `cqo`, which sign-extends RAX into RDX:RAX.
    3. **I/O port access**: `in` and `out` use DX for the port number. Rare in user code, common in OS, kernel and embedded work.
    4. **Function argument**: third in Linux (System V AMD64), second in Windows x64.

    ```asm
    ; DIV: 100 divided by 7, reading quotient and remainder
    xor edx, edx            ; CRITICAL: clear RDX before dividing (high half of dividend = 0)
    mov rax, 100            ; low half of the dividend = 100
    mov rbx, 7              ; divisor = 7
    div rbx                 ; divide RDX:RAX (which is 0:100 = 100) by RBX (7)
    ; RAX = quotient  = 14    (100 / 7 = 14)
    ; RDX = remainder = 2     (100 mod 7 = 2)
    ```

- **What happens if you forget to clear RDX before DIV?**
    - The dividend becomes `garbage:100`, a completely different (huge) number. Usually the quotient no longer fits in RAX, and the CPU raises a divide error and the program crashes. If it does fit, the answer is simply wrong. It is a classic beginner bug.

    > **Fact-check:** the original said only "your result is nonsense". The crash (`#DE`) is the more common outcome. `xor edx, edx` and `xor rdx, rdx` both clear all of RDX (a 32-bit write zeroes the upper half), and the 32-bit form is shorter.

### RSI / ESI / SI / SIL (source index)
- Designed to hold the **source** address for memory-to-memory copies.
- In modern code its most important role is the **second function argument** on Linux.

- Specific uses:
    1. **String operations (source)**: `movsb/movsw/movsd/movsq`, `cmpsb`, `lodsb` read from `[RSI]` and then advance RSI by 1, 2, 4 or 8 bytes (assuming DF = 0).
    2. **Second argument (Linux System V AMD64)**: in `write(fd, buffer, count)`, the buffer address is in RSI.

### RDI / EDI / DI / DIL (destination index)

- The direct partner of RSI.

    1. **String operations (destination)**: `movsb/movsw/movsd/movsq` and `stosb` write to `[RDI]`. `scasb` only *compares* with `[RDI]`. RDI advances automatically.
    2. **First argument (Linux System V AMD64)**: in `write(fd, buffer, count)`, the file descriptor `fd` is in RDI.

    ```asm
    lea rsi, [source_string]    ; RSI = address to read FROM
    lea rdi, [dest_buffer]      ; RDI = address to write TO
    mov rcx, 12                 ; RCX = 12 bytes to copy
    rep movsb                   ; copy [RSI] -> [RDI], RSI++, RDI++, RCX-- (12 times)
    ; after: RSI and RDI both point 12 bytes past where they started
    ```

### RSP / ESP / SP / SPL (stack pointer)

- RSP always holds the address of the **current top of the stack**: the last item pushed, waiting to be popped.
- It is updated automatically by `push`, `pop`, `call` and `ret` (and also by `leave`, `enter`, and interrupts).

1. **How the stack starts and what "empty" means**

    - When a program starts, the **operating system** (not the CPU) sets up the stack memory.
    - Typical default size: about 8 MB for the main thread on Linux, about 1 MB on Windows. It can vary by OS and by program.
    - A "fresh" stack is not truly empty. It already holds the program's `argc`, `argv`, environment variables and some OS bookkeeping. We say it is "empty" when RSP sits at the high-address start, with nothing of *your* data above it.
    - The CPU does not care what is in RAM. Something counts as "on the stack" if it is at an address **at or above RSP**, up to the stack's starting address. Memory **below** RSP is free.
    - `pop` does not delete data. It moves RSP up so that the data now sits below RSP, outside the stack. The next `push` moves RSP back down and overwrites it.
    - Old values often remain in unused stack memory. They come from **earlier function calls in the same program**, which is why uninitialised local variables can hold leftover data (a real bug class in security work).

    > **Fact-check (three fixes):**
    > 1. The original said the CPU allocates the stack. It is the OS.
    > 2. The original said something is on the stack "if it is at or below" RSP. With a downward-growing stack it is the opposite: on the stack means **at or above** RSP. The original's next sentence ("moving RSP above that data") was actually correct and contradicted it.
    > 3. The original said the leftover data comes from "previous programs". Modern OSes hand each process zero-filled memory so one program cannot read another's leftovers. The leftovers come from the **same** process's earlier calls.
    >
    > **Extra nuance:** on Linux System V x64, a leaf function may use the 128 bytes **below** RSP (the "red zone") without moving RSP. So "below RSP is free" is not true for that ABI, though signal handlers know to skip it.

2. **Two values pushed back to back do not overwrite each other**

    1. Initial: RSP is at 1000 (decimal).
        1. `push A`: the CPU subtracts 8 from RSP (now 992) and writes A at 992.
        2. `push B`: the CPU subtracts 8 again (now 984) and writes B at 984.
    2. Result: A is at 992, B is at 984. They are neighbours.
    3. Popping: you must pop B first (last in, first out). After `pop B`, RSP moves back to 992, and you can then pop A.

    - **Why 8? In 64-bit mode, the default size of a push or pop is 8 bytes (a QWORD).**

    > **Fact-check:** the original said "we subtract 8 because RSP is an 8-byte register". The real reason is that the pushed *data* is 8 bytes in 64-bit mode.

3. **The stack as a LIFO structure**
    - The stack is a region of RAM organised Last In, First Out, exactly like a stack of plates.
        - You can only add a plate on top and remove a plate from the top.
        - You cannot remove one from the middle.
    - In x86-64 the stack stores:
        1. **Return addresses**: `call` pushes the address of the next instruction so `ret` knows where to jump back.
        2. **Local variables**: space for a function's working data that does not fit in registers.
        3. **Saved registers**: callee-saved registers a function must preserve are pushed at the start and popped at the end.
        4. **Overflow arguments**: when there are too many arguments for the registers, the extras go on the stack (more than 6 integer arguments on Linux System V, more than 4 on Windows x64).

4. **Typical process memory layout**

    ```text
            High Addresses
            +------------------------+
            |        Stack           |  <- grows DOWN
            |   (RSP / RBP control)  |
            +------------------------+
            |                        |
            |        (gap)           |
            |                        |
            +------------------------+
            |        Heap            |  <- grows UP
            |   (malloc / new)       |
            +------------------------+
            |   Global / Static      |
            +------------------------+
            |        Code            |
            +------------------------+
            Low Addresses
    ```

    - The OS places the stack at a high address and lets it grow downward. The heap starts near the program's data at a low address and grows upward. Both can expand into the free middle area.
    - On x86, the downward direction is built into the hardware: `push`, `pop`, `call` and `ret` are defined to move RSP down and up.

    > **Fact-check:** the original said "every subsequent architecture and OS kept it for compatibility". That is too strong. Many architectures grow the stack downward, but not all: HP PA-RISC, for example, grows it upward. Also, this diagram is simplified. Real Linux processes also have a region for shared libraries and large `mmap` allocations between the heap and the stack, and ASLR randomises the starting addresses.

5. **PUSH mechanics, step by step**
    - RSP is decreased by the size of the data being pushed.
    - The data is written to the address RSP now points to.

    - `push rax` has the same effect as:

        ```asm
        sub rsp, 8          ; step 1: RSP decreases by 8 (one QWORD)
        mov [rsp], rax      ; step 2: write RAX to the new RSP location
        ```

6. **POP mechanics, step by step**

    - The data is read from the address RSP currently points to.
    - RSP is increased by the size of the data popped.

    - `pop rax` has the same effect as:

        ```asm
        mov rax, [rsp]      ; step 1: read from the current RSP into RAX
        add rsp, 8          ; step 2: RSP increases by 8
        ```

    > **Note:** these pairs are equal in their effect on RSP and memory. `push` and `pop` do **not** change the flags, while `sub` and `add` do.

7. **Push and pop sizes**

    | Mode | Instruction | Size | Effect on RSP |
    |---|---|---|---|
    | 32-bit | `push ax` | 2 bytes | decreases by 2 |
    | 32-bit | `push eax` | 4 bytes | decreases by 4 |
    | 64-bit | `push ax` | 2 bytes | decreases by 2 (needs a size prefix, rarely used) |
    | 64-bit | `push eax` | not allowed | assembler error |
    | 64-bit | `push rax` | 8 bytes | decreases by 8 |

    > **Fact-check (significant error):** the original claimed that in 64-bit mode `push eax` or `push ax` still moves RSP by 8 and zero-extends the value. That is wrong. In 64-bit mode a 32-bit `push` simply does not exist. A 16-bit `push ax` does exist and moves RSP by 2, but it is almost never used because it misaligns the stack. The original's workaround (`sub rsp, 2` then `mov [rsp], ax`) is therefore unnecessary, since `push ax` already does it. The sign-extension behaviour the original described belongs to `push` with an immediate, for example `push 10`, which pushes a full 8-byte value.

8. **Stack alignment (System V AMD64)**

    - The ABI requires RSP to be a multiple of 16 **at the moment a `call` executes**.

        1. Before the `call`, RSP is a multiple of 16.
        2. `call` pushes the 8-byte return address, so at the first instruction of the called function RSP is **16n + 8** (not aligned).
        3. The function must therefore adjust RSP by an **odd** number of 8-byte slots before it makes its own calls. The classic `push rbp` is one slot, which realigns it.
        4. `ret` pops those 8 bytes, so the caller gets its aligned RSP back.

        ```asm
        my_function:                ; on entry: RSP = 16n + 8 (return address just pushed)
            push rbp                ; RSP = 16n     -> aligned
            mov rbp, rsp
            call other_function     ; OK: RSP is a multiple of 16 at the call
            pop rbp                 ; RSP = 16n + 8
            ret                     ; pops the return address; the caller sees 16n again
        ```

    - If nothing is pushed and RSP is a multiple of 16, you can call directly. A misaligned stack can crash inside functions that use aligned SSE instructions such as `movaps` (a well-known cause of crashes in `printf` and `system` calls during exploit development).

    > **Fact-check:** the original said that pushing an *odd* number of QWORDs "breaks" the alignment, and its example pushed `rbx` and then `rax` to fix it. That is only right if RSP was already aligned. Inside a function, RSP starts 8 off (because of the return address), so one push *fixes* it and two pushes *break* it. The original's `ret` explanation was also muddled. Windows x64 also requires 16-byte alignment, plus 32 bytes of "shadow space" above the return address.

### RBP / EBP / BP / BPL (base pointer)

- RBP marks the **fixed reference point of the current function's stack frame**: a stable anchor from which locals and saved arguments can be found even while RSP moves.
- **Setting the anchor** when a function starts:
    - `push rbp`: save the caller's RBP.
    - `mov rbp, rsp`: point RBP at the current stack position.
- **Accessing data without popping**: once set, RBP stays still. Even if you push 100 items, RBP does not move, so you can read any item with simple arithmetic.

- Worked example (decimal addresses, pushing three numbers and reading them back):

    ```asm
    ; Initial state: RBP and RSP are both at 1000
    push 10         ; RSP moves to 992  (address 992 holds 10)
    push 20         ; RSP moves to 984  (address 984 holds 20)
    push 30         ; RSP moves to 976  (address 976 holds 30)

    mov rax, [rbp - 8]      ; RAX is now 10   (1000 - 8  = 992)
    mov rbx, [rbp - 24]     ; RBX is now 30   (1000 - 24 = 976)
    ```

- **Key rule:** subtracting from RBP looks "down" into the frame (locals). Adding to RBP looks "up" at what the caller left.

    > **Fact-check:** the original said `[rbp + 8]` finds the arguments passed to the function. In a normal frame, `[rbp]` is the saved RBP and `[rbp + 8]` is the **return address**. The first argument passed on the stack is at `[rbp + 16]`. (Most arguments arrive in registers in x86-64 anyway.) The original also wrote `mov rbp, esp`, which is invalid (it mixes a 64-bit and a 32-bit register). It must be `mov rbp, rsp`.

- **Prologue and epilogue**

    ```asm
    ; --- PROLOGUE (start of function) ---
    push rbp                ; save the CALLER's RBP (RSP decreases by 8)
    mov rbp, rsp            ; our RBP = current stack position (the frame base)
    sub rsp, 32             ; allocate 32 bytes for locals (RSP decreases by 32)

    ; access locals via RBP
    mov qword [rbp - 8],  10    ; local variable 1 = 10
    mov qword [rbp - 16], 20    ; local variable 2 = 20
    mov qword [rbp - 24], 30    ; local variable 3 = 30

    ; --- EPILOGUE (end of function) ---
    mov rsp, rbp            ; restore RSP to where RBP points (discards all locals)
    pop rbp                 ; restore the CALLER's RBP (RSP increases by 8)
    ret                     ; pop the return address into RIP (RSP increases by 8)
    ```

- The same sequence with concrete addresses:

    ```asm
    ; Before our function is called, assume RSP = 0x7FFF0000
    ; CALL pushed the return address: RSP = 0x7FFEFFF8

    push rbp          ; RSP = 0x7FFEFFF0  (caller's RBP saved)
    mov rbp, rsp      ; RBP = 0x7FFEFFF0  (our frame base is set)
    sub rsp, 24       ; RSP = 0x7FFEFFD8  (24 bytes for 3 local variables)

    ; Memory layout now (high to low addresses):
    ;  0x7FFEFFF8 = return address           (put there by CALL)
    ;  0x7FFEFFF0 = saved RBP                <- RBP points here
    ;  0x7FFEFFE8 = local var 1   [rbp - 8]
    ;  0x7FFEFFE0 = local var 2   [rbp - 16]
    ;  0x7FFEFFD8 = local var 3   [rbp - 24] <- RSP points here

    mov qword [rbp - 8],  100
    mov qword [rbp - 16], 200
    mov qword [rbp - 24], 300

    ; Epilogue: undo everything in reverse order
    mov rsp, rbp      ; RSP = 0x7FFEFFF0  (discard locals)
    pop rbp           ; RSP = 0x7FFEFFF8  (restore the caller's RBP)
    ret               ; RSP = 0x7FFF0000  (pop the return address into RIP)
    ```

    > **Fact-check:** the original listed local var 2 at `0x7FFEFFF0`, which is the saved-RBP address. `[rbp - 16]` is `0x7FFEFFE0`. Also, `mov rsp, rbp` followed by `pop rbp` is exactly what the single instruction `leave` does.

### R8 through R15 (the extended registers)

- Added when Intel and AMD introduced the 64-bit architecture. They do not exist in 32-bit mode.
- No instruction uses them implicitly (unlike RAX with `mul`, or RCX with `loop`).
- They are truly general purpose in hardware. Calling conventions assign some of them to arguments.

    | Register | Linux (System V AMD64) | Windows x64 | Callee-saved? |
    |---|---|---|---|
    | R8 | 5th argument | 3rd argument | No (caller-saved) |
    | R9 | 6th argument | 4th argument | No (caller-saved) |
    | R10 | not an argument | not an argument (scratch) | No (caller-saved) |
    | R11 | not an argument | not an argument (scratch) | No (caller-saved) |
    | R12 | not an argument | not an argument | **Yes**, must be preserved |
    | R13 | not an argument | not an argument | **Yes**, must be preserved |
    | R14 | not an argument | not an argument | **Yes**, must be preserved |
    | R15 | not an argument | not an argument | **Yes**, must be preserved |

    > **Fact-check:** the original said that on Windows R10 is the 5th argument and R11 the 6th. That is wrong. Windows x64 passes only the **first four** arguments in registers (RCX, RDX, R8, R9). The fifth and later go on the stack. R10 and R11 are just volatile scratch registers there.

- Argument registers for the other registers, side by side:

    | Register | Linux (System V AMD64) | Windows x64 |
    |---|---|---|
    | RDI | 1st argument | not an argument |
    | RSI | 2nd argument | not an argument |
    | RDX | 3rd argument | 2nd argument |
    | RCX | 4th argument | 1st argument |

- Callee-saved sets, for reference:

    1. **Linux (System V):** RBX, RBP, R12 to R15 (RSP too, by definition).
    2. **Windows x64:** RBX, RBP, **RDI, RSI**, R12 to R15 (RSP too). Note that RDI and RSI are callee-saved on Windows but are argument registers on Linux.

- **What does *"preserved"* mean?**

    1. If a register is **callee-saved**, a function that uses it must save its original value at the start (usually by pushing it) and restore it before returning (by popping it). The caller's value is never lost.
    2. A **caller-saved** register can be used freely by the function. The caller must assume its value may change across any call.

        ```asm
        ; Using R12 (callee-saved) in a function
        my_function:
            push r12            ; save the caller's R12
            mov r12, 42         ; use R12 for something
            ; ... do work ...
            pop r12             ; restore the caller's R12 before returning
            ret

        ; Using R10 (caller-saved) in a function
        my_other_function:
            mov r10, 99         ; use R10 for something
            ; ... do work ...
            ret                 ; no need to restore R10; the caller must not expect it preserved
        ```

---

## RIP (the instruction pointer)

- Also called the **program counter** on other architectures.
- RIP always holds the memory address of the **next** instruction the CPU will execute.
- After the CPU executes an instruction, RIP automatically advances to the following one.
- You cannot write `mov rip, ...`. RIP only changes through `jmp`, `call`, `ret` and similar instructions.

1. **CALL and RET**

    ```asm
    ; Before CALL: RIP = address of the CALL instruction
    call my_function
    ; CALL does two things:
    ;   1. pushes the address of the NEXT instruction (after the call) onto the stack
    ;   2. sets RIP = address of my_function (jumps there)

    my_function:
        ; ... do stuff ...
        ret
    ; RET does one thing:
    ;   pops the saved return address from the stack into RIP (jumps back)
    ```

    - Since RIP points to the next instruction to execute, setting it to the called function makes the CPU go there immediately. The pushed return address lets `ret` come back to where the caller left off.

### RIP-relative addressing

- In 64-bit mode, an instruction can address data as a **signed 32-bit offset from RIP** instead of as an absolute address.
- This makes position-independent code (PIC) possible: the program works wherever in memory it is loaded. It is essential for shared libraries and PIE executables.
- For `mov rax, [rip + offset]`, the CPU computes the address as the address of the **next instruction** plus the offset.

    ```asm
    ; Suppose the instruction after this one starts at 0x400100
    mov rax, [rip + 0x200]      ; effective address = 0x400100 + 0x200 = 0x400300
    ; this reads 8 bytes from address 0x400300 into RAX
    ```

    > **Fact-check:** the original said data references are "typically" RIP-relative in 64-bit mode. They *can* be, and position-independent code relies on it, but absolute 32-bit addresses are also valid in fixed-address programs. In NASM you write `[rel label]` and the assembler works out the offset. The example's `0x400100` is the address of the instruction **after** the `mov`, because that is what RIP holds while the `mov` executes (this `mov` is 7 bytes long, so it starts at `0x4000F9`).

### RIP for security research

- **Controlling RIP means controlling what code runs next.** That is the central goal of most binary exploitation techniques.
- When a function executes `ret`, it pops the return address from the stack into RIP.
- If an attacker has overwritten that return address (via a stack buffer overflow, for example), `ret` loads the attacker's chosen address into RIP.
- The CPU then executes whatever is at that address: shellcode, a ROP gadget, or a function such as `system`.

    ```asm
    ; Normal RET behaviour:
    ; stack top = 0x401234 (legitimate return address placed by CALL)
    ret         ; RIP = 0x401234, execution continues at 0x401234

    ; Exploited RET behaviour:
    ; stack top = 0xDEADBEEF (overwritten by an attacker via a buffer overflow)
    ret         ; RIP = 0xDEADBEEF, the CPU tries to execute attacker-chosen code
    ```

    > **Note:** modern systems add defences against this (non-executable stack, stack canaries, ASLR, and on newer CPUs a hardware shadow stack), which is why plain "overwrite the return address and jump to shellcode" rarely works unchanged today.

---

## RFLAGS (the flags register)

- A 64-bit register in which each individual bit is an independent yes/no flag, tracking the CPU's state and the results of operations.
- You rarely set most flags directly. The CPU updates them after certain instructions (arithmetic, compare), or you use flag instructions like `clc`, `stc`, `cld`, `std`. `pushfq` and `popfq` read and write the whole register.

    | Flag | Bit | Short | Set to 1 when... | Used by |
    |---|---|---|---|---|
    | Carry | 0 | CF | Unsigned overflow (carry out), or borrow in a subtraction | `jb`, `jnb`, `jae`, `jc`, `jnc` |
    | Parity | 2 | PF | The **lowest byte** of the result has an even number of 1 bits | `jp`, `jnp` |
    | Auxiliary | 4 | AF | BCD carry or borrow out of the low 4 bits | rarely used in modern code |
    | Zero | 6 | ZF | The result is zero | `je`, `jz`, `jne`, `jnz` |
    | Sign | 7 | SF | The result is negative (most significant bit is 1) | `js`, `jns` |
    | Interrupt | 9 | IF | Hardware interrupts are allowed | `cli` (clear), `sti` (set) |
    | Direction | 10 | DF | Set manually with `std` (cleared with `cld`) | controls the direction of string instructions |
    | Overflow | 11 | OF | Signed overflow: the result is too large or too small for a signed value | `jo`, `jno` |

    > **Fact-check (three fixes):**
    > 1. The original said PF checks whether "the result" has an even number of 1s. It only looks at the **lowest 8 bits** of the result.
    > 2. `cli` and `sti` are privileged. In normal user programs they cause a fault, so they matter for kernel and driver work.
    > 3. DF affects `movs`, `lods`, `stos`, `scas` and `cmps`. DF = 0 means RSI and RDI go **up**, DF = 1 means **down**. The System V ABI requires DF = 0 on function entry and exit.

1. **CMP and TEST with conditional jumps**

    ```asm
    ; cmp performs a subtraction (result discarded) to set flags
    mov rax, 5
    cmp rax, 5          ; computes 5 - 5 = 0, flags set:
    ; CF = 0 (no unsigned borrow, since 5 is not less than 5)
    ; ZF = 1 (result is zero)
    ; SF = 0 (result is not negative)
    je equal_label      ; jumps because ZF is 1 (5 == 5)

    ; test performs a bitwise AND of two operands (result discarded) and sets flags
    mov rax, 0          ; RAX = 0
    test rax, rax       ; 0 AND 0 = 0, flags set:
    ; ZF = 1 (result is zero)
    ; CF = 0 (test always clears CF and OF)
    jz zero_label       ; jumps because ZF is 1 (RAX is zero)
    ```

2. **Flags after arithmetic**

    ```asm
    ; Detecting signed overflow
    mov rax, 0x7FFFFFFFFFFFFFFF     ; largest positive signed 64-bit integer
    ; decimal 9223372036854775807
    add rax, 1                      ; RAX = 0x8000000000000000
    ; as a signed number that is -9223372036854775808 (wrapped to negative)
    ; OF = 1 (signed overflow: the sign changed unexpectedly)
    ; SF = 1, ZF = 0, CF = 0

    ; Detecting unsigned underflow
    mov rax, 0
    sub rax, 1                      ; RAX = 0xFFFFFFFFFFFFFFFF
    ; as signed this is -1, as unsigned it is 18446744073709551615
    ; CF = 1 (unsigned borrow: the result wrapped around)
    ; ZF = 0 (result is not zero)
    ; SF = 1 (the top bit is 1)
    ; OF = 0 (no signed overflow: 0 - 1 = -1 fits)
    ```

    > **Fact-check:** the original used `#` as a heading marker inside the assembly blocks. In NASM only `;` starts a comment, so I converted them to headings and `;` comments. The arithmetic and the flag results in these two examples are correct.
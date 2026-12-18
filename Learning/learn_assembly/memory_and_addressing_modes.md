# MEMORY AND ADDRESSING MODES
---
## Table of content
- [MEMORY AND ADDRESSING MODES](#memory-and-addressing-modes)
  - [Table of content](#table-of-content)
  - [Which assembler is this?](#which-assembler-is-this)
  - [Why move data between memory and registers](#why-move-data-between-memory-and-registers)
    - [A worked example (corrected)](#a-worked-example-corrected)
    - [`mov <mem>, <reg>` versus `mov <reg>, <reg>`](#mov-mem-reg-versus-mov-reg-reg)
    - [Why move data from registers back to memory?](#why-move-data-from-registers-back-to-memory)
  - [I. Declaring static data regions](#i-declaring-static-data-regions)
    - [Labels and sequential layout](#labels-and-sequential-layout)
    - [Uninitialised values and lists](#uninitialised-values-and-lists)
    - [Arrays of doublewords, and accessing items without labels](#arrays-of-doublewords-and-accessing-items-without-labels)
    - [Repeating data](#repeating-data)
    - [Decimal, ASCII or hex: three ways to write the same byte](#decimal-ascii-or-hex-three-ways-to-write-the-same-byte)
    - [Questions about layout](#questions-about-layout)
  - [Square brackets: with and without](#square-brackets-with-and-without)
    - [MOVZX and MOVSX](#movzx-and-movsx)
  - [Sub-registers share the same bits (recap)](#sub-registers-share-the-same-bits-recap)
  - [Visual representation of storage (endianness)](#visual-representation-of-storage-endianness)
    - [Why the upper 16 bits of EAX have no name](#why-the-upper-16-bits-of-eax-have-no-name)
  - [II. Addressing memory](#ii-addressing-memory)
    - [Valid address calculations](#valid-address-calculations)
    - [Invalid address calculations](#invalid-address-calculations)
  - [III. Size directives](#iii-size-directives)
    - [Size mismatches (EAX versus AL)](#size-mismatches-eax-versus-al)
  - [Quick rules](#quick-rules)
---

## Which assembler is this?

- The original mixes two assemblers without saying so. Its data syntax (`.DATA`, `DUP`, `?`, `BYTE PTR`) is **MASM** style, and its program skeleton (`global _start`, `0x41`, `[var]`) is **NASM** style. You use NASM on Linux, so the examples below are written for NASM, with the MASM difference noted where it matters.

    | Topic | MASM (Windows) | NASM (your Linux setup) |
    |---|---|---|
    | Data section | `.DATA` | `section .data` |
    | Code section | `.CODE` | `section .text` |
    | Hex literal | `41h` | `0x41` (or `41h`) |
    | Label contents vs address | `mov eax, var` loads the **contents**, because the label remembers its size | `mov eax, [var]` loads the contents. `mov eax, var` loads the **address** |
    | Address of a label | `OFFSET var` | `var` (or `lea`) |
    | Size keyword | `DWORD PTR [ebx]` | `dword [ebx]` (no `PTR`) |
    | Repeat data | `10 DUP(0)` | `times 10 db 0` (`10 dup (0)` also works from NASM 2.15) |
    | Uninitialised data | `?` | `resb 10` in `.bss` (`?` also works from NASM 2.15) |
    | Read-only data | `.CONST` section | `section .rodata`, or `name equ 5` for a plain constant |
    | Labels | not case-sensitive by default | **case-sensitive** (`myvar` and `myVar` are different) |

    > **Fact-check:** the original wrote the section names in capitals (`.DATA`, `.TEXT`) and also said "use the `CONST` directive to declare a variable as a constant". In NASM the standard section names are lowercase (`.text`, `.data`, `.bss`), so use those. In MASM, `.CONST` starts a whole read-only *section*. It is not a keyword you put on a single variable.

---

## Why move data between memory and registers

- The CPU is the part of the computer that does the arithmetic and comparisons.
- It has only a few registers (8 general-purpose ones in 32-bit x86, 16 in x86-64), and they are very fast.
- RAM is much larger than the register file but much slower to reach. RAM is "dumb": it only holds data until the CPU asks for it.

    > **Fact-check (important):** the original gave this as a rule: "the CPU can only operate on data in its registers, so to use data in memory you must first load it into a register." That is not how x86 works. Most x86 instructions accept **one memory operand directly**: `add eax, [num2]` reads memory and adds in a single instruction (the original's own example does exactly this). The real rules are:
    > 1. An instruction can have **at most one** memory operand. There is no memory-to-memory `mov`.
    > 2. So moving a value from one variable to another takes two steps: load into a register, then store from it.

### A worked example (corrected)

```asm
section .data
num1    dd 5            ; a 4-byte variable holding 5
num2    dd 10           ; a 4-byte variable holding 10
result  dd 0            ; a 4-byte variable holding 0

section .text
global _start

_start:
    mov eax, [num1]     ; load the 4 bytes at num1 into EAX: EAX = 5
    add eax, [num2]     ; add the 4 bytes at num2, straight from memory: EAX = 15
    mov [result], eax   ; store the 4 bytes of EAX into result

    mov eax, 60         ; exit() syscall number
    xor edi, edi        ; exit code 0
    syscall
```

- Try it:

    ```bash
    nasm -f elf64 add.asm -o add.o
    ld add.o -o add
    gdb -q ./add
    ```

- In gdb: `break _start`, `run`, `stepi 3`, then `x/dw &result` should show 15.

    > **Fact-check (serious bug in the original):** it used `mov RAX, [num1]`, `add RAX, [num2]` and `mov [result], RAX` on variables declared with `DD` (4 bytes). A 64-bit register reads and writes **8 bytes**, so the original code actually does this:
    > 1. `mov rax, [num1]` reads num1 **and** num2 together: RAX = `0x0000000A00000005`, not 5 (x86 is little-endian, so num1's bytes are the low half).
    > 2. `add rax, [num2]` reads num2 and `result` together and adds them: RAX = `0x0000000A0000000F`, not 15.
    > 3. `mov [result], rax` writes 8 bytes into a 4-byte variable. The low half is correct (15), but the other 4 bytes **overwrite whatever follows `result`** in memory.
    >
    > The rule: **the size of the register decides how many bytes are read or written.** A `dd` variable needs a 32-bit register (`eax`). A `dq` variable needs a 64-bit one (`rax`). This is the same mistake class as an out-of-bounds read/write in C.
    > I also added the `exit` syscall. Without it, execution runs off the end of `_start` and crashes.

### `mov <mem>, <reg>` versus `mov <reg>, <reg>`

1. `mov [rbx], rax`
    - You are telling the CPU: "look at the number inside RBX, go to that address in RAM, and write the value of RAX there."
    - If RBX holds `0x2000` and RAX holds `1`, the 8 bytes at address `0x2000` become `01 00 00 00 00 00 00 00`.
    - This saves the value into RAM so it can be used later.
2. `mov [var], rax`
    - "Copy the number in RAX into the memory at the label `var`."
    - This saves RAX to the variable `var` in RAM.
3. `mov rax, rbx`
    - "Copy the number in RBX into RAX."
    - No RAM is touched, so it is much faster than a memory access.

> **Fact-check:** the original used `RBX = 0x00000000` as its example address. Address 0 is the NULL page, and writing there crashes a real program. It is fine as a thought experiment, but not as code you run.

### Why move data from registers back to memory?

- After computing in registers, you often need the result in RAM to keep it, share it with other parts of the program, print it, or write it to a file. Anything you hand to the operating system (a buffer for `write`, for example) must be in memory.

---

## I. Declaring static data regions

- You declare global variables with data directives, in the `.data` section.
- Variables in `.data` are mutable (writable).
- The directives are:

    | Directive | Name | Size | Unsigned range | In C |
    |---|---|---|---|---|
    | `db` | Define Byte | 1 byte (8 bits) | 0 to 255 | `char` |
    | `dw` | Define Word | 2 bytes (16 bits) | 0 to 65535 | `short` |
    | `dd` | Define Doubleword | 4 bytes (32 bits) | 0 to 4294967295 | `int` |
    | `dq` | Define Quadword | 8 bytes (64 bits) | 0 to 18446744073709551615 | `long long` (also `long` on 64-bit Linux) |

    > **Fact-check:** the original said `dd` is `int/long`. `long` is 4 bytes on 64-bit Windows but 8 bytes on 64-bit Linux, so only `int` is a safe match for a 4-byte `dd`.

- **Characters in data directives.** A character is just a number (its ASCII code), and the assembler converts it for you.
    1. A byte can hold one character, for example `'A'` (65) or `'B'` (66).
    2. A word, doubleword or quadword can hold 2, 4 or 8 characters. The bytes are stored **in the order you wrote them**, so when you load them into a register the first character ends up in the lowest byte (little-endian).

        ```asm
        dw 'AB'         ; memory: 41 42      -> loaded into AX: 0x4241
        dd 'ABCD'       ; memory: 41 42 43 44 -> loaded into EAX: 0x44434241
        ```

### Labels and sequential layout

- Labels give names to locations. They are not real variables with types. A label is only an address, so it is the instructions that decide the size. Data declared in sequence sits in memory one item after the other.

    ```asm
    section .data
    var1    db 64               ; a byte holding 64
    var2    db 'A'              ; a byte holding 65 (quotes are mandatory for a character)
    var3    dw 'BD'             ; a word: bytes 42 44 in memory
    var4    dd 'ABCD'           ; a doubleword: bytes 41 42 43 44 in memory
            db 10               ; an unlabelled byte, located at var4 + 4
    ```

    > **Fact-check (three fixes):**
    > 1. The original wrote `var3 DW BD` and `var4 DD ABCD` without quotes. Without quotes, `BD` and `ABCD` are names of symbols, not characters. They must be `'BD'` and `'ABCD'`.
    > 2. The original said the unlabelled byte is at `var4 + 1`. `var4` is a 4-byte doubleword, so the next byte is at **`var4 + 4`**.
    > 3. The original said unlabelled data is useful for "reserving space for later". Its real, common use is to continue the data of the label above it, most often to end a string:
    >
    > ```asm
    > msg  db 'Hello', 10        ; 10 is the newline character (line feed)
    > cstr db 'Hello', 0         ; 0 is the NUL terminator that C strings need
    > ```
    >
    > Space you want to fill at runtime is reserved with a *labelled* buffer (`buf resb 64` in `.bss`, or `buf times 64 db 0`).

### Uninitialised values and lists

```asm
var5    db ?                ; one byte with no chosen value (value to be filled at runtime)
var6    db 1, 2, 3          ; three bytes: 1, 2, 3 (only the first is labelled)
var20   dd 1, 2, 3          ; three doublewords, 12 bytes in total
```

- The three bytes of `var6` sit one after the other. The second and third have no label, but you can reach them as `[var6 + 1]` and `[var6 + 2]`.
- `?` means "I do not care what the value is". In practice the bytes are usually zero, but do not rely on that.
- In NASM, the traditional way to reserve uninitialised space is `resb`, `resw`, `resd` and `resq` inside `section .bss`. The `?` form works from NASM 2.15 onward.

- **Isn't it wasting memory to use `dd` for values that fit in a byte?**
    - Yes, it uses 4 times the space. It is done when the values will be used as `int`-sized values (for example an array of 32-bit integers, matching C's `int[]`), or when you expect them to grow later. Choose the smallest directive that fits if memory is tight.

### Arrays of doublewords, and accessing items without labels

```asm
var7    dd 'ct', 'cl', 'ad'     ; three doublewords
```

- Each string is padded with zero bytes up to 4 bytes, so the memory looks like this:

    | Offset | Bytes | Value as a 32-bit number |
    |---|---|---|
    | var7 + 0 | 63 74 00 00 (`c`, `t`) | 0x00007463 |
    | var7 + 4 | 63 6C 00 00 (`c`, `l`) | 0x00006C63 |
    | var7 + 8 | 61 64 00 00 (`a`, `d`) | 0x00006461 |

    - The second and third doublewords have no label, so you reach them with an **offset** from the label:

        ```asm
        mov eax, [var7]         ; first doubleword
        mov eax, [var7 + 4]     ; second doubleword
        mov eax, [var7 + 8]     ; third doubleword
        ```

    > **Fact-check (the same RAX bug again):** the original used `MOV RAX, [var7 + 4]` and called it "the second doubleword". A 64-bit `rax` reads **8 bytes**, so `mov rax, [var7 + 4]` reads the second **and third** doublewords together (`0x0000646100006C63`), and `mov rax, [var7 + 8]` reads the third doubleword **plus 4 bytes beyond the end of `var7`**. Use `eax` for a `dd`.
    > The original also showed `'ct'` as "99,116". The characters are right (`c` = 99, `t` = 116), but they sit in the lowest two bytes of a 4-byte value, with two zero bytes above.

- **Why was RAX used? Could another register be used?**
    - There is no special reason. Any general-purpose register works, as long as its **size matches the data**: 32-bit registers (`eax`, `ebx`, `ecx`, `edx`, `esi`, `edi`, `r8d`...) for `dd`, 64-bit registers for `dq`. The original's explanation (that RAX is "convenient") is only a convention. Just do not overwrite a value you still need.

- **Could I use AL to access the doublewords?**
    - `mov al, [var7]` is legal: it loads **only the lowest byte** of the doubleword (the byte at the lowest address, which in little-endian is the least significant one). What AL cannot do is hold the whole 4-byte value.

    - The same text as bytes:

        ```asm
        var7    db 'ct', 'cl', 'ad'     ; same as: db 'ctclad'  -> six bytes: 63 74 63 6C 61 64
        mov al, [var7]                  ; AL = 'c' = 99, the first byte
        ```

        - `db` always stores single bytes, so the assembler splits the strings into six separate bytes. Only the first byte carries the label `var7`.

### Repeating data

```asm
var21   times 10 db 0           ; 10 bytes, all zero    (NASM 2.15+ also accepts: db 10 dup (0))
var22   times 10 db '?'         ; 10 bytes of the character '?'  (not the same as uninitialised)
var10   times 10 db 'A'         ; 10 bytes, each 'A'
var11   times 10 db 'AB'        ; 'AB' is 2 bytes, repeated 10 times = 20 bytes
```

- `var21` occupies 10 bytes: `var21` to `var21 + 9`. The next variable you declare sits at `var21 + 10`.
- In NASM, single quotes and double quotes mean the same thing, so `'AB'` and `"AB"` are the same string. Backticks are different: they allow escapes like `\n`.

For uninitialised space, in `.bss`:

```asm
section .bss
buf     resb 10             ; reserve 10 bytes, no initial value stored in the file
```

### Decimal, ASCII or hex: three ways to write the same byte

```asm
db 65           ; decimal 65, which is the letter 'A'
db 'A'          ; the character A (the assembler converts it to 65)
db 0x41         ; hex 41, also decimal 65, also 'A'
db 0x6D, 0x6B   ; two bytes: hex 6D and 6B, which are 'm' and 'k'. Same as db 'mk' or db 'm', 'k'
```

- All of these store exactly the same bytes. Use whichever reads best.

> **Fact-check:** the original comment on `0x6D, 0x6B` said "Stores hex 41 and 6D". It stores `6D` and `6B`. Also, it used `var1 DB A` (no quotes), which would name a symbol, not the letter A.

- Size in hex digits:

    | Size | Bits | Hex digits | Example |
    |---|---|---|---|
    | 1 byte | 8 | 2 | `0xFF`, `0x41` |
    | 2 bytes | 16 | 4 | `0xFFAB` |
    | 4 bytes | 32 | 8 | `0xAABBCCDD` |
    | 8 bytes | 64 | 16 | `0xAABBCCDDEEFF0011` |

### Questions about layout

1. **If `var1 db 64` is followed by `var2 db 'A'`, can I reach `var2` as `var1 + 1`?**
    - Yes, because items declared one after the other sit next to each other in the same section. Still, prefer the label name (`[var2]`). It is more readable and still correct if you later insert a variable between them.

2. **What happens if I store a long word, like `elephant`, in a `dw`?**
    ```asm
    dw 'elephant'
    ```
    - The result depends on the assembler. **NASM accepts it.** According to the NASM documentation, a string in `dw`/`dd`/`dq` is emitted byte by byte and padded with zero bytes up to a multiple of the unit size. For example `dw 'abc'` produces `61 62 63 00`. So `dw 'elephant'` produces the 8 bytes `e l e p h a n t`, which is 4 words, and it does not drop letters. MASM, as far as I know, rejects a string that long in a `DW`.

    > **Fact-check:** the original said NASM would give an error or warning such as "character constant too long" and would not accept it. That is not what the NASM documentation describes for data directives.

    - The reason the original stated for the error is also not the right model: the unit directive (`dw`) is only the size of one *chunk*, and a list or a long string simply makes several chunks.

3. **Why is `dw` called a "word" if it holds only 2 bytes?**
    - "Word" is a historical term from the 16-bit era (the 8086), when a word was 16 bits. x86 kept the naming for compatibility, so a word is still 16 bits on a 32-bit or 64-bit CPU, and a "doubleword" is 32 bits.

---

## Square brackets: with and without

```asm
mov rax, [rbx]      ; memory <- go to the address held in RBX and load 8 bytes (like rax = *rbx in C)
mov rax, rbx        ; register <- register: copy the number in RBX into RAX
```

1. With brackets, the register holds an **address**, and the instruction reads or writes the memory there. This is a register-memory instruction.
2. Without brackets, you are only moving the number in the register. This is a register-register instruction.

```asm
mov rbx, 0x12345678              ; RBX = 0x12345678 (just a number)
mov dword [rbx], 0xABCDEF01      ; the 4 bytes at address 0x12345678 = 0xABCDEF01

mov rax, rbx                     ; RAX = 0x12345678
mov eax, [rbx]                   ; EAX = 0xABCDEF01 (the 4 bytes stored at that address)
```

> **Fact-check (four fixes):**
> 1. The original commented `mov RAX, [RBX]  # RAX = *EBX`. It should be `*RBX`.
> 2. The original said `mov RAX, RBX` "is invalid due to size difference". It is perfectly valid: both are 64-bit. (That sentence was probably left over from an `EAX`/`AL` example.)
> 3. The original wrote `mov [RBX], 0xABCDEF01` with no size. That is the ambiguous case that section III describes: the assembler cannot tell whether you mean 1, 2, 4 or 8 bytes, so it needs `dword`.
> 4. The original loaded the value back with `mov RAX, [RBX]` and claimed RAX = `0xABCDEF01`. That reads 8 bytes, so the top 4 bytes are whatever was already in memory. Use `eax` to read back a `dword`.
> Also, address `0x12345678` is not mapped in a normal program, so this is a demonstration of the idea. In a real program, point RBX at your own variable.

**Summary of the two forms**

1. **Register <-> memory** (with brackets): the size comes from the register, so it works cleanly.
2. **Register <-> register** (no brackets): the sizes must match exactly. To move a smaller value into a larger register, use `movzx` or `movsx`.

### MOVZX and MOVSX

```asm
mov eax, al         ; INVALID: 8-bit source and 32-bit destination

; correct ways:
movzx eax, al       ; zero-extend: EAX = 0x000000xx
movsx eax, al       ; sign-extend: fill the upper bits with copies of the sign bit
```

**`movzx` (zero-extend) always fills with zeros.** If AL held `01000001`, EAX becomes `00000000 00000000 00000000 01000001`. Use it for unsigned values (a count, an ASCII code, a plain positive number).

**`movsx` (sign-extend) fills with copies of the leftmost bit of the source.** Use it for signed values (which can be negative).

| AL before | Leftmost bit | EAX after `movsx eax, al` |
|---|---|---|
| `01000001` | 0 | `00000000 00000000 00000000 01000001` |
| `11001000` | 1 | `11111111 11111111 11111111 11001000` |

Use them when moving from a **small** register to a **big** one.

> **Added detail:** to widen 32 bits into 64 bits: `mov eax, ebx` zero-extends automatically (a 32-bit write clears the upper half, see below). To sign-extend 32 into 64, use `movsxd rax, ebx`. There is no `movzx` from a 32-bit source.

---

## Sub-registers share the same bits (recap)

This repeats material from the registers notes, with the same corrections.

```text
RAX = 0x 11 22 33 44 55 66 77 88   (all 64 bits = 8 bytes = 16 hex digits)
EAX = 0x             55 66 77 88   (lower 32 bits)
 AX = 0x                   77 88   (lower 16 bits)
 AH = 0x                   77      (bits 8-15, second byte from the bottom)
 AL = 0x                      88   (bits 0-7, lowest byte)
```

```asm
mov rax, 0x1122334455667788

mov al, 0xFF            ; change only the lowest byte
; RAX = 0x11223344556677FF

mov ah, 0x00            ; change only bits 8-15
; RAX = 0x11223344556600FF

mov ax, 0xBAEF          ; change the lowest 16 bits
; RAX = 0x112233445566BAEF

mov eax, 0xABCDEF01     ; write to 32-bit EAX
; RAX = 0x00000000ABCDEF01    (upper 32 bits were ZEROED)
```

**The 32-bit zero-extension trap**

1. Writing to a 32-bit register (like EAX) automatically **zeroes the upper 32 bits** of the full 64-bit register.
2. Writing to a 16-bit or 8-bit sub-register does **not** clear the other bits.

```asm
; Scenario: RAX holds 0xAAAAAAAABBBBBBBB, and we run only this:
mov ax, 0xBEEF
; RAX = 0xAAAAAAAABBBBBEEF    only the lowest 16 bits changed, the rest survived

mov eax, 0x12345678
; RAX = 0x0000000012345678    the upper 32 bits were wiped
```

> **Fact-check:** the original had two typos copied from the registers notes: `mov rax, 0x112233445667788` (15 digits, one `55` missing) and `mov eax, 0x123455678` (9 digits, too big for 32 bits). I corrected both. I also rewrote the trap example so it starts from the value that shows the difference (the original's first line wiped the upper half before the 16-bit and 8-bit lines ran).

---

## Visual representation of storage (endianness)

```asm
section .data
myvar   dd 0xAABBCCDD       ; 4 bytes in memory, lowest address first: DD CC BB AA

section .text
        mov eax, [myvar]    ; EAX = 0xAABBCCDD (all 32 bits)
```

```text
Inside the EAX register (most significant byte on the left):

   |  AA  |  BB  |  CC  |  DD  |
                  |  AH  |  AL  |
                  |     AX      |

In memory (lowest address on the left):

   address:   myvar+0   myvar+1   myvar+2   myvar+3
   byte:        DD        CC        BB        AA
```

**Little-endian** means the **least significant byte is stored at the lowest address**. x86 is little-endian.

1. When you write EAX to memory, the bytes land in the order `DD CC BB AA`.
2. When you read those four bytes back into EAX, you get `0xAABBCCDD` again.
3. Because the round trip returns the same number, you do not notice it in normal code. The original described this as "flipping twice". It is a good mental model, but the CPU does not literally flip anything: the store just writes the lowest byte first and the load reads it the same way.
4. You **do** see it whenever you look at memory byte by byte: in a debugger (`x/4xb &myvar` in gdb shows `dd cc bb aa`), in hex dumps, and in exploit work, where an address like `0x0804A010` has to be written as the bytes `10 A0 04 08`.

> **Fact-check:** the original's second diagram (the memory bytes) still carried the labels `AH`, `AL` and `AX`. Those names belong to the **register**, not to memory. Memory has no AH/AL.
> The original also wrote `mov EAX, [myVar]` after declaring `myvar`. NASM labels are **case-sensitive**, so `myVar` and `myvar` are two different names and the second one would be an undefined symbol.

**Notes on NASM and MASM (from the original, confirmed):**

1. In NASM, variables must be written with square brackets to read their contents. `mov eax, myvar` loads the **address** of `myvar`, not the data.
2. In MASM, `mov eax, myvar` loads the contents, because MASM remembers that `myvar` is a `DWORD`. (For the address, MASM uses `OFFSET myvar`.)

### Why the upper 16 bits of EAX have no name

1. When Intel built the 8086, the main register was AX (16 bits).
2. With the 32-bit 80386 they added the upper 16 bits and named the whole thing **EAX** (E = Extended).
3. The new upper half never got its own name, because there is no instruction that can address "just the upper 16 bits of EAX" directly. If you need them, you shift them down:

```asm
mov eax, 0xABCDEF10     ; EAX = 0xABCDEF10
mov ebx, eax            ; copy EAX into EBX
shr ebx, 16             ; shift right by 16 bits: the upper half drops into the lower half
; EBX = 0x0000ABCD, so BX now holds what was the upper 16 bits of EAX
```

In 64-bit mode this repeats: the full register is RAX, and the upper 32 bits of RAX have no name either (`shr rax, 32` brings them down).

---

## II. Addressing memory

1. In the examples above, a label such as `var` is replaced by the assembler with a number: the address of that memory.
2. Beyond a plain label, x86 can compute an address with this general form:

```text
[ base  +  index * scale  +  displacement ]
```

| Part | What it can be |
|---|---|
| base | any general-purpose register |
| index | any general-purpose register **except ESP/RSP** |
| scale | 1, 2, 4 or 8 (applied to the index register only) |
| displacement | a signed 32-bit constant, **which can be negative** |

3. Up to two registers can be used (base and index), plus the constant. All registers in one address must be the same size (do not mix a 32-bit and a 64-bit register).
4. This works with many instructions, not only `mov`.
5. `mov` has two operands: the first is the **destination** and the second is the **source**.

In 32-bit mode these are `EAX`, `EBX`... registers. In 64-bit mode you normally use `RAX`, `RBX`... in the same way.

> **Fact-check:** the original said a label becomes a "32-bit quantity" and the registers are "32-bit registers". That describes 32-bit mode. In 64-bit mode, addresses are 64-bit, and a label is usually encoded as a 32-bit offset from RIP (`[rel label]`).

### Valid address calculations

| Instruction | What it does |
|---|---|
| `mov eax, [ebx]` | Load the 4 bytes at the address held in EBX into EAX |
| `mov [var], ecx` | Store the 4 bytes of ECX at the address `var` |
| `mov eax, [ebx + 4]` | Load the 4 bytes at address EBX + 4 |
| `mov eax, [ebx + ecx]` | Load the 4 bytes at address EBX + ECX |
| `mov eax, [ebx + ecx*4]` | Load the 4 bytes at address EBX + 4 x ECX |
| `mov eax, [ebx + ecx*4 + 8]` | Load the 4 bytes at address EBX + 4 x ECX + 8 |

This is why `[ebx + ecx*4]` is the shape of "array element": EBX is the array start, ECX is the element number, and `*4` is the element size (a 4-byte `int`).

### Invalid address calculations

| Instruction | Why it is invalid |
|---|---|
| `mov eax, [ebx + ecx*3]` | The scale can only be 1, 2, 4 or 8. There is no x3 |
| `mov eax, [ebx - ecx]` | A **register** cannot be subtracted |
| `mov eax, [ebx + ecx + edx]` | Only two registers are allowed (base and index) |

> **Fact-check (two clarifications):**
> 1. The original said "the x86 does not support subtraction in memory addresses; addresses must be built with addition". That is only true for **registers**. You can subtract a **constant**, because the displacement is a signed number: `[ebp - 8]` and `[rbp - 24]` (used throughout the registers notes) are valid.
> 2. NASM is helpful with some "illegal" forms. For a *single* register it rewrites `[ebx*5]` as `[ebx*4 + ebx]`, using the same register twice. That trick cannot rescue `[ebx + ecx*3]`, which would need three registers (EBX, ECX and a second ECX). For multiplication like this, use `lea` (for example `lea eax, [ecx + ecx*2]` computes 3 x ECX).

---

## III. Size directives

1. Usually, the size of the memory region can be worked out from the instruction.
    - If you load a 32-bit register, the assembler knows you mean 4 bytes of memory.
    - If you store a single-byte register, it knows you mean 1 byte.
2. Sometimes the size is **ambiguous**:

```asm
mov [ebx], 2        ; ambiguous: 1 byte? 2 bytes? 4 bytes?
```

   The value 2 fits in any size, and nothing else says which one you mean, so the assembler needs a size keyword.

3. The size keywords:

| NASM | MASM | Size |
|---|---|---|
| `byte` | `BYTE PTR` | 1 byte |
| `word` | `WORD PTR` | 2 bytes |
| `dword` | `DWORD PTR` | 4 bytes |
| `qword` | `QWORD PTR` | 8 bytes |

> **Fact-check:** the original listed four keywords and then said they indicate "sizes of 1, 2 and 4 bytes respectively". The fourth, `QWORD`, is 8 bytes. NASM writes the size without `PTR` (`byte [ebx]`). `PTR` is MASM syntax (and GNU assembler's Intel syntax).

```asm
mov byte  [ebx], 2      ; the single byte at address EBX = 2
mov word  [ebx], 2      ; the 2 bytes at address EBX = 0x0002
mov dword [ebx], 2      ; the 4 bytes at address EBX = 0x00000002
mov qword [rbx], 2      ; the 8 bytes at address RBX = 0x0000000000000002 (64-bit mode only)
```

> **Fact-check:** the original wrote `mov QWORD PTR [ebx], 2`. A 64-bit store does not exist in 32-bit mode (there are no 64-bit registers or immediates), and in 64-bit mode `[ebx]` would use a truncated 32-bit address. The valid 64-bit form is `[rbx]`.

### Size mismatches (EAX versus AL)

| Instruction | Valid? | Why |
|---|---|---|
| `mov eax, [ebx]` | yes | The register is 32-bit, so 4 bytes are loaded |
| `mov al, [ebx]` | yes | The register is 8-bit, so 1 byte is loaded |
| `mov al, ebx` | **no** | A register-register `mov` needs both sizes equal. No such instruction exists |
| `mov eax, byte [ebx]` | **no** | Same: the destination is 32-bit and the source is 8-bit |
| `mov al, dword [ebx]` | **no** | Same: the destination is 8-bit and the source is 32-bit |

> **Fact-check (significant):** the original called the last two instructions **valid**, claiming the assembler would zero-extend (`mov eax, byte ptr [ebx]`) or truncate (`mov al, dword ptr [ebx]`). They are both rejected with an operand-size mismatch. The original's own rule ("size must match exactly, use `movzx`/`movsx`") already says so. Also, the reason it gave for `mov al, ebx` ("ambiguity between truncation and zero-extension") is not the real reason. The real reason is simply that `mov` requires matching sizes.

The correct forms:

```asm
movzx eax, byte [ebx]   ; load 1 byte and ZERO-extend into EAX
movsx eax, byte [ebx]   ; load 1 byte and SIGN-extend into EAX
mov   al,  [ebx]        ; load the lowest byte at that address into AL
mov   al,  bl           ; copy the low byte of EBX into AL
```

On the last two of the original examples: because x86 is little-endian, the byte at the **lowest address** of a doubleword is its **least significant byte**. So `mov al, [ebx]` on a `dd` variable already gives you the low byte of the value, which is the "truncated" result the original was looking for.

---

## Quick rules

1. At most **one memory operand** per instruction. Memory-to-memory moves need a register in between.
2. **The register's size decides how many bytes move.** `dd` data needs a 32-bit register. A 64-bit register reads or writes 8 bytes.
3. If no register shows the size (memory and an immediate), write `byte`, `word`, `dword` or `qword`.
4. Brackets mean "the memory at this address". No brackets means "the number itself". In NASM a bare label is the address.
5. An address is `[base + index*scale + displacement]`: scale is 1, 2, 4 or 8, the displacement is a signed constant, and registers cannot be subtracted.
6. x86 stores the **least significant byte first**. It is invisible in registers and visible in memory dumps.
7. Writing to a 32-bit register zeroes the upper half of the 64-bit register. Writing to a 16-bit or 8-bit one does not.
8. Use quotes around characters (`'A'`), and keep NASM labels in a consistent case.
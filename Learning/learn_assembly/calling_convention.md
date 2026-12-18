# CALLING CONVENTION (32-bit x86, "cdecl")
---
## table of content
- [CALLING CONVENTION (32-bit x86, "cdecl")](#calling-convention-32-bit-x86-cdecl)
  - [table of content](#table-of-content)
  - [1. What a calling convention is](#1-what-a-calling-convention-is)
  - [2. The stack frame](#2-the-stack-frame)
  - [3. Caller rules](#3-caller-rules)
    - [Before the call](#before-the-call)
    - [After the call](#after-the-call)
    - [In short](#in-short)
    - [Removing the parameters](#removing-the-parameters)
  - [4. Callee rules](#4-callee-rules)
    - [At the start (the prologue)](#at-the-start-the-prologue)
    - [At the end (the epilogue)](#at-the-end-the-epilogue)
    - [Why the order of the epilogue matters](#why-the-order-of-the-epilogue-matters)
    - [The complete example (MASM, as in the original)](#the-complete-example-masm-as-in-the-original)
    - [The same function in NASM (for your Linux setup)](#the-same-function-in-nasm-for-your-linux-setup)
    - [Why `mov esp, ebp` is better than `add esp, N`](#why-mov-esp-ebp-is-better-than-add-esp-n)
  - [5. A complete trace with numbers](#5-a-complete-trace-with-numbers)
  - [6. Other calling conventions](#6-other-calling-conventions)
  - [Quick rules](#quick-rules)
---
> **Scope note (added):** the original never says which calling convention it describes. It is the classic **32-bit x86 "cdecl"** convention: parameters on the stack, 32-bit registers (`EAX`, `EBP`, `ESP`), and a C-style `_myFunc` name. The 64-bit conventions you met in the registers notes (arguments in `RDI`, `RSI`... or `RCX`, `RDX`...) are different. A comparison table is at the end.

## 1. What a calling convention is

- A calling convention is a **protocol** for how to call a routine and how to return from it.
- Given the rules, a programmer does not need to read a subroutine's code to know how to pass it parameters.
- Compilers can follow the same rules, so hand-written assembly and high-level code can call each other.
- The rules come in two sets:
    1. Rules for the **caller** (the code that makes the call).
    2. Rules for the **callee** (the code of the subroutine being called).
- Mistakes in following the rules quickly cause fatal errors, because the stack is left in an inconsistent state. Typical symptoms: a crash at the `ret` (the CPU jumps to a wrong address), or values that are suddenly wrong after a call.

## 2. The stack frame

```text
                        +-----------------------+
                ^       |       Saved ESI       |   <---- ESP points here
                |       |-----------------------|
                |       |       Saved EDI       |
                |       |-----------------------|
          Stack grows   |    Local variable 3   |
          toward lower  |-----------------------|
          addresses     |    Local variable 2   |
                        |-----------------------|
                        |    Local variable 1   |   [ebp - 4]
   Higher addresses     |-----------------------|
          |             |       Saved EBP       |   <---- EBP points here   [ebp]
          |             |-----------------------|
          |             |     Return address    |   [ebp + 4]
          v             |-----------------------|
                        |       Parameter 1     |   [ebp + 8]
                        |-----------------------|
                        |       Parameter 2     |   [ebp + 12]
                        |-----------------------|
                        |       Parameter 3     |   [ebp + 16]
                        +-----------------------+
```

- Each cell is a 32-bit (4-byte) memory location, so neighbouring cells are 4 bytes apart.
- The first parameter is at `[ebp + 8]`: `[ebp]` holds the saved EBP (4 bytes) and `[ebp + 4]` holds the return address (4 bytes), so the first parameter starts 8 bytes up.
- When `ret` runs, it jumps to the return address stored on the stack.

> **Fact-check:** the original said "above the parameters on the stack (and below the base pointer), the call instruction placed the return address, thus leading to an extra 4 bytes of offset". "Above" and "below" are used in two different senses there (page position versus stack top), so it reads backwards. By **address**: the return address sits at `ebp + 4`, which is a **higher** address than the saved EBP (`ebp + 0`), and a **lower** address than the parameters (`ebp + 8` and up). The 8 in `[ebp + 8]` is the saved EBP (4) **plus** the return address (4), not just "an extra 4".

The parameters are the caller's. The return address, saved EBP, locals and saved registers are the callee's. That is why buffer overflows in locals walk up into the saved EBP and the return address.

---

## 3. Caller rules

To make a subroutine call, the caller does the following.

### Before the call

1. **Save caller-saved registers you still need.** The caller-saved registers are **EAX, ECX and EDX**. The subroutine may overwrite them. If you rely on their values afterwards, push them onto the stack first.
2. **Push the parameters in reverse order**, last parameter first. The stack grows down, so the first parameter ends up at the lowest address, which is why it is found at `[ebp + 8]`.
3. **Execute `call`.** It pushes the return address on top of the parameters and jumps to the subroutine.

 > **Fact-check:** the original's caller list repeated item 1 (saving EAX, ECX, EDX) **twice** word for word, and so it had **no rule about pushing the parameters**. The missing rule is item 2 above, which the later examples do follow. Pushing in reverse is historical: since the first parameter is always at a fixed place (`ebp + 8`), a function can receive a variable number of arguments, as `printf` does.

### After the call

1. The caller finds the **return value in EAX**. (Larger results: a 64-bit integer comes back in EDX:EAX, floating-point values in the FPU register ST0.)
2. **Remove the parameters from the stack.** This restores ESP to what it was before the parameters were pushed.
3. **Restore the caller-saved registers** by popping them (in the reverse order you pushed them). Any other register (EBX, ESI, EDI, EBP, ESP) is guaranteed to be unchanged.

### In short

1. **If I am the caller:** I save EAX, ECX and EDX only if I still need them, because the function is allowed to destroy them.
2. **If I am the callee:** I must save and restore EBX, ESI and EDI if I use them, because I am **not** allowed to change them.
3. **The goal:** after the call is completely finished (including removing the parameters), the **callee-saved** registers (EBX, ESI, EDI, EBP) and ESP look exactly as they did before. EAX holds the answer, and ECX and EDX may hold anything.

    > **Fact-check:** the original's third point said that after the call "the registers (except EAX) should look exactly like they did before the PUSH of the parameters". That is only true for the callee-saved ones. **ECX and EDX are allowed to change**, which is the whole meaning of "caller-saved". They only look the same if the caller restored them itself.

### Removing the parameters

- When you write `add(5, 10)` in C, the assembly is usually:

    ```asm
    push 10                 ; parameter 2 (pushed first)
    push 5                  ; parameter 1 (pushed last)
    call add_numbers
    add esp, 8              ; REMOVE the parameters: 2 pushes x 4 bytes = 8
    ```

- **Why `add esp, 8`?**

    1. Every `push` moves ESP down by 4 (for example 1000 to 996 to 992).
    2. After the call returns, ESP is still 8 bytes lower than before. If you do not move it back up, every call leaves 8 more bytes on the stack. In a loop this eats the stack until it overflows, and your next ESP-relative accesses (and the caller's own `ret`) are off by 8.
    3. Adding 8 to ESP moves the stack boundary back up.

    > **Fact-check:** the original said adding to ESP "deletes" the parameters. Nothing is erased. The old values stay in memory, below ESP, until later pushes overwrite them. This matches what you learned in the registers notes about `pop`.

- A call with three parameters:

    ```asm
    push dword [var]        ; push the LAST parameter first (parameter 3)
    push 216                ; parameter 2
    push eax                ; parameter 1 (pushed last)

    call _myFunc            ; (the leading underscore is the 32-bit Windows C naming style)

    add esp, 12             ; 3 parameters x 4 bytes = 12
    ; the result of _myFunc is now in EAX
    ```

    > **Fact-check (two small points):**
    > 1. In NASM, write `push dword [var]` (MASM accepts `push [var]` because it knows the size of `var`). This is the same "NASM does not remember types" rule as before.
    > 2. The `_myFunc` underscore is a 32-bit Windows (and old a.out) convention. On 32-bit Linux (ELF) the C function `myFunc` is just `myFunc`.

---

## 4. Callee rules

### At the start (the prologue)

1. **Save the old base pointer and set the new one:**
    ```asm
    push ebp            ; save the caller's EBP
    mov  ebp, esp       ; EBP = ESP: the fixed reference point of this call
    ```
    - EBP is the anchor for finding parameters and locals. After these two lines, EBP points at the saved EBP, so parameters are at positive offsets (`[ebp + 8]`, ...) and locals at negative offsets (`[ebp - 4]`, ...). Those offsets never change, even while ESP moves.
    - We save the old EBP so we can give it back, because the caller does not expect it to change.
2. **Allocate local variables** by moving ESP down. The stack grows downward, so subtract. For three 4-byte integers, `sub esp, 12`.
3. **Save the callee-saved registers the function will use** by pushing them. The callee-saved registers are **EBX, EDI and ESI**. (ESP and EBP are also preserved by the convention, but they do not need to be pushed in this step. EBP is saved in step 1, and ESP is restored by the epilogue.)

> **Fact-check (minor):** the original said that EBP holds "a copy of the stack pointer value from when the subroutine started executing". It is the value **after** the old EBP was pushed, so it points at the saved EBP. Also, saving the registers after `sub esp` (as here) is one convention. Compilers sometimes push them before the `sub`, in which case the locals sit lower, at `[ebp - 4 - (bytes of saved registers)]`.

### At the end (the epilogue)

1. **Put the return value in EAX.**
2. **Restore the callee-saved registers** you pushed, by popping them in the **reverse** order.
3. **Deallocate the locals** with `mov esp, ebp`.
4. **Restore the caller's base pointer** with `pop ebp`.
5. **Return** with `ret`, which pops the return address into EIP.

The prologue and epilogue are mirror images:

```text
Prologue                       Epilogue
push ebp                       (restore callee-saved registers)
mov  ebp, esp                  mov esp, ebp
sub  esp, N                    pop ebp
push edi / push esi            ret
```

> **Added detail:** `mov esp, ebp` followed by `pop ebp` is exactly the single instruction **`leave`**. You saw it in the AT&T listing. Compilers usually emit `leave` and then `ret`.

### Why the order of the epilogue matters

In this example the registers were pushed **after** the `sub`, so they sit *below* the locals. That means the registers must be popped **before** `mov esp, ebp`. If you ran `mov esp, ebp` first, ESP would jump past the saved registers and the pops would read the wrong data. (The alternative is to restore them with `mov edi, [ebp - 8]` style loads and skip the pops.)

### The complete example (MASM, as in the original)

```asm
.486
.MODEL FLAT
.CODE
PUBLIC _myFunc
_myFunc PROC
    ; Subroutine Prologue
    push ebp            ; save the old base pointer value
    mov ebp, esp        ; set the new base pointer value
    sub esp, 4          ; make room for one 4-byte local variable
    push edi            ; save the registers the function will modify
    push esi            ; this function uses EDI and ESI
    ; (EBX is not used, so it is not saved; EBP and ESP are handled separately)

    ; Subroutine Body
    mov eax, [ebp+8]    ; parameter 1 into EAX
    mov esi, [ebp+12]   ; parameter 2 into ESI
    mov edi, [ebp+16]   ; parameter 3 into EDI

    mov [ebp-4], edi    ; local = parameter 3
    add [ebp-4], esi    ; local = parameter 3 + parameter 2
    add eax, [ebp-4]    ; EAX = parameter 1 + local  (the final result)

    ; Subroutine Epilogue
    pop esi             ; recover register values (reverse order of the pushes)
    pop edi
    mov esp, ebp        ; deallocate the local variables
    pop ebp             ; restore the caller's base pointer
    ret
_myFunc ENDP
END
```

The function returns `parameter1 + parameter2 + parameter3`.

> **Added note:** this example uses ESI and EDI so that it has something to save. It could have used ECX and EDX instead, which are caller-saved and would not need any `push` or `pop`. That is what compilers prefer.

### The same function in NASM (for your Linux setup)

```asm
global myFunc

section .text
myFunc:
    push ebp
    mov  ebp, esp
    sub  esp, 4
    push edi
    push esi

    mov  eax, [ebp+8]
    mov  esi, [ebp+12]
    mov  edi, [ebp+16]
    mov  [ebp-4], edi
    add  [ebp-4], esi
    add  eax, [ebp-4]

    pop  esi
    pop  edi
    mov  esp, ebp
    pop  ebp
    ret
```

Test it from C (the 32-bit build needs 32-bit support installed, for example the `gcc-multilib` package on Ubuntu):

```c
#include <stdio.h>
int myFunc(int a, int b, int c);

int main(void) {
    printf("%d\n", myFunc(1, 2, 3));
    return 0;
}
```

```bash
nasm -f elf32 myfunc.asm -o myfunc.o
gcc -m32 test.c myfunc.o -o test
./test                  # prints 6
```

### Why `mov esp, ebp` is better than `add esp, N`

1. **EBP is your anchor.** It sits still at one address (996 in the original's example) for the whole function.
2. You may push 12 bytes, 16 bytes, or any number of times. ESP, the boundary of the stack, moves further and further away.
3. `mov esp, ebp` does no arithmetic and needs no count. It moves ESP exactly back to the anchor, so the cleanup is correct even if you forgot how many bytes you pushed.
4. The alternative, `add esp, 12`, only works if the number is exactly right, and it breaks silently when someone later adds a local variable.

---

## 5. A complete trace with numbers

The caller runs the three-parameter example with ESP = 1000 (decimal addresses, as in the original) and `eax` = 5, `var` = 7.

| Step | Instruction | ESP after | What was written |
|---|---|---|---|
| 1 | `push dword [var]` | 996 | parameter 3 (7) at 996 |
| 2 | `push 216` | 992 | parameter 2 (216) at 992 |
| 3 | `push eax` | 988 | parameter 1 (5) at 988 |
| 4 | `call _myFunc` | 984 | return address at 984 |
| 5 | `push ebp` | 980 | saved EBP at 980 |
| 6 | `mov ebp, esp` | 980 | EBP = 980 |
| 7 | `sub esp, 4` | 976 | local variable at `[ebp-4]` = 976 |
| 8 | `push edi` | 972 | saved EDI at 972 |
| 9 | `push esi` | 968 | saved ESI at 968 |

Inside the function, check the offsets against EBP = 980: `[ebp+4]` = 984 (return address), `[ebp+8]` = 988 (parameter 1), `[ebp+12]` = 992 (parameter 2), `[ebp+16]` = 996 (parameter 3), and `[ebp-4]` = 976 (the local). They match the diagram.

| Step | Instruction | ESP after | Effect |
|---|---|---|---|
| 10 | `pop esi` | 972 | ESI restored |
| 11 | `pop edi` | 976 | EDI restored |
| 12 | `mov esp, ebp` | 980 | locals discarded |
| 13 | `pop ebp` | 984 | EBP restored (caller's) |
| 14 | `ret` | 988 | return address popped into EIP |
| 15 | `add esp, 12` | 1000 | the caller removes the 3 parameters |

ESP is back to 1000, as it was before step 1.

---

## 6. Other calling conventions

| | 32-bit **cdecl** (these notes) | 64-bit System V (Linux) | 64-bit Windows |
|---|---|---|---|
| Arguments | all on the stack, pushed **right to left** | RDI, RSI, RDX, RCX, R8, R9, then the stack | RCX, RDX, R8, R9, then the stack |
| Who removes stack arguments | the **caller** (`add esp, N`) | the caller | the caller |
| Return value | EAX (EDX:EAX for 64-bit integers) | RAX | RAX |
| Caller-saved | EAX, ECX, EDX | RAX, RCX, RDX, RSI, RDI, R8-R11 | RAX, RCX, RDX, R8-R11 |
| Callee-saved | EBX, ESI, EDI, EBP | RBX, RBP, R12-R15 | RBX, RBP, RDI, RSI, R12-R15 |
| Extra | none | 128-byte "red zone" below RSP | 32 bytes of "shadow space" the caller reserves |
| Stack alignment at a `call` | 16 bytes on modern Linux, 4 on older systems | 16 bytes | 16 bytes |

Other 32-bit conventions you will meet when reverse engineering:

1. **stdcall** (the Windows API): same as cdecl, but the **callee** removes the parameters with `ret N` (for example `ret 12`). The caller must then **not** run `add esp, 12`, or the stack is off by 12.
2. **fastcall**: the first one or two parameters travel in registers (typically ECX and EDX).

Calling a function with the wrong convention is a classic source of crashes: the stack ends up shifted after the call, and the shift grows with every call.

> **Fact-check on the "variable arguments" reason:** it is because the caller knows how many arguments it pushed, and the callee often does not (`printf`). That is why cdecl lets the **caller** clean up, and why stdcall cannot be used for variadic functions.

---

## Quick rules

1. **Caller:** save EAX, ECX and EDX if you need them. Push the parameters **right to left**. `call`. Then `add esp, 4 x (number of parameters)`. Then restore the saved registers. The result is in EAX.
2. **Callee prologue:** `push ebp`, `mov ebp, esp`, `sub esp, (locals)`, push the callee-saved registers you will use (EBX, ESI, EDI).
3. **Callee epilogue:** result in EAX, pop the saved registers in reverse order, `mov esp, ebp`, `pop ebp`, `ret`. (`leave` replaces the `mov esp, ebp` and `pop ebp` pair.)
4. **Offsets from EBP:** `[ebp+4]` = return address, `[ebp+8]` = parameter 1, `[ebp+12]` = parameter 2. `[ebp-4]` = the first local.
5. **Preserved after a call:** EBX, ESI, EDI, EBP, ESP. **Not preserved:** EAX, ECX, EDX.
6. Every `push` needs a matching `pop` or `add esp`. Count them, or let `mov esp, ebp` do it.
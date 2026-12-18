# BINARY, HEX, DECIMAL AND ASCII
---
## table of content
- [BINARY, HEX, DECIMAL AND ASCII](#binary-hex-decimal-and-ascii)
  - [table of content](#table-of-content)
  - [1. Number systems: 0 to 15](#1-number-systems-0-to-15)
    - [Notation](#notation)
  - [2. Converting between systems](#2-converting-between-systems)
    - [Hex to decimal, through binary](#hex-to-decimal-through-binary)
    - [Shortcut: skip the binary (added)](#shortcut-skip-the-binary-added)
    - [Decimal to hex and binary (added)](#decimal-to-hex-and-binary-added)
    - [Sizes (added)](#sizes-added)
  - [3. Signed and unsigned values](#3-signed-and-unsigned-values)
    - [The two interpretations](#the-two-interpretations)
    - [Range of an N-bit number (added)](#range-of-an-n-bit-number-added)
    - [Method 1: place values with a negative MSB](#method-1-place-values-with-a-negative-msb)
    - [Method 2: two's complement](#method-2-twos-complement)
    - [Why does that work? (added)](#why-does-that-work-added)
    - [Sign extension (added)](#sign-extension-added)
    - [Signed and unsigned instructions](#signed-and-unsigned-instructions)
  - [4. ASCII characters and values](#4-ascii-characters-and-values)
    - [Anchor points](#anchor-points)
    - [The full table](#the-full-table)
    - [ASCII values are not numbers (added)](#ascii-values-are-not-numbers-added)
    - [The case bit (added)](#the-case-bit-added)
    - [Beyond 127 (added)](#beyond-127-added)
  - [Quick rules](#quick-rules)
---
## 1. Number systems: 0 to 15

| Decimal (base 10) | Binary (base 2) | Hexadecimal (base 16) |
|---|---|---|
| 00 | `0000b` | `0x00` / `00h` |
| 01 | `0001b` | `0x01` / `01h` |
| 02 | `0010b` | `0x02` / `02h` |
| 03 | `0011b` | `0x03` / `03h` |
| 04 | `0100b` | `0x04` / `04h` |
| 05 | `0101b` | `0x05` / `05h` |
| 06 | `0110b` | `0x06` / `06h` |
| 07 | `0111b` | `0x07` / `07h` |
| 08 | `1000b` | `0x08` / `08h` |
| 09 | `1001b` | `0x09` / `09h` |
| 10 | `1010b` | `0x0A` / `0Ah` |
| 11 | `1011b` | `0x0B` / `0Bh` |
| 12 | `1100b` | `0x0C` / `0Ch` |
| 13 | `1101b` | `0x0D` / `0Dh` |
| 14 | `1110b` | `0x0E` / `0Eh` |
| 15 | `1111b` | `0x0F` / `0Fh` |

All 16 rows are correct.

### Notation

1. **Hex:** the `0x` prefix (C, NASM, gdb) or the `h` suffix (MASM, NASM).
2. **Binary:** the `b` suffix (`1010b`), or the `0b` prefix (`0b1010`, accepted by NASM and by GCC in C).
3. **Decimal:** plain digits.

> **Fact-check (added detail):** the original wrote `0xFA / FAh`. In assembly, a hex number written with the `h` suffix **must start with a digit**, so `FAh` is read as a *name* and fails. The correct form is `0FAh`. That is why the table above shows `0Ah`, not `Ah`. The `0x` prefix does not have this issue.

---

## 2. Converting between systems

### Hex to decimal, through binary

- Each hex digit is exactly **4 bits** (a *nibble*), so you can convert one digit at a time.

1. **Example 1: `0xFA` (also written `0FAh`)**

    1. Separate the digits: `F` and `A`.
    2. Find the binary for each: `F` = `1111`, `A` = `1010`.
    3. Combine them: `1111 1010`.
    4. Add up the place values:

```text
bit position:   7    6    5    4    3    2    1    0
bit value:      1    1    1    1    1    0    1    0
place value:   128   64   32   16   8    4    2    1

128 + 64 + 32 + 16 + 8 + 0 + 2 + 0 = 250
```

2. **Example 2: `28h`**

    1. Separate: `2` and `8`.
    2. Binary: `2` = `0010`, `8` = `1000`.
    3. Combine: `0010 1000`.
    4. Add up: `0 + 0 + 32 + 0 + 8 + 0 + 0 + 0` = **40**.

### Shortcut: skip the binary (added)

Each hex digit is worth `digit x 16^position`. For two digits, that is `(left digit x 16) + right digit`:

```text
0xFA = (15 x 16) + 10 = 240 + 10 = 250
0x28 = ( 2 x 16) +  8 =  32 +  8 =  40
```

### Decimal to hex and binary (added)

Divide by 16 and keep the remainders. To convert `250`:

1. 250 / 16 = 15, remainder 10.
2. 15 is `F` and 10 is `A`, so `250` = `0xFA`.
3. Each hex digit becomes 4 bits: `F` = `1111`, `A` = `1010`, so `250` = `1111 1010`.

### Sizes (added)

| Unit | Bits | Hex digits | Unsigned range |
|---|---|---|---|
| nibble | 4 | 1 | 0 to 15 |
| byte | 8 | 2 | 0 to 255 |
| word | 16 | 4 | 0 to 65535 |
| doubleword | 32 | 8 | 0 to 4294967295 |
| quadword | 64 | 16 | 0 to 18446744073709551615 |

This is why one byte is always written with **two** hex digits (`0x0A`, not `0xA`), and why hex is used in debuggers and disassemblers: it lines up exactly with the bytes in memory.

---

## 3. Signed and unsigned values

### The two interpretations

1. **Unsigned:** all bits are the value. There are no negative numbers (zero and up). This is normal binary.
    - 4 bits: `0000` to `1111` = 0 to 15.
2. **Signed:** the same bits, but the leftmost bit, the **most significant bit (MSB)**, is the sign.
    - MSB = 0: the number is zero or positive. MSB = 1: the number is negative.
    - 4 bits: `0000` to `0111` = 0 to 7. And `1000` to `1111` = -8 to -1.

> **Fact-check (two clarifications):**
> 1. MSB = 0 means "zero or positive", not "positive". Zero has MSB = 0 too.
> 2. The original does not say that this signed system is **two's complement**. It is the representation every modern x86 CPU uses (other systems exist, such as sign-and-magnitude, but you will not meet them in x86 work).

**The important idea (added):** the CPU stores **only bits**. It does not know whether `1010 1100` is 172 or -84. *You* decide, through the instructions you choose (see the table below).

### Range of an N-bit number (added)

```text
unsigned:  0  to  2^N - 1
signed:   -2^(N-1)  to  2^(N-1) - 1
```

| Bits | Hex | Unsigned | Signed |
|---|---|---|---|
| `0000 0000` | `0x00` | 0 | 0 |
| `0000 0001` | `0x01` | 1 | 1 |
| `0111 1111` | `0x7F` | 127 | 127 (the largest signed byte) |
| `1000 0000` | `0x80` | 128 | -128 (the smallest signed byte) |
| `1010 1100` | `0xAC` | 172 | -84 |
| `1111 1110` | `0xFE` | 254 | -2 |
| `1111 1111` | `0xFF` | 255 | -1 |

You will see `0xFF`, `0xFFFF` and `0xFFFFFFFF` constantly in disassembly. They are all "-1" when read as signed.

### Method 1: place values with a negative MSB

Take `1010 1100` (8 bits). The MSB is 1, so the number is negative.

1. Treat every bit normally, **except the leftmost bit, whose place value is negative.**

```text
bit position:    7     6    5    4    3    2    1    0
bit value:       1     0    1    0    1    1    0    0
place value:  -128     0   32    0    8    4    0    0
```

2. Add the place values:

```text
-128 + 0 + 32 + 0 + 8 + 4 + 0 + 0 = -84
```

### Method 2: two's complement

To find the magnitude of a negative number: **invert all the bits, then add 1.**

Take `1010 1100`:

1. Invert all the bits: `1010 1100` becomes `0101 0011`.
2. Add 1:

```text
  0101 0011
+         1
-----------
  0101 0100
```

3. Read the result as a normal number: `0101 0100` = 64 + 16 + 4 = 84.
4. The original MSB was 1, so the answer is negative: **-84**.

The same method works in reverse to *make* a negative number: to write -84, take 84 (`0101 0100`), invert (`1010 1011`), add 1 (`1010 1100`).

### Why does that work? (added)

**Analogy.** A car odometer showing `00000`, when driven backwards, shows `99999`. In that world `99999` behaves like -1. An 8-bit register does the same thing, but with 256 positions: it wraps from `0` back to `255`, so `255` acts as -1.

1. In 8 bits, the negative of `x` is `256 - x`. (For `x` = 84: 256 - 84 = 172 = `1010 1100` ✓.)
2. `256 - x` can be written as `(255 - x) + 1`.
3. `255` is `1111 1111`, so `255 - x` just **flips every bit of x** (there is nothing to borrow). That is the "invert" step.
4. The `+ 1` is the "add 1" step.

**One edge case:** `1000 0000` (-128) has no positive partner in 8 bits (there is no +128). Inverting and adding 1 gives the same bits back. That is why the signed range has one more negative number than positive numbers, and why `abs(-128)` overflows in 8 bits.

### Sign extension (added)

To widen a signed number, copy the sign bit into the new upper bits. This is what `movsx` does:

```text
1010 1100  (-84 in 8 bits)
becomes
1111 1111 1111 1111 1111 1111 1010 1100  = 0xFFFFFFAC  (still -84 in 32 bits)
```

For an unsigned number, fill with zeros instead (`movzx`).

### Signed and unsigned instructions

The same bits need different instructions depending on how you read them.

| Operation | Signed | Unsigned |
|---|---|---|
| Multiply (one-operand form) | `IMUL` | `MUL` |
| Divide | `IDIV` | `DIV` |
| Jump if greater | `JG` | `JA` (above) |
| Jump if less | `JL` | `JB` (below) |
| Shift right | `SAR` (copies the sign bit in) | `SHR` (fills with 0) |
| Shift left | `SHL` (also called `SAL`) | `SHL` |

> **Fact-check (the shift row was misleading):** the original listed shift left as `SAL/SHL` for signed and `SHL` for unsigned, as if they differed. **`SAL` and `SHL` are the same instruction** (the same machine code), and a left shift is identical for signed and unsigned numbers. Only the **right** shift differs: `SAR` keeps the sign, and `SHR` shifts in zeros.
>
> Other additions:
> 1. `IMUL` also has two- and three-operand forms (`imul eax, ebx`). The lower half of the result is the same for signed and unsigned, so compilers use those forms for both.
> 2. The other signed comparison jumps are `JGE` and `JLE`. Their unsigned pairs are `JAE` and `JBE`.
> 3. Before `IDIV` you sign-extend with `CDQ`/`CQO` (or `cltd`/`cqto` in AT&T). Before `DIV` you zero `EDX`/`RDX`.

**The flags behind the jumps** (these connect to the RFLAGS notes):

| Jump | Condition (flags) | Reading |
|---|---|---|
| `JA` | CF = 0 and ZF = 0 | unsigned above |
| `JAE` | CF = 0 | unsigned above or equal |
| `JB` | CF = 1 | unsigned below |
| `JBE` | CF = 1 or ZF = 1 | unsigned below or equal |
| `JG` | ZF = 0 and SF = OF | signed greater |
| `JGE` | SF = OF | signed greater or equal |
| `JL` | SF != OF | signed less |
| `JLE` | ZF = 1 or SF != OF | signed less or equal |

**Same bits, different answer:**

```asm
mov al, 0xFF            ; the bits 1111 1111
cmp al, 1
ja  above               ; TAKEN:     unsigned 255 is above 1
jg  greater             ; NOT taken: signed -1 is less than 1
```

The `cmp` runs once and sets the flags. The jump you choose decides which flags are read, and so which meaning you get.

---

## 4. ASCII characters and values

ASCII assigns a number to each character. It has **128** characters, numbered **0 to 127**, so it fits in 7 bits (a byte holds one character, with the top bit unused).

### Anchor points

The values themselves are a convention, so you cannot derive them from scratch. But you can memorise three anchors and count from them:

| Anchor | Decimal | Hex |
|---|---|---|
| `0` | 48 | `0x30` |
| `A` | 65 | `0x41` |
| `a` | 97 | `0x61` |

From the anchors, count:

```text
C = 65 (A) + 2  = 67
z = 97 (a) + 25 = 122
7 = 48 (0) + 7  = 55
```

The gap between an uppercase letter and its lowercase partner is always exactly **32**:

```text
a - A = 97 - 65 = 32
b = 66 (B) + 32 = 98
```

### The full table

| Range (decimal) | Range (hex) | What it holds |
|---|---|---|
| 0 - 31 | `0x00` - `0x1F` | Control characters (non-printable) |
| 32 | `0x20` | Space |
| 33 - 47 | `0x21` - `0x2F` | Symbols: `! " # $ % & ' ( ) * + , - . /` |
| 48 - 57 | `0x30` - `0x39` | Digits `0` to `9` |
| 58 - 64 | `0x3A` - `0x40` | Symbols: `: ; < = > ? @` |
| 65 - 90 | `0x41` - `0x5A` | Uppercase letters `A` to `Z` |
| 91 - 96 | `0x5B` - `0x60` | Symbols: `[ \ ] ^ _` and the backtick |
| 97 - 122 | `0x61` - `0x7A` | Lowercase letters `a` to `z` |
| 123 - 126 | `0x7B` - `0x7E` | Symbols: `{ \| } ~` |
| 127 | `0x7F` | DEL (a control character) |

> **Fact-check:** the original list stopped at "65 - : Letters start here". I completed it: letters occupy 65 to 90 and 97 to 122, with symbols in between (91 to 96) and after (123 to 126), and 127 (DEL) is also a control character, not just 0 to 31.

**Common control characters:**

| Decimal | Hex | Name | Meaning |
|---|---|---|---|
| 0 | `0x00` | NUL | The null terminator. It ends every C string, and you see it constantly in assembly |
| 9 | `0x09` | TAB | Horizontal tab |
| 10 | `0x0A` | LF | Newline (line feed) |
| 13 | `0x0D` | CR | Carriage return |
| 27 | `0x1B` | ESC | Escape (used in terminal colour codes) |

> **Fact-check (added detail):** the original called the control characters "invisible non-printable instructions". They are non-printable *codes*, mostly used for text layout and terminal control. Also: Linux ends a line with a single LF (10), while Windows ends it with CR then LF (13, 10). When you write `db 'Hello', 10` in assembly you are adding the Linux-style newline.

### ASCII values are not numbers (added)

The character `'7'` has the value **55** (`0x37`), not 7. To convert a digit character to the number it represents, subtract the anchor:

```asm
sub al, 0x30            ; '7' (0x37) becomes 7
; or, for digits only:
and al, 0x0F            ; 0x37 & 0x0F = 7 (keeps the low nibble)
```

### The case bit (added)

`A` is `0x41` = `0100 0001`, and `a` is `0x61` = `0110 0001`. They differ in exactly **one bit** (the `0x20` bit, bit 5). The gap of 32 is that bit.

```asm
xor al, 0x20            ; flips the case:  'A' <-> 'a'   (only valid for letters)
or  al, 0x20            ; forces lowercase (for a letter)
and al, 0xDF            ; forces uppercase (for a letter); 0xDF = 1101 1111
```

This trick appears often in decompiled code that handles text.

### Beyond 127 (added)

ASCII ends at 127. Values 128 to 255 are **not** ASCII. What they mean depends on the encoding in use (Latin-1, Windows-1252, code page 437...). In UTF-8, the first 128 values are exactly ASCII, and larger characters use two to four bytes, each with the top bit set.

---

## Quick rules

1. One hex digit = 4 bits. One byte = two hex digits.
2. `0xFA` = (15 x 16) + 10 = 250. Convert hex digit by digit, or through binary.
3. In assembly, a hex number written with the `h` suffix must start with a digit (`0FAh`).
4. Unsigned reads all bits as the value. Signed (two's complement) makes the MSB negative: `1010 1100` = -128 + 32 + 8 + 4 = -84.
5. Negating a number: invert all the bits, then add 1.
6. The same bits mean different things. The instruction you pick (`JA` or `JG`, `MUL` or `IMUL`, `SHR` or `SAR`) is what decides.
7. `SAL` and `SHL` are the same instruction. Only the right shifts differ.
8. ASCII anchors: `0` = 48 (`0x30`), `A` = 65 (`0x41`), `a` = 97 (`0x61`). Upper and lower case differ by 32, which is one bit.
9. `'7'` is 55, not 7. NUL (0) ends a C string. LF (10) is the newline.
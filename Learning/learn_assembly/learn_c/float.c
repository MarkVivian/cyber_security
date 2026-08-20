#include <stdio.h>
#include <stdint.h>

int main(){
    // float = 4 bytes (32 bits) - lives in the low 32 bits of an XMM registers.
    // double = 8 bytes (64 bits) - lives in the low 64 bits of an XMM registers.
    /*
    * when you write "float add_floats(float a, float b) {return a + b;}" the compiler never touches RAX, RDI or any other general-purpose registers at all.
    * the arguments arrive directly in xmm0 and xmm1, and the addition is a single instruction:
    *   EG.
    *       movss DWORD PTR [rbp-4], xmm0   ; save the float (4 bytes) from xmm0 to the stack
    *       movss DWORD PTR [rbp-8], xmm1   
    *       movsss xmm0, DWORD PTR [rbp-4]  ; reload
    *       addss xmm0, DWORD PTR [rbp-8]   ; ADD scalar single - the entire addition, one instruction 
    *  
    *       ; the double version is identical but with the 's' (single) swapped for 'd' (double )
    *       movsd QWORD PTR [rbp-8], xxm0   ; 8 bytes this time 
    *       addsd xmm0, QWORD PTR [rbp-16]  ; Add scalar double 
    * 
    * ss = scalar single (float)
    * sd = scalar double 
    */

    // COVERTING BETWEEN INT AND FLOAT 
    /*
    * cvtsi2sd xmm0, DWORD PTR [rbp - 4]    ; Convert signed interger to scalar double.
    * cvttsd2si eax, xmm0                   ; convert (truncating) scalar double to signed interger.
    *
    *   TOP BYTE            | FLOAT RANGE IF INTERPRETED AS FLOAT
    * ----------------------|-----------------------------------------
    *       0x3F            |   0.5 to 1.0
    *       0x40            |   1.0 to 4.0
    *       0x41            |   4.0 to 16.0
    *       0x42            |   16.0 to 64.0
    *       0x43            |   100 to 200 range
    *       0x44            |   500 to 1000 range   
    *       0x7F80 0000     |   positive infinity - definitely a float field.
    *       0xFF80 0000     |   negative infinity - definetly a float field.
    * 
    * For 0x4048F5C3 : Top byte is 0x40 -> if it's a float, it's somehwere in the 1-4 range (decodes to 3.14)
    * 
    */
    return 0;
}
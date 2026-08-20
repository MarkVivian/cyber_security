#include <stdio.h>
#include <stdint.h>
#include <stddef.h>

int main(){
    // x and X : HEX - SAME INT VALUE, DIFFERENT TEXT REPRESENTATION.
    printf("\n \t === HEX INTERGERS === \n");
    uint8_t hex_number = 255;  // 255 decimal == 0xFF hex
    printf("representing 255 in hex\n");
    /* %x - 16-bit unsigned int, lowercase hex */
    printf("lowercase : %x\n", hex_number);  // ff
    printf("pad to 8 digits : %08x\n", hex_number);  // 000000ff 

    /* %x - 16-bit unsigned int, uppercase hex */
    printf("lowercase : %X\n", hex_number);  // ff
    printf("pad to 8 digits : %08X\n", hex_number);  // 000000ff 

    printf("the value %hhu is of hex padded by 16 0's %016X \n", hex_number, hex_number);
    

    // %p : POINTER ADDRESS (always 64-bit on 64-bit systems)
    printf("\n \t === POINTER ADDRESS ====\n");
    uint8_t sample = 203; 
    printf("pointer address of %hhu is %p \n ", sample, &sample);
    printf("pointer address of %hhu is %p \n ", sample, (void*)&sample);
    

    // %s : STRING (char* : WALKS BYTES FROM THAT ADDRESS UNTIL 0x00)
    printf("\n \t === STRING === \n ");

    char *greet = "mark vivian";     // bytes in .rodata: 68 65 6C 6F 00
    printf("%s everybody \n", greet);


    // %c : SINGLE CHARACTER BYTE (LOW BYTE OF ARGUMENT REGISTER)
    char letter = 'A';
    uint8_t letter_ascii = 65;
    uint8_t hex_value = 0x41;
    printf("the letter is %c \n the hex 0x41 represent %c \n the ascii 65 represents %c \n", letter, hex_value, letter_ascii);


    // %f : FLOAT OR DOUBLE (FLOAT IS PROMOTED TO DOUBLE BY PRINTF)
    printf("\n \t === FLOATING POINT ==== \n");

    float f32 = 3.14159f;
    double f64 = 3.141592653589793;

    printf("normal float with -7 significant digits : %f \n", f32);
    printf("normal double with 6 decimal places : %f \n", f64);
    printf(".N controls decimal places e.g. 2 decimal places %.2f \n", f64); /*3.14*/
    printf(" 9 decimal places : %.9f \n", f64);  /* 3.141592654*/
    printf("scientific notation : %e \n", f64); /* 3.141593e+00 */

    
    // 64-BIT INTERGERS
    printf("\n \t ====64-BIT INTERGERS ====");

    /* %ld / %lu  — Linux only (long = 8 bytes on Linux, 4 bytes on Windows) */
    long          ld_val = -9000000000L;
    unsigned long lu_val = 18446744073709551615UL;    /* UINT64_MAX */
 
    printf("%ld\n", ld_val);            /* -9000000000                (Linux 64-bit only) */
    printf("%lu\n", lu_val);            /* 18446744073709551615       (Linux 64-bit only) */
 
    /* %lld / %llu — SAFE on both Linux and Windows */
    long long          lld_val = -9000000000LL;
    unsigned long long llu_val = 18446744073709551615ULL;   /* UINT64_MAX */
 
    printf("%lld\n", lld_val);          /* -9000000000                */
    printf("%llu\n", llu_val);          /* 18446744073709551615       */
 
    /* same thing using explicit stdint.h types */
    int64_t  i64 = -9000000000LL;
    uint64_t u64 = 18000000000ULL;
    /* cast to (long long) so %lld works on both Linux and Windows */
    printf("%lld\n", (long long)i64);              /* -9000000000                */
    printf("%llu\n", (unsigned long long)u64);     /* 18000000000                */
 
 
    //   32-BIT INTEGERS
    printf("\n=== 32-BIT INTEGERS ===\n");
 
    /* %d — signed int */
    int d_min = -2147483648;            /* INT32_MIN — most negative 32-bit signed */
    int d_max =  2147483647;            /* INT32_MAX — most positive */
    printf("%d\n", d_min);              /* -2147483648                */
    printf("%d\n", d_max);              /*  2147483647                */
 
    /* %u — unsigned int */
    unsigned int u_val = 4294967295U;   /* UINT32_MAX */
    printf("%u\n", u_val);              /* 4294967295                 */
 
    /* stdint.h equivalents */
    int32_t  i32 = -100000;
    uint32_t u32 = 300000;
    printf("%d\n", i32);                /* -100000                    */
    printf("%u\n", u32);                /* 300000                     */
 
 
    //  16-BIT INTEGERS
    printf("\n=== 16-BIT INTEGERS ===\n");
  
    /* %hd — signed short */
    short hd_val = -32768;              /* INT16_MIN */
    printf("%hd\n", hd_val);            /* -32768                     */
    printf("%hd\n", (short)32767);      /*  32767    (INT16_MAX)      */
 
    /* %hu — unsigned short */
    unsigned short hu_val = 65535;      /* UINT16_MAX = max port number */
    printf("%hu\n", hu_val);            /* 65535                      */
 
    /* stdint.h equivalents */
    int16_t  i16 = -1000;
    uint16_t u16 = 60000;
    printf("%hd\n", i16);               /* -1000                      */
    printf("%hu\n", u16);               /* 60000                      */
 
 
    //   8-BIT INTEGERS
    printf("\n=== 8-BIT INTEGERS ===\n");
 
    /* %hhd — signed char */
    signed char hhd_val = -128;         /* INT8_MIN */
    printf("%hhd\n", hhd_val);          /* -128                       */
    printf("%hhd\n", (signed char)127); /*  127  (INT8_MAX)           */
 
    /* %hhu — unsigned char */
    unsigned char hhu_val = 255;        /* UINT8_MAX — also max brightness per RGB channel */
    printf("%hhu\n", hhu_val);          /* 255                        */
 
    /* stdint.h equivalents */
    int8_t  i8 = -100;
    uint8_t u8 = 200;
    printf("%hhd\n", i8);               /* -100                       */
    printf("%hhu\n", u8);               /* 200                        */
 
 
    //  SIZE AND OFFSET TYPES
    printf("\n=== SIZE AND OFFSET TYPES ===\n");
 
    /* %zu — size_t — result of sizeof() and array counts */
    printf("%zu\n", sizeof(char));      /* 1                          */
    printf("%zu\n", sizeof(int));       /* 4                          */
    printf("%zu\n", sizeof(long));      /* 8  (Linux) / 4  (Windows)  */
    printf("%zu\n", sizeof(long long)); /* 8  (both)                  */
    printf("%zu\n", sizeof(double));    /* 8                          */
    printf("%zu\n", sizeof(void*));     /* 8  (on 64-bit system)      */
 
    /* %td — ptrdiff_t — signed result of pointer subtraction */
    int arr[3] = {10, 20, 30};
    /* arr[2] is 2 elements past arr[0]. Each int = 4 bytes. So 8 bytes apart. */
    ptrdiff_t td_val = (char*)&arr[2] - (char*)&arr[0];
    printf("%td\n", td_val);            /* 8   (2 × sizeof(int) = 2 × 4)  */
 
 
    /* ═══════════════════════════════════════════════════════════════════════
     *  THE (char*) CAST — WHY IT EXISTS
     * ═══════════════════════════════════════════════════════════════════════
     *
     *  Pointer subtraction does NOT give bytes directly.
     *  It gives distance in units of sizeof(pointed-to type).
     *
     *  Example layout in memory (stack, addresses increasing rightward):
     *
     *  Addr:  1000 1001 1002 1003  1004 1005 1006 1007
     *  Data:  [  a = 10  (4 bytes)] [  b = 20  (4 bytes)]
     *          ^                     ^
     *          &a  type int*         &b  type int*
     *
     *  As int* arithmetic — unit = sizeof(int) = 4 bytes:
     *    (int*)&b - (int*)&a  =  (1004 - 1000) / 4  =  1    "1 int apart"
     *
     *  As char* arithmetic — unit = sizeof(char) = 1 byte:
     *    (char*)&b - (char*)&a  =  (1004 - 1000) / 1  =  4  "4 bytes apart"
     *
     *  The cast does NOT move the addresses — it changes the ruler's unit.
     *
     *  Analogy: two cities 400 km apart.
     *    measured in km        →  400   (char* — 1 byte per unit)
     *    measured in 4-km legs →  100   (int*  — 4 bytes per unit)
     *  The cities didn't move. The unit changed.
     * ═══════════════════════════════════════════════════════════════════════ */
    printf("\n=== (char*) CAST DEMONSTRATION ===\n");
 
    /* use an array so order is guaranteed (arr[0] < arr[1] in memory always) */
    int pair[2] = {10, 20};
 
    ptrdiff_t as_int_ptr  = (int* )&pair[1] - (int* )&pair[0]; /* distance in ints  */
    ptrdiff_t as_char_ptr = (char*)&pair[1] - (char*)&pair[0]; /* distance in bytes */
 
    printf("(int*)  distance: %td int  apart\n",  as_int_ptr);  /* 1 int apart  */
    printf("(char*) distance: %td bytes apart\n", as_char_ptr); /* 4 bytes apart */
    /* as_char_ptr == as_int_ptr * sizeof(int)  →  4 = 1 × 4  ✓ */
 
    /* same trick for any type */
    double dpair[2] = {1.0, 2.0};
    ptrdiff_t d_int_units  = (double*)&dpair[1] - (double*)&dpair[0]; /* 1 double apart */
    ptrdiff_t d_byte_units = (char*)  &dpair[1] - (char*)  &dpair[0]; /* 8 bytes apart  */
    printf("double: (double*) distance: %td double apart\n", d_int_units);  /* 1 */
    printf("double: (char*)   distance: %td bytes  apart\n", d_byte_units); /* 8 */
    /* 1 × sizeof(double) = 1 × 8 = 8  ✓ */
 
    return 0;
}
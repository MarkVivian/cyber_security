#include <stdio.h>
#include <stdint.h>

// Variables and memory allocations in C:
int main(){
    int age = 23; // size of 4 bytes
    // Signed range : -2,147,483,648 to 2,147,483,647
    // Unsigned range : 0 to 4,294,967,295
    printf("interger %d of size %d bytes on drive \n", age, sizeof(age));
    /*
    We are telling the compiler to reserve 4 continuous bytes of memory on the stack at a specific address, and write the value 5 into them.
    
    The stack is a chunk of RAM your os hands to your program.
    It has two special CPU registers pointing into it at all times:
        > RSP (stack pointer) - Points to the top of the stack.
        > RBP (base pointer) - Points to the base of the current stack frame.
        
    So when you enter main() and declare an int, the compiler does this behind the scenes:
        PUSH rbp ; save the old base pointer
        MOV rbp, rsp ; set the new base pointer to the current stack pointer
        SUB rsp, 16 ; reserve 16 bytes for local variables (including our int age)
            NB : the 16 bytes is just an example, the actual amount of space reserved is determined by the compiler by tallying up all the bytes every variable needs, rounding up to the nearest multiple of 16 for alignment purposes.
                EG.
                    int a ; // 4 bytes 
                    char b ; // 1 byte 
                    short c ; // 2 bytes
                    total = 7 bytes, but the compiler will round it up to 16 bytes to ensure proper alignment.
                    now the compiler knows 
            
            We need the buffer space because when function calls are made (e.g to printf), the return address and the function arguments are also pushed onto the stack at the current rsp position, so we need to make sure we have enough space so that the function calls don't overwrite our local variables.
        MOV DWORD PTR [rbp - 4], 5 ; write 5 into the 4-byte slot at rbp - 4 (where age is stored)
            EG.
                High Address 
                [rbp - 16] ; Reserved for other local variables
                <- rsp pointer starts here
                <- call pushes return address and arguments here
                Low address

    */
    
    short year = 2024; // size of 2 bytes
    // Signed range : -32,768 to 32,767
    // Unsigned range : 0 to 65,535
    printf("interger %d of size %d bytes on drive \n", year, sizeof(year));
    long population = 8000000000; // size of 8 bytes in linux and 4 bytes in windows.
    // Signed range : -9,223,372,036,854,775,808 to 9,223,372,036,854,775,807
    // Unsigned range : 0 to 18,446,744,073,709,551,615
    printf("interger %ld of size %d bytes on drive \n", population, sizeof(population));

    // For better practice use the stdint.h header which defines fixed-width integer types like int8_t, int16_t, int32_t, and int64_t, which guarantee the size of the integer regardless of the platform.
    // signed version.
    int8_t unsigned_char_similar = 120; // size of 1 byte = -128 to 127
    int16_t unsigned_short_similar = 30000; // size of 2 bytes = -32768 to 32767
    int32_t unsigned_int_similar = 2000000000U; // size of 4  = -2.15B to 2.15B
    int64_t unsigned_long_similar = 9000000000000000000; // size of 8 bytes = effectively infinite for any practical use.
    printf("interger %d of size %d bytes on drive \n", unsigned_char_similar, sizeof(unsigned_char_similar));
    printf("interger %d of size %d bytes on drive \n", unsigned_short_similar, sizeof(unsigned_short_similar));
    printf("interger %d of size %d bytes on drive \n",  unsigned_int_similar, sizeof(unsigned_int_similar));
    printf("interger %ld of size %d bytes on drive \n",  unsigned_long_similar, sizeof(unsigned_long_similar));

    // unsigned version.
    uint8_t char_similar = 120; // size of 1 byte = 0 to 255
    uint16_t short_similar = 30000; // size of 2 bytes = 0 to 65535
    uint32_t int_similar = 2000000000; // size of 4  = 0 to 4.3B
    uint64_t long_similar = 9000000000000000000; // size of 8 bytes = effectively infinite for any practical use.
    printf("interger %d of size %d bytes on drive \n", char_similar, sizeof(char_similar));
    printf("interger %d of size %d bytes on drive \n", short_similar, sizeof(short_similar));
    printf("interger %d of size %d bytes on drive \n", int_similar, sizeof(int_similar));
    printf("interger %ld of size %d bytes on drive \n", long_similar, sizeof(long_similar));

    float iq = 12.9; // size of 4 bytes.
    printf("interger %f of size %d bytes on drive \n", iq, sizeof(iq));
    printf("interger %.1f of size %d bytes on drive \n", iq, sizeof(iq)); // to print only 1 decimal place, we can use the format specifier %.1f.
    double pi = 3.14159; // size of 8 bytes 
    printf("interger %f of size %d bytes on drive \n", pi, sizeof(pi));
    char grade = 'A'; // size of 1 byte 
    // signed range : -128 to 127
    // unsigned range : 0 to 255
    // the compiler writes Ox58 (the ASCII code for 'A') into the 1 byte of memory reserved for grade.
    printf("interger %c of size %d bytes on drive \n", grade, sizeof(grade));
    char name[] = "mark"; // size of 5 bytes 
    /*
    a string is just an array of char elements.
    to let the comp know the end of the string, C uses a special hidden character called the Null Terminator \0
    Thus a string will ways take up 1 more byte than the number of visible characters it contains.
    */
    printf("interger %s of size %d bytes on drive \n", name, sizeof(name));

    printf("your name is %s \n and you are of age %d \n and the value of pi is %f", name, age, pi);    
    return 0;
}
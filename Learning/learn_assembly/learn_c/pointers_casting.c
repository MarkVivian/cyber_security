#include <stdio.h>
#include <stdint.h>

int main(){
    // CASTING . 
    uint8_t sample = 'A'; 
    // casting allows the user to store the data from one data type to another both from big to small or vise versa
    uint32_t values = (uint32_t)sample; 
    // you don't need to explicitly cast , it just shows intent... you can do 
    // uint32_t values = sample;
    // its very useful for situations where the function requires a specific type .
    // randomfunction (int age) {} --> randomfunction((int32_t)sample)
    printf("the character %c the value sample %hhu is at address %p \n", sample, sample, (uint8_t*)&sample);
    printf("the value is %u \n", values);
    /*
    * int sample = 42; 
    * int16_t smaller = sample;
    *   OR 
    * int16_t smaller = (int16_t)sample;
    * 
    * also casting is useful when you want a copy of the info in signed or unsigned state..
    * uint16_t unsigned_smaller = (uint16_t)sample
    * 
    * NB : IT CREATES A COPY OF THE DATA MEANING WE NOW HAVE THE ORIGINAL AND THE NEW DATA WITH THE NEW DATA TYPE AND STORED IN A DIFFERENT SIZE IN MEMORY.
    */

    
    // POINTER AND ASTERISKS (& and *)
    int8_t age = 23;
    printf("the age value %hhu is stored in %p \n ", age, &age);
    printf("size of char is %zu \n", sizeof(char *));
    printf("size of int16_t is %zu \n", sizeof(uint16_t *));
    printf("size of int32_t is %zu \n", sizeof(uint32_t *));
    printf("size of int64_t is %zu \n", sizeof(int64_t *));
    printf("size of double is %zu \n", sizeof(double *));
    int8_t *age_pointer = &age;

    printf("the age value %hhu is stored in %p \n", age, age_pointer);
    char *name = "mark vivian";
    printf("the name is %s \n", name);
    
    uint16_t combiner = 60000; 
    printf("the hex of combiner is %X \n", combiner);
    uint8_t *each_combiner = (uint8_t *)&combiner;
    for (uint8_t i = 0; i < 17; i++)
    {
        uint8_t *pos = (each_combiner + i);
        // *pos == each_combiner[i] --> the output of both is similar just different ways of representing it.
        // * NB : In C, the [i] is similar to (mem_ponter + i) as stated above 
        // *p is similar to (p + 0) and *p[0]
        printf("the position is %hhu at address is %p is value %hhu another thing : %hhu and the hex %x \n ", i, pos, *pos, each_combiner[i], *pos);
    }
    
    /*
    * answers the question where in memory is the data located
    * first the size of pointers in 64 bit systems are 8 bytes
    * Understanding casting:
    *   EG.
    *       int8_t man = 12345;
    *       int16_t mansm = (int16_t)man;
    * 
    *   i. If you wanted to change the size of the container holding the data. 
    *       EG.
    *           in this case the container of man is increased from 1 byte to 2 bytes with this method. 
    * 
    * understanding pointers:
    *   EG.
    *       int8_t *pointer_man = &man;
    * 
    *   i. the & changes the variable from showing the data to showing the address of the word instead.
    *       EG.
    *           printf("the data in man is %hhd but the address of that data in memory is %p", man, &man);
    *   
    *   ii. the pointer holds the address data and the type of the pointer most likely should be similar to the data being addressed:
    *       the type of the pointer "pointer_man" is similar to "man".
    *       
    *   iii. the pointer can be changed either through:
    *       > changing the value in the address (in this case changing the value of "man") 
    *           *pointer_man = 1234;
    *
    *       > changing the address which the pointer is pointing to: (in this case "pointer_man" now holds the address of "another")
    *           int8_t another = 123;
    *           pointer_man = &another; 
    *
    *   iv. Pointer type casting / pointer reinterpretation.
    *       EG.
    *           int32_t changer = 1243433432;
    *           int32_t *po    = &changer;
    *           int16_t *poch  = (int16_t *)&changer;   // valid
    *           int16_t *also  = (int16_t *)po;          // also valid — same result
    *               
    *       NB :: YOU CAN'T DO : (int16_t *)*po; the pointer type casting will be on the actual data (like *po will be replaced with the actual data in the address)
    * 
    *       > Usages:
    *           * walk through a value byte by byte 
    *            1 — Walk through a value byte by byte (what you were trying to do)
    *            uint32_t x = 0xDEADBEEF;
    *            uint8_t *bytes = (uint8_t *)&x;
    *            bytes[0] = 0xEF, bytes[1] = 0xBE, bytes[2] = 0xAD, bytes[3] = 0xDE (little-endian)

    *            2 — Network/file protocol: raw byte buffer arrives, cast to a known struct
    *            uint8_t raw_packet[8] = { ... };          // came in over the wire
    *            struct Header *h = (struct Header *)raw_packet;  // overlay the struct on top
    *            now h->version reads the first byte as a field — Module 10 material

    *            3 — Inspect a float's raw bit pattern (float punning, covered in Module 4)
    *            float f = 3.14f;
    *            uint32_t *bits = (uint32_t *)&f;
    *            printf("0x%08X\n", *bits);   // prints IEEE 754 bit layout of 3.14
    * 
    *
    * How data is being stored in the addresses:
    *   EG.
    *       uint16_t champion = 60000; Hex value : EA60   
    *          
    *           > Since its uint16_t, it takes up 2 bytes in memory.
    *           > in most CPU they implement little endian.
    *               * The lowest byte is stored in the lowest address instead of vise versa.

    *           > so in two addresses the hex value will be stored backwards:
    *               mem 0 : 60      --> mem 0 is the lowest address 
    *               mem 1 : EA      --> 60 is the lowest byte  
    * 
    * Lets take this as the code:      
    *   EG.
    *       {
    *            uint8_t *pos = (each_combiner + i);
    *            pos == each_combiner[i] --> the output of both is similar just different ways of representing it.
    *            printf("the position is %hhu at address is %p is value %hhu another thing : %hhu and the hex %x \n ", i, pos, *pos, each_combiner[i], *pos);
    *       } 
    * 
    *       > Output:
    *           the position is 0 at address is 0000002F03DFF8A4 is value 96 another thing : 96 and the hex 60 
    *           the position is 1 at address is 0000002F03DFF8A5 is value 234 another thing : 234 and the hex ea 
    *           the position is 2 at address is 0000002F03DFF8A6 is value 23 another thing : 23 and the hex 17 
    *           the position is 3 at address is 0000002F03DFF8A7 is value 65 another thing : 65 and the hex 41 
    *           the position is 4 at address is 0000002F03DFF8A8 is value 168 another thing : 168 and the hex a8 
    * 
    *       > To get back the values:
    *           = 96 * 256^0 + 234 * 256^1 = 6000  --> We are using the first 2 bytes because the data is stored in a 2 byte variable.
    * 
    * 
    * TELL HEX : text vs numbers.
    *   > reverse engineering use real heuristics:
    *       1. The printable ASCII range 
    *           - Characters people actually type sit in a narrow band: 0x20 to 0x7E (32 to 126 decimal - space through ~).
    *               EG.
    *                   0xEA (234) is outside the printable range thus is most likely a number.
    *
    *       2. The classic hexdump layout:
    *           - Every hex-editor and xxd/hexdump tool shows hex bytes newxt to an ASCII attempt, side by side, replacing anything unprintable with a dot:
    *               EG.
    *                   offset      Hex bytes                       ASCII
    *                   00000000     48 65 6c 6c 6f 20 77 6f     Hello wo 
    *                   00000008     72 6c 64 00 60 ea 00 00     rld.'...
    * 
    *       3. context from the code, not the bytes.
    *           - This is the strongest signal and what real disassemblers (IDA, Ghidra) actually rely on. If you see an address loaded with lea rdi, [.LC0] and then passed straight into a call printf where the format string says %s, the tool infers "this must be a string" — not from the bytes themselves, but from how the program treats them. The same raw bytes passed to %d instead would mean the disassembler treats it as a number. Context wins over pattern-matching every time. 
    */

    
    return 0;
}
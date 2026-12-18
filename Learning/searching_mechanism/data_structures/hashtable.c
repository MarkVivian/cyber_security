#include <stdio.h>

struct Computer {
    char brand[30];
    int ram;
    int storage;
    float processor_speed;
};

int main(){
   struct Computer my_computer = {"HP", 4, 128, 2.86};
   struct Computer *computer_pointer = &my_computer; 
   printf("pointer version: %s\n", (*computer_pointer).brand);
   printf("pointer version: %d\n", (*computer_pointer).storage);
   computer_pointer->processor_speed = 3.5f;
   (*computer_pointer).ram = 32;

   printf("%s\n", my_computer.brand);
   printf("%d\n", my_computer.ram);
   printf("%d\n", my_computer.storage);
   printf("%f\n", my_computer.processor_speed);

   return 0; 
}
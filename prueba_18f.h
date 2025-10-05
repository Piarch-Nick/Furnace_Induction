#include <18F4550.h>
#device ADC=10

#FUSES NOWDT                    //No Watch Dog Timer

#use delay(crystal=20000000)
#use STANDARD_IO( B,D,A,C)
#define led   PIN_D1



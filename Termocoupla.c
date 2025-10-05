#include <Termocoupla.h>



#include <Max6675.c>
#include <stdio.h>
//// configuraciones ////
#fuses nowdt    //desactiva perro guardian. es un temporizador que reinicia el microcontrolador si detecta que el programa se ha quedado atascado en un bucle infinito
#fuses hs         // para configurar el pic a frecuencias de clk mas de 8M Hz. 
#fuses noprotect  //permite que el código almacenado en el microcontrolador pueda ser leído por dispositivos externos, lo cual puede ser útil durante el desarrollo y la depuración, pero no es recomendable para productos finales donde se desea proteger la propiedad intelectual.
//#fuses nomclr     //El fusible NOMCLR desactiva la función de Master Clear (MCLR) del microcontrolador. Cuando NOMCLR está activado, el pin MCLR se convierte en una entrada digital normal en lugar de ser utilizado para reiniciar el microcontrolador1. Esto puede ser útil si necesitas más pines de entrada/salida y no necesitas la función de reinicio externo.
//#fuses novregen   // se utiliza para desactivar la función de Voltage Regulator Enable (VREGEN) en algunos microcontroladores PIC. Esta función controla el regulador de voltaje interno del microcontrolador.. Al usar #FUSES NOVREGEN, se desactiva esta función, lo que puede ser útil en situaciones donde se utiliza una fuente de alimentación externa regulada o cuando se desea reducir el consumo de energía
//////////////////////////

// Manejo de Puertos //
#use STANDARD_IO( B,D,A,C)
/////////////////////////
//#pin_select U1TX = PIN_C6     ////// obligatorio colocar esto para que INT_RDA FUNCIONE!!!??!!
//#pin_select U1RX = PIN_C7 
#use rs232(baud=9600,parity=N,xmit=PIN_C6,rcv=PIN_C7,bits=8,stream=PORT1)

float temp;


void main() 
{ 
   
   char msg[32]; 
   char msg2[32];
   delay_ms(50);      //allow oscillator to stabilise 
   while(1){ 
      delay_ms(1);
    //  msg = "344";
      //temp = do_everything();
      sprintf(msg,"%3.2f%cC\r\n",do_everything(),0xB0); 
      sprintf(msg2,"%3.2f%c spi\r\n",spi(),0xB0); 
     // sprintf(msg,"I%3.2fFI%3.2fFI%3.2fF",do_everything(),do_everything(),do_everything()); 
      //printf("%s \r\n",msg); 
      //sprintf(msg,"I%3.2fFI%3.2fFI%3.2fF",do_everything()); 
      printf("%s",msg); 
      printf("%s",msg2); 
      output_high(pin_d1);
      delay_ms(500);
      output_low(pin_d1);
      delay_ms(500);
   } 
} 
// while(1){ 
  //    delay_ms(1000); 
      //sprintf(msg,"%3.2f%cC\r\n",do_everything(),0xB0); 
      



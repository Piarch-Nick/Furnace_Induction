#include <HALF BRIDGE INVERTER.h>
#fuses nowdt    //desactiva perro guardian. es un temporizador que reinicia el microcontrolador si detecta que el programa se ha quedado atascado en un bucle infinito
#fuses hs         // para configurar el pic a frecuencias de clk mas de 8M Hz. 
#fuses noprotect  //permite que el código almacenado en el microcontrolador pueda ser leído por dispositivos externos, lo cual puede ser útil durante el desarrollo y la depuración, pero no es recomendable para productos finales donde se desea proteger la propiedad intelectual.
#fuses noput
#fuses nolvp
//#fuses nomclr     //El fusible NOMCLR desactiva la función de Master Clear (MCLR) del microcontrolador. Cuando NOMCLR está activado, el pin MCLR se convierte en una entrada digital normal en lugar de ser utilizado para reiniciar el microcontrolador1. Esto puede ser útil si necesitas más pines de entrada/salida y no necesitas la función de reinicio externo.
//#fuses novregen   // se utiliza para desactivar la función de Voltage Regulator Enable (VREGEN) en algunos microcontroladores PIC. Esta función controla el regulador de voltaje interno del microcontrolador.. Al usar #FUSES NOVREGEN, se desactiva esta función, lo que puede ser útil en situaciones donde se utiliza una fuente de alimentación externa regulada o cuando se desea reducir el consumo de energía

#use STANDARD_IO( C )
#use STANDARD_IO( B )

#pin_select U1TX = PIN_C6     ////// obligatorio colocar esto para que INT_RDA FUNCIONE!!!??!!
#pin_select U1RX = PIN_C7    
#use rs232(baud=9600,parity=N,xmit=PIN_C6,rcv=PIN_C7,bits=8,stream=PORT1)



/////////////Nombres de pines/////////////////////////////////////
/////////////////////////////////////////////////////////////////
#define modo_manual                          PIN_B2
#define mosfet_high_igbt_low                PIN_C0    //SALIDA
#define mosfet_low_igbt_low                 PIN_C4    //SALIDA
#define mosfet_low_igbt_high                  PIN_B5    //SALIDA
#define mosfet_high_igbt_high                 PIN_B4    //SALIDA
#define Led_sobrecorriente                   PIN_C1    //SALIDA
#define Led_modo_stambay                     PIN_C2    //SALIDA
#define Led_modo_metal                       PIN_C3    //SALIDA
#define interrupcion_sobrecorriente          PIN_B0    //ENTRADA
#define feedback_igbt                        PIN_B1    //ENTRADA
////////////////////////////////////////////////////////////////////

#define duty_max 7  // duty cuando detecta metal
#define duty_min 4   // duty para los auto_set
/////////Declaracion de Variables Globales////////////////////////
////////////////////////////////////////////////////////////////////

/////////////////////////////////////////////////////////
// con ferrita flyback con secundario = 19.7 KHz
// con ferrita flyback sin secundario = 14.0 KHz

// con ferrita toroidal sin secundario = 

////////////////////////////////////
//int16 duty_cycle = 4;
//int1 enganche = 1;

int1 hora_auto_set = 0;
int flag1=0;
int16 T; // periodo en us
float periodo =0;
float frecuencia = 0;
//int time=29;
int T_ON = 5;
//int1 flag_int = 0;
char buffer_rx;
////////////////////////////////////////////////////////////////



///////////////Prototipo de Funciones/////// ////////////////////
////////////////////////////////////////////////////////////////
Void Enganchado(); 
void auto_set();
//////////////////////////////////////////////////////////////


#INT_IOC                   //entra por flanco de bajada del pin B1 (feedback_igbt)
void  IOC_isr(void) 
{
     if(input(interrupcion_sobrecorriente)==0)
     {                                                                               // con un 1, el mosfet_high se apaga
                                                                                     // con un 0, el mosfet_high se enciende
                                                                                     // con un 1, el mosfet_low se enciende
                                                                                     // con un 0, el mosfet_low se apaga
         output_bit(mosfet_high_igbt_high ,1);  // mosfet_high = apagado
         output_bit(mosfet_low_igbt_high ,1);   // mosfet_low = encendido
         output_bit(mosfet_high_igbt_low ,0);   // mosfet_high = encendido
         output_bit(mosfet_low_igbt_low ,0);    // mosfet_low = apagado                                                                               
                          
        while(1)
        {
            output_bit(led_sobrecorriente,1);  // led alarma
            output_bit(Led_modo_stambay,0);  // led alarma
            output_bit(Led_modo_metal,0);  // led alarma
          //  delay_ms(100);
        }
     }
     
   
   
      if (input(feedback_igbt)==0)
      {
         if(flag1==0)
         {
            flag1=1;            //primer flanco de bajada
            set_timer1(0);
         }
         else if(flag1==1) 
         {
            flag1=2;                //segundo flanco de bajada
            T = get_timer1();
         }
       //  else if(flag1==2) //segundo flanco subida
      //   {
       //     flag1=0;
       //     T = get_timer0();
       //  }
      }
   

}

   #INT_RDA
void  RDA_isr(void) 
{

         buffer_rx = getch(PORT1);   // espera haata que halla un caracter disponible y guarda en el buffer
         
 if (buffer_rx == 'b') // bajar frecuencia de conmutacion
 {
      if (T_ON >25)
      {T_ON = 25;}
      else if (T_ON < 25)
      {T_ON++;}
 }
 
 else if (buffer_rx == 's')  // subir frecuencia de conmutacion
 {
      if (T_ON <= 3)
      {T_ON = 3;}
      else if (T_ON > 3)
      {T_ON--;}
 }
 else buffer_rx = '\0';
  
}
  




 #INT_TIMER0
void  TIMER0_isr(void)  //entra cada 0.838 s
{
     //  auto_set();   // la bobina tiene que estar al aire (permeabiidad del vacio)
       hora_auto_set = 1;
       set_timer0(0);

}

  


void main()
{
output_bit(led_sobrecorriente,0);  // led alarma
output_bit(Led_modo_stambay,0);
output_bit(Led_modo_metal,0);

output_bit(mosfet_high_igbt_high ,1);  // mosfet_high = apagado
output_bit(mosfet_low_igbt_high ,1);   // mosfet_low = encendido
output_bit(mosfet_high_igbt_low ,0);   // mosfet_high = encendido
output_bit(mosfet_low_igbt_low ,0);    // mosfet_low = apagado
    
    
enable_interrupts(INT_IOC_B0_H2L);
//disable_interrupts(INT_IOC_B1_H2L);
enable_interrupts(GLOBAL);
enable_interrupts(INT_RDA);
enable_interrupts(GLOBAL);
enable_interrupts(INT_TIMER0);    // para calcular parametros 
enable_interrupts(GLOBAL);
   
   setup_timer_0(T0_INTERNAL | T0_DIV_64 | T0_16_BIT);  //muestrea cada 0.838 s
   set_timer0(0);
   setup_timer_1(T1_INTERNAL | T1_DIV_BY_1 ); // Cada tic de 0.2us. 
   set_timer1(0); 
   
  // auto_set();   // la bobina tiene que estar al aire (permeabiidad del vacio)


   while(TRUE)
   {
         OUTPUT_BIT(Led_modo_stambay,1);
         OUTPUT_BIT(Led_modo_metal,0);
         delay_ms(10);
         
         
         
         if (hora_auto_set == 1)
         { 
               delay_ms(1);
               auto_set();   // la bobina tiene que estar al aire (permeabiidad del vacio)
               hora_auto_set = 0;
               delay_us(300);  
         }
   
         
         
         
         
        
         
     
         if(input(modo_manual)==1)
         {
  //         enganche = 1;
           Enganchado();
         }
     }
}
         
  


Void Enganchado()       // si se ha enganchado (encontro un level bajo en feedback) entra aqui.
{

         OUTPUT_BIT(Led_modo_stambay,0);
         OUTPUT_BIT(Led_modo_metal,1);
        
         
         // con un 1, el mosfet_high se apaga
         
         // con un 1, el mosfet_low se enciende
         
         
         /*
         /////arranque sueve///////
         for(int k=0 ; k<7 ; k++)
         {
               for(int16 f=0 ; f<5000 ; f++)
               {
                                                       //tiempo muerto
                  output_bit(gate_high,1); // mosfet_high = apagado 
                  output_bit(gate_low,0);  //mosfet_low = apagado
                  delay_us(1);
                  
                                               // lanzamos pulso
                                               
                  output_bit(gate_high,0); // mosfet_high = encendido 
                  output_bit(gate_low,0);  //mosfet_low = apagado
                  delay_us(k);
                  
                                                      //tiempo muerto
                  output_bit(gate_high,1); // mosfet_high = apagado 
                  output_bit(gate_low,0);  //mosfet_low = apagado
                  delay_us(1);
                  
                                                       //apagamos
                  output_bit(gate_high,1); // mosfet_high = apagadp
                  output_bit(gate_low,1);  // mosfet_low = encendido
                  delay_us(time);//33
               }
         }
        */
         
         /*
         disable_interrupts(INT_TIMER0);
         output_bit(gate_1,1);
         delay_us(duty_min);               // se le da un pulso de 4us
         output_bit(gate_1,0);
         delay_us(32);               // suponiendo f=25.7kHz,. esperamos al segundo ciclo
         enable_interrupts(INT_IOC_B1_H2L);
         enable_interrupts(GLOBAL);
         while(flanco_subida==0)
         {}
         /// ocurrio primer flanco de subida
         delay_us(5);
         while(flanco_subida==1)
         {}
         /// ocurrio segundo flanco de subida
         printf("El Periodo es: %Lu us \r\n",T);
         enable_interrupts(INT_TIMER0);
         set_timer0(0);
         disable_interrupts(INT_IOC_B1_H2L);
         enable_interrupts(GLOBAL);
         flanco_subida=0;
     */
      
    //  delay_ms(5);
      while(input(modo_manual)==1)  // mantente aqui mientras se este enganchando, cuando deje de engarchar se sale.
      {
                  // con un 1, el mosfet_high se apaga
                  // con un 1, el mosfet_low se enciende
         
         
         
                  
                                                                                                               
                                                                                     // con un 1, el mosfet_high se apaga
                                                                                     // con un 0, el mosfet_high se enciende
                                                                                     // con un 1, el mosfet_low se enciende
                                                                                     // con un 0, el mosfet_low se apaga
                                                                                     
               ///////////////////tiempo muerto pequeno (mosfez_high)/////////////////////////                                          
                  output_bit(mosfet_high_igbt_high ,1);  // mosfet_high = apagado
                  output_bit(mosfet_low_igbt_high ,0);   // mosfet_low = apagado
                 // output_bit(mosfet_high_igbt_low ,1);   // mosfet_high = apagado
                 // output_bit(mosfet_low_igbt_low ,1);    // mosfet_low = encendido
                  // delay_us(1);
                 // if(1==2)
                 // {;}                                                                              
                  ////////////////////////////////////////////////////////////////                          

                 
                                                       //apagamos igbt_high
                  output_bit(mosfet_high_igbt_high ,1);  // mosfet_high = apagado
                  output_bit(mosfet_low_igbt_high ,1);   // mosfet_low = encendido
                  //output_bit(mosfet_high_igbt_low ,1);   // mosfet_high = apagado
                 // output_bit(mosfet_low_igbt_low ,1);    // mosfet_low = encendido
                  
                  
                /////////////////////tiempo muerto grande (igbts)////////////////////////
                //  delay_us(1);  
                ///////////////////////////////////////////////////////////////////////////
                
                                                                                     // con un 1, el mosfet_high se apaga
                                                                                     // con un 0, el mosfet_high se enciende
                                                                                     // con un 1, el mosfet_low se enciende
                                                                                     // con un 0, el mosfet_low se apaga
                  
                  ///////////////////tiempo muerto pequeno (mosfez_low)/////////////////////////
                  //output_bit(mosfet_high_igbt_high ,1);  // mosfet_high = apagado
                  ///output_bit(mosfet_low_igbt_high ,1);   // mosfet_low = encendido
                  output_bit(mosfet_high_igbt_low ,1);   // mosfet_high = apagado
                  output_bit(mosfet_low_igbt_low ,0);    // mosfet_low = apagado
                  // delay_us(1);
                  //if(1==2)
                 // {;}                                                                              
                  ////////////////////////////////////////////////////////////////    
                  
                  
                                                             //encendemos igbt_low
                  //output_bit(mosfet_high_igbt_high ,1);  // mosfet_high = apagado
                 // output_bit(mosfet_low_igbt_high ,1);   // mosfet_low = encendido
                  output_bit(mosfet_high_igbt_low ,0);   // mosfet_high = encendido
                  output_bit(mosfet_low_igbt_low ,0);    // mosfet_low = apagado 
                  delay_us(T_ON);
                 
                 // delay_us(T_ON-1);
                 //output_bit(mosfet_low_igbt_high ,0);   // mosfet_low = apagado
                 //output_bit(mosfet_high_igbt_high ,0);  // mosfet_high = encendido
                 //delay_us(1);
                                                                                     
                                                                                     // con un 1, el mosfet_high se apaga
                                                                                     // con un 0, el mosfet_high se enciende
                                                                                     // con un 1, el mosfet_low se enciende
                                                                                     // con un 0, el mosfet_low se apaga
       
                     
               ///////////////////tiempo muerto pequeno (mosfez_low)/////////////////////////                                          
                 // output_bit(mosfet_high_igbt_high ,1);  // mosfet_high = apagado
                 // output_bit(mosfet_low_igbt_high ,1);   // mosfet_low = encendido
                  output_bit(mosfet_high_igbt_low ,1);   // mosfet_high = apagado
                  output_bit(mosfet_low_igbt_low ,0);    // mosfet_low = apagado
                  // delay_us(1);
                 // if(1==2)
                 // {;}                                                                              
                  ////////////////////////////////////////////////////////////////                          
                 
                                                       //apagamos igbt_low
                  //output_bit(mosfet_high_igbt_high ,1);  // mosfet_high = apagado
                 // output_bit(mosfet_low_igbt_high ,1);   // mosfet_low = encendido
                  output_bit(mosfet_high_igbt_low ,1);   // mosfet_high = apagado
                  output_bit(mosfet_low_igbt_low ,1);    // mosfet_low = encendido
                  
                  
                /////////////////////tiempo muerto grande (igbts)////////////////////////
                 // delay_us(1);  
                ///////////////////////////////////////////////////////////////////////////
                
                                                                                     // con un 1, el mosfet_high se apaga
                                                                                     // con un 0, el mosfet_high se enciende
                                                                                     // con un 1, el mosfet_low se enciende
                                                                                     // con un 0, el mosfet_low se apaga
                  
                  ///////////////////tiempo muerto pequeno (mosfez_high)/////////////////////////
                  output_bit(mosfet_high_igbt_high ,1);  // mosfet_high = apagado
                  output_bit(mosfet_low_igbt_high ,0);   // mosfet_low = apagado
                //  output_bit(mosfet_high_igbt_low ,1);   // mosfet_high = apagado
                 // output_bit(mosfet_low_igbt_low ,1);    // mosfet_low = encendido
                  // delay_us(1);
                 // if(1==2)
                 // {;}                                                                              
                  ////////////////////////////////////////////////////////////////  
                  
                     // activamos igbt_high                                           
                  output_bit(mosfet_high_igbt_high ,0);  // mosfet_high = encendido
                  output_bit(mosfet_low_igbt_high ,0);   // mosfet_low = apagado
               //   output_bit(mosfet_high_igbt_low ,1);   // mosfet_high = apagado
                //  output_bit(mosfet_low_igbt_low ,1);    // mosfet_low = encendido
                  delay_us(T_ON);
                  //delay_us(T_ON-1);
      }
}
                  
               
       /*
       //delay_us(16);  // para 11khz
       delay_us(4);   // para 31khz
       /// normalmente  feedback_igbt es igual a 0.
      while(input(feedback_igbt)==0)
       {if(input(modo_manual)==0)
       {BREAK;}}
       // si ya se hizo 1:
       while(input(feedback_igbt)==1)
       {if(input(modo_manual)==0)
       {BREAK;}}
       // cuando ya se hace cero, hay que esperar 1/4 de T para finalizar a cero
       //delay_us(0);
       delay_us(7); //31khz //esperamos un porcentaje de T para garantizar que el diodo conduzca
       
       //delay_us(time_esperar);//33
      
      
      */
      /*
     //    enganche = 0;                // dejamos apagado variable_enganchar
         output_bit(gate_1,1);        // lanzamos pulso
         delay_us(duty_cycle);
         output_bit(gate_1,0);
         delay_us(9);
         for(i=0 ; i<15 ; i++)    // buscamos el enganche entre (5-20)us
         {
                if(input(feedback_igbt) == 1)
                {
   //                enganche = 1;      // si engancha, encendemos variable_enganchar
                   delay_us(8);//12
                   break;
                }
                delay_us(1);
         }
         */
       //  if (hora_auto_set == 1)
      //   { 
       //         delay_ms(5);
      //          auto_set();   // la bobina tiene que estar al aire (permeabiidad del vacio)
       //         hora_auto_set = 0;
       //          delay_us(300);
                
        // }
      


void auto_set()  
{
          ////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
          ////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
             // con un 1, el mosfet_high se apaga
                  // con un 1, el mosfet_low se enciende
     
                  
                                                 // activamos igbt_high                                           
                  output_bit(mosfet_high_igbt_high ,0);  // mosfet_high = encendido
                  output_bit(mosfet_low_igbt_high ,0);   // mosfet_low = apagado
                  output_bit(mosfet_high_igbt_low ,1);   // mosfet_high = apagado
                  output_bit(mosfet_low_igbt_low ,1);    // mosfet_low = encendido
                  delay_us(T_ON);                                                                              
                                                                                     // con un 1, el mosfet_high se apaga
                                                                                     // con un 0, el mosfet_high se enciende
                                                                                     // con un 1, el mosfet_low se enciende
                                                                                     // con un 0, el mosfet_low se apaga
                                                                                     
               ///////////////////tiempo muerto pequeno (mosfez_high)/////////////////////////                                          
                  output_bit(mosfet_high_igbt_high ,1);  // mosfet_high = apagado
                  output_bit(mosfet_low_igbt_high ,0);   // mosfet_low = apagado
                  // delay_us(1);                   
               ////////////////////////////////////////////////////////////////                          

                 
                                                       //apagamos igbt_high
                  output_bit(mosfet_high_igbt_high ,1);  // mosfet_high = apagado
                  output_bit(mosfet_low_igbt_high ,1);   // mosfet_low = encendido
                
                /////////////////////tiempo muerto grande (igbts)////////////////////////
                 //delay_us(1);                                      
                ///////////////////////////////////////////////////////////////////////////
                  
                  ///////////////////tiempo muerto pequeno (mosfez_low)/////////////////////////
                  output_bit(mosfet_high_igbt_low ,1);   // mosfet_high = apagado
                  output_bit(mosfet_low_igbt_low ,0);    // mosfet_low = apagado
                  // delay_us(1);
                  ////////////////////////////////////////////////////////////////    
                  
                  
                                                             //encendemos igbt_low
                  output_bit(mosfet_high_igbt_low ,0);   // mosfet_high = encendido
                  output_bit(mosfet_low_igbt_low ,0);    // mosfet_low = apagado 
                  delay_us(T_ON);
                  
                  
                  
                   hora_auto_set = 0;
                   //delay_us(T_ON);
                   enable_interrupts(INT_IOC_B1_H2L);
                   enable_interrupts(GLOBAL);
                   delay_us(100);
                   disable_interrupts(INT_IOC_B1_H2L);
                   enable_interrupts(INT_IOC_B0_H2L);
                   enable_interrupts(GLOBAL);
                   flag1 = 0;
                   printf("El Timer1 es: %Lu conteos \r\n",T);
                   periodo = T*(0.2);    
                   printf("El Periodo es: %f us \r\n",periodo);
                   frecuencia = (1000./periodo);     
                   printf("La frecuencia es: %f kHz \r\n",frecuencia);
                     
                     
       
               ///////////////////tiempo muerto pequeno (mosfez_low)/////////////////////////                                          
                  output_bit(mosfet_high_igbt_high ,1);  // mosfet_high = apagado
                  output_bit(mosfet_low_igbt_high ,1);   // mosfet_low = encendido
                  output_bit(mosfet_high_igbt_low ,1);   // mosfet_high = apagado
                  output_bit(mosfet_low_igbt_low ,0);    // mosfet_low = apagado                                                                               
                  ////////////////////////////////////////////////////////////////                          
                 
                                                       //apagamos igbt_low
                  output_bit(mosfet_high_igbt_low ,1);   // mosfet_high = apagado
                  output_bit(mosfet_low_igbt_low ,1);    // mosfet_low = encendido
                  
                              
         
}


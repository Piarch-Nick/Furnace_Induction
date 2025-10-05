#include <prueba_18f.h>

void main()
{
   setup_adc_ports(NO_ANALOGS, VSS_VDD);

   while(TRUE)
   {
      output_toggle(led);
      delay_ms(500);
   }

}

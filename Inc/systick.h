// systick.h
#include <stdint.h>

typedef struct 
{
    volatile uint32_t CTRL;
    volatile uint32_t LOAD;
    volatile uint32_t VAL;
    volatile uint32_t CALIB;
    

} SYST_TypeDef_t;

void init_systick(void);
uint32_t systick_get_ms(void);
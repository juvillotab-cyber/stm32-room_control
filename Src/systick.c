#include "systick.h"

// --- Definiciones de registros para SysTick (Ver PM0214)  --------------------
#define SYST_BASE   0xE000E010U
#define SYST ((SYST_TypeDef_t*)SYST_BASE)                                 // SysTick base
//#define SYST_CSR    (*(volatile uint32_t *)(SYST_BASE + 0x00U)) // Control y estado
//#define SYST_RVR    (*(volatile uint32_t *)(SYST_BASE + 0x04U)) // Valor de recarga
#define HSI_FREQ    4000000U                                   // Reloj interno 4 MHz


void init_systick(void)
{
    SYST->LOAD = HSI_FREQ / 1000 - 1;                      // Recarga = 4000 - 1
    SYST->CTRL = (1 << 0) | (1 << 1) | (1 << 2);    // ENABLE|TICKINT|CLKSOURCE
}




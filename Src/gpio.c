#include "gpio.h"                                     // Pin PC13 (Button)


void init_gpio(GPIO_Typedef_t * GPIO, uint8_t pin, uint8_t mode, uint8_t type, uint8_t speed, uint8_t pupd, uint8_t initial_value)
{
    GPIO->MODER &= ~(3 << (pin*2));           // Limpia bits
    GPIO->MODER |=  (mode << (pin*2));           // Configura modo

    GPIO->TYPER &= ~(1 << pin);           // Limpia bits
    GPIO->TYPER |=  (type << pin);

    GPIO->SPEEDR &= ~(3 << (pin*2));
    GPIO->SPEEDR |= (speed << (pin*2));
    
    GPIO->PUPDR &= ~(3 << (pin*2));
    GPIO->PUPDR |= (pupd << (pin*2));

    GPIO->ODR &= ~(1 << pin);
    GPIO->ODR |= (initial_value << pin);
}

void set_gpio(GPIO_Typedef_t * GPIO, uint8_t pin)
{
    GPIO->ODR |= (1 << pin);
}

void clear_gpio(GPIO_Typedef_t * GPIO, uint8_t pin)
{
    GPIO->ODR &= ~(1 << pin);
}


uint8_t read_gpio(GPIO_Typedef_t * GPIO, uint8_t pin)
{
    // Leer estado del botón PC13 (botón presionado = 0, no presionado = 1)
    if ((GPIO->IDR & (1 << pin)) == 0) { // pressed
        return 1;
    }
    return 0;
}
void gpio_setup_pin(GPIO_Typedef_t *gpio, uint8_t pin, uint8_t mode, uint8_t af)
{
    // Configurar el modo
    gpio->MODER &= ~(0x3U << (pin * 2));   // Limpia los 2 bits
    gpio->MODER |=  (mode  << (pin * 2));  // Escribe el modo deseado

    // Si es modo alterno, configurar la función AFx
    if (mode == GPIO_MODE_AF)
    {
        if (pin < 8)
        {
            gpio->AFRL &= ~(0xFU << (pin * 4));
            gpio->AFRL |=  (af   << (pin * 4));
        }
        else
        {
            gpio->AFRH &= ~(0xFU << ((pin - 8) * 4));
            gpio->AFRH |=  (af   << ((pin - 8) * 4));
        }
    }
}

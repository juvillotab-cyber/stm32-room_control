#include "room_control.h"

#include "gpio.h"    // Para controlar LEDs
#include "systick.h" // Para obtener ticks y manejar tiempos
#include "uart.h"    // Para enviar mensajes
#include "tim.h"     // Para controlar el PWM

// Estados de la sala
typedef enum {
    ROOM_IDLE,
    ROOM_OCCUPIED
} room_state_t;

// Variable de estado global
room_state_t current_state = ROOM_IDLE;
// Tiempo del último evento relevante (botón o comando UART)
static uint32_t last_event_time = 0;

void room_control_app_init(void)
{
    // TODO: Implementar inicializaciones específicas de la aplicación
    
    
    current_state = ROOM_IDLE;
    clear_gpio(GPIOA, 5); // Asegura que el LED esté apagado al inicio
    uart_send_string("Room control initialized\r\n");
}

void room_control_on_button_press(void)
{
    // TODO: Implementar la lógica para manejar la pulsación del botón usando estados
    // Ejemplo: Si idle, cambiar a occupied; si occupied, cambiar a idle
     if (current_state == ROOM_IDLE) {
        current_state = ROOM_OCCUPIED;
        
        uart_send_string("Sala ocupada\r\n");
        tim3_ch1_pwm_set_duty_cycle(100);
        last_event_time = systick_get_ms();       // PWM max
    } else {
        current_state = ROOM_IDLE;
        
        uart_send_string("Sala libre\r\n");
        tim3_ch1_pwm_set_duty_cycle(0);        // PWM apagado
    }
}

void room_control_on_uart_receive(char received_char)
{
    switch (received_char) {
        case 'h':
        case 'H':
            // TODO: Set PWM to 100%
            tim3_ch1_pwm_set_duty_cycle(100);
            uart_send_string("PWM al 100%\r\n");
            break;
        case 'l':
        case 'L':
            // TODO: Set PWM to 0%
            tim3_ch1_pwm_set_duty_cycle(0);
            uart_send_string("PWM al 0%\r\n");
            break;
        case '1':
            tim3_ch1_pwm_set_duty_cycle(10);
            uart_send_string("PWM al 10%\r\n");
            break;
        case '2':
            tim3_ch1_pwm_set_duty_cycle(20);
            uart_send_string("PWM al 20%\r\n");
            break;
        case '5':
            tim3_ch1_pwm_set_duty_cycle(50);
            uart_send_string("PWM al 50%\r\n");
            break;
        case 'O':
        case 'o':
            // TODO: Cambiar estado a occupied
            current_state = ROOM_OCCUPIED;
            uart_send_string("Estado cambiado a ocupado\r\n");
            last_event_time = systick_get_ms();
            break;
        case 'I':
        case 'i':
            // TODO: Cambiar estado a idle
            current_state = ROOM_IDLE;
            uart_send_string("Estado cambiado a libre\r\n");
            break;
        default:
            // TODO: Echo the character
            uart_send(received_char);
            break;
    }
}

void room_control_update(void)
{
    // TODO: Implementar lógica periódica, como timeouts para apagar LED en estado occupied
    // Ejemplo: Si estado occupied y han pasado 3s desde button press, cambiar a idle y apagar LED
    if (current_state == ROOM_OCCUPIED) {
        uint32_t current_time = systick_get_ms();
        if ((current_time - last_event_time) >= LED_TIMEOUT_MS) {
            current_state = ROOM_IDLE;
            tim3_ch1_pwm_set_duty_cycle(0);        // PWM apagado
            uart_send_string("Timeout: Sala libre\r\n");
        }
    }
    
}
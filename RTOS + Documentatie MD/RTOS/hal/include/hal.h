#ifndef HAL_H
#define HAL_H

#include <stdint.h>

void hal_systick_init(void);
void hal_uart_init(void);
void hal_uart_send_char(char c);
void hal_uart_send_string(const char *str);

#endif /* HAL_H */

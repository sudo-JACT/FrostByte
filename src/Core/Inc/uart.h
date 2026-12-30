#ifndef UART

#define UART

void uart_init(void);

void send_char_uart(char c);
char uart_receive_char(void);
void uprintf(const char* string);

#endif

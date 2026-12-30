#ifndef GREEN_LED

#define GREEN_LED

#define LEDN 9U
#define LEDMASK (1UL << LEDN)
#define LEDSHIFT (LEDN * 2U)

void led_init(void);

#endif



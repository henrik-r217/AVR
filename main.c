#include <avr/io.h>
#include <util/delay.h>

#define LED PB1   // Inbyggd LED på Digispark (vanligtvis pin 1)

int main(void)
{
    // Sätt LED-pin som output
    DDRB |= (1 << LED);

    while (1)
    {
        // Toggle LED
        PORTB ^= (1 << LED);

        _delay_ms(1000);
    }

    return 0;
}

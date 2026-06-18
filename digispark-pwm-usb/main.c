#include <avr/io.h>
#include <avr/interrupt.h>
#include <avr/wdt.h>
#include <util/delay.h>
#include "usbdrv/usbdrv.h"

usbMsgLen_t usbFunctionSetup(uchar data[8])
{
    (void)data;
    return 0;
}



uchar usbFunctionWrite(uchar *data, uchar len)
{
    (void)data;
    (void)len;
    return 1;
}

void hadUsbReset(void)
{
}


int main(void)
{
    wdt_disable();

    usbInit();

    // KRITISK
    usbDeviceDisconnect();
    for (uint8_t i = 0; i < 100; i++) {
        _delay_ms(5);
    }
    usbDeviceConnect();

    sei();

    while (1) {
        usbPoll();
    }
}


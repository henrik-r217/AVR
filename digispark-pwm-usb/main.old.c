/*
 * main.c
 *
 * Digispark Rev 3 / ATtiny85 USB-controlled PWM output.
 *
 * Host, e.g. Ubuntu, sends USB vendor requests:
 *
 *   SET_PWM:  set duty cycle 0..255
 *   GET_PWM:  read current duty cycle
 *
 * PWM output:
 *   PB1 / P1 / OC0B
 *
 * Notes:
 *   - This is pure avr-gcc C, no Arduino API.
 *   - USB is V-USB via Digispark-compatible usbdrv.
 *   - PWM is generated locally by Timer0 hardware.
 */

#include <avr/io.h>
#include <avr/interrupt.h>
#include <avr/wdt.h>
#include <stdint.h>
#include <util/delay.h> 
#include "usbdrv/usbdrv.h"

/*
 * USB vendor request IDs.
 */
#define REQ_SET_PWM   1
#define REQ_GET_PWM   2
#define REQ_PING      3

/*
 * PWM output pin.
 *
 * Digispark Rev 3:
 *   P1 = PB1 = OC0B
 *
 * This is also commonly connected to the onboard LED.
 */
#define PWM_PIN       PB1

/*
 * Current duty cycle, 0..255.
 */
static volatile uint8_t pwm_value = 0;

/*
 * Small response buffer for GET requests.
 */
static uint8_t reply_buf[2];



/*
 * V-USB oscillator calibration hook.
 * Vissa usbconfig.h-versioner refererar till hadUsbReset().
 * Vi använder ingen egen kalibrering här, så tom implementation räcker.
 */
void hadUsbReset(void)
{
}

/*
 * Stub för usbFunctionWrite().
 * Vår PWM-controller använder control request via usbFunctionSetup(),
 * inte USB write-transfer. Om usbconfig.h ändå efterfrågar denna symbol
 * behöver länken denna stub.
 */
uchar usbFunctionWrite(uchar *data, uchar len)
{
    (void)data;
    (void)len;
    return 1;
}


/*
 * Initialise hardware PWM on Timer0, channel B, OC0B = PB1.
 *
 * Mode:
 *   Fast PWM, 8-bit
 *   Non-inverting output on OC0B
 *
 * PWM frequency:
 *   F_CPU / 256 with prescaler 1
 *
 * At F_CPU = 16.5 MHz:
 *   approx 64.45 kHz
 */
static void pwm_init(void)
{
    /*
     * PB1 as output.
     */
    DDRB |= (1 << PWM_PIN);

    /*
     * Timer0 Fast PWM:
     *
     * WGM01 = 1
     * WGM00 = 1
     *
     * Non-inverting PWM on OC0B:
     * COM0B1 = 1
     * COM0B0 = 0
     */
    TCCR0A =
        (1 << COM0B1) |
        (1 << WGM01)  |
        (1 << WGM00);

    /*
     * Clock select:
     * CS00 = 1 -> no prescaler.
     */
    TCCR0B = (1 << CS00);

    /*
     * Start at 0% duty.
     */
    OCR0B = 0;
    pwm_value = 0;
}

static void pwm_set(uint8_t value)
{
    pwm_value = value;
    OCR0B = value;
}

/*
 * V-USB setup request handler.
 *
 * Host sends:
 *
 *   SET_PWM:
 *     bmRequestType = 0x40
 *     bRequest      = REQ_SET_PWM
 *     wValue        = 0..255
 *
 *   GET_PWM:
 *     bmRequestType = 0xC0
 *     bRequest      = REQ_GET_PWM
 *     returns one byte, 0..255
 *
 *   PING:
 *     returns 0xA5
 */
usbMsgLen_t usbFunctionSetup(uchar data[8])
{
    usbRequest_t *rq = (usbRequest_t *)data;

    /*
     * Vendor-specific request.
     */
    if ((rq->bmRequestType & USBRQ_TYPE_MASK) == USBRQ_TYPE_VENDOR) {

        if (rq->bRequest == REQ_SET_PWM) {
            /*
             * Use low byte of wValue as duty cycle.
             */
            uint8_t value = rq->wValue.bytes[0];
            pwm_set(value);

            /*
             * No data stage.
             */
            return 0;
        }

        if (rq->bRequest == REQ_GET_PWM) {
            reply_buf[0] = pwm_value;
            usbMsgPtr = reply_buf;
            return 1;
        }

        if (rq->bRequest == REQ_PING) {
            reply_buf[0] = 0xA5;
            usbMsgPtr = reply_buf;
            return 1;
        }
    }

    return 0;
}

int main(void)
{
    /*
     * Important after bootloader reset.
     */
    MCUSR = 0;
    wdt_disable();

    pwm_init();

    /*
     * Init V-USB.
     */
    usbInit();

    usbDeviceDisconnect();
    for (uint8_t i = 0; i < 100; i++) {
        _delay_ms(5);
    }
    usbDeviceConnect();

    /*
     * Enable global interrupts.
     */
    sei();

    /*
     * Main loop.
     *
     * For V-USB, usbPoll() must be called frequently.
     * Do not add long blocking delays here.
     */
    while (1) {
        usbPoll();
    }

    return 0;
}

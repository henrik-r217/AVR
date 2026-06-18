#ifndef __usbconfig_h_included__
#define __usbconfig_h_included__

#include <avr/io.h>

/*
 * Digispark-like USB pin mapping.
 *
 * Common Digispark mapping:
 *   P3 / PB3 = USB+
 *   P4 / PB4 = USB-
 *
 * V-USB config wants D- and D+ bit positions.
 */
#define USB_CFG_IOPORTNAME      B
#define USB_CFG_DMINUS_BIT      4
#define USB_CFG_DPLUS_BIT       3

/*
 * Digispark usually runs at 16.5 MHz internal oscillator.
 */
#define USB_CFG_CLOCK_KHZ       (F_CPU / 1000)

/*
 * USB behaviour.
 */
#define USB_CFG_CHECK_CRC       0

/*
 * No interrupt endpoints.
 * We only use control endpoint with vendor-specific requests.
 */
#define USB_CFG_HAVE_INTRIN_ENDPOINT    0
#define USB_CFG_HAVE_INTRIN_ENDPOINT3   0
#define USB_CFG_EP3_NUMBER              3
#define USB_CFG_IMPLEMENT_HALT          0
#define USB_CFG_SUPPRESS_INTR_CODE      1
#define USB_CFG_INTR_POLL_INTERVAL      10

/*
 * Bus power.
 */
#define USB_CFG_IS_SELF_POWERED         0
#define USB_CFG_MAX_BUS_POWER           100

/*
 * Vendor/Product ID.
 *
 * 16c0:05dc is the shared V-USB example VID/PID pair often used
 * for hobby/non-commercial V-USB projects. V-USB provides free
 * shared Vendor/Product ID pairs. 
 */
#define USB_CFG_VENDOR_ID       0xc0, 0x16
#define USB_CFG_DEVICE_ID       0xdc, 0x05

#define USB_CFG_DEVICE_VERSION  0x00, 0x01

/*
 * USB names.
 */
#define USB_CFG_VENDOR_NAME     'H','e','n','r','i','k'
#define USB_CFG_VENDOR_NAME_LEN 6

#define USB_CFG_DEVICE_NAME     'D','i','g','i','P','W','M'
#define USB_CFG_DEVICE_NAME_LEN 7

#define USB_CFG_SERIAL_NUMBER           '0','0','1'
#define USB_CFG_SERIAL_NUMBER_LEN       3

/*
 * Vendor-specific device.
 */
#define USB_CFG_DEVICE_CLASS        0
#define USB_CFG_DEVICE_SUBCLASS     0
#define USB_CFG_INTERFACE_CLASS     0
#define USB_CFG_INTERFACE_SUBCLASS  0
#define USB_CFG_INTERFACE_PROTOCOL  0

/*
 * Descriptors.
 */
#define USB_CFG_DESCR_PROPS_DEVICE                  0
#define USB_CFG_DESCR_PROPS_CONFIGURATION           0
#define USB_CFG_DESCR_PROPS_STRINGS                 0
#define USB_CFG_DESCR_PROPS_STRING_0                0
#define USB_CFG_DESCR_PROPS_STRING_VENDOR           0
#define USB_CFG_DESCR_PROPS_STRING_PRODUCT          0
#define USB_CFG_DESCR_PROPS_STRING_SERIAL_NUMBER    0
#define USB_CFG_DESCR_PROPS_HID                     0
#define USB_CFG_DESCR_PROPS_HID_REPORT              0
#define USB_CFG_DESCR_PROPS_UNKNOWN                 0

/*
 * We implement usbFunctionSetup().
 */
#define USB_CFG_IMPLEMENT_FN_WRITE        0
#define USB_CFG_IMPLEMENT_FN_READ         0
#define USB_CFG_IMPLEMENT_FN_WRITEOUT     0
#define USB_CFG_IMPLEMENT_FN_SETUP        1

#define USB_CFG_HAVE_MEASURE_FRAME_LENGTH 0
#define USB_CFG_LONG_TRANSFERS            0
#define USB_COUNT_SOF                     0

#define USB_CFG_DRIVER_FLASH_PAGE         0
#define USB_CFG_HAVE_FLOWCONTROL          0

#endif

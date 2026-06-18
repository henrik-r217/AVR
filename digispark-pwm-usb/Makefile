DEVICE  = attiny85
F_CPU   = 16000000

CC      = avr-gcc
OBJCOPY = avr-objcopy
SIZE    = avr-size

CFLAGS  = -Wall -Wextra -Os
CFLAGS += -mmcu=$(DEVICE)
CFLAGS += -DF_CPU=$(F_CPU)UL
CFLAGS += -I.
CFLAGS += -Iusbdrv
CFLAGS += -funsigned-char
CFLAGS += -funsigned-bitfields
CFLAGS += -fpack-struct
CFLAGS += -fshort-enums

CFLAGS += -Wno-pointer-to-int-cast
CFLAGS += -Wno-int-to-pointer-cast
CFLAGS += -fno-jump-tables
CFLAGS += -fno-tree-scev-cprop


OBJECTS = \
    main.o \
    usbdrv/usbdrv.o \
    usbdrv/usbdrvasm.o \
    usbdrv/oddebug.o

all: main.hex

main.o: main.c usbconfig.h
	$(CC) $(CFLAGS) -c main.c -o main.o


usbdrv/usbdrv.o: usbdrv/usbdrv.c usbconfig.h
	$(CC) $(CFLAGS) -c usbdrv/usbdrv.c -o usbdrv/usbdrv.o

usbdrv/oddebug.o: usbdrv/oddebug.c
	$(CC) $(CFLAGS) -c usbdrv/oddebug.c -o usbdrv/oddebug.o

usbdrv/usbdrvasm.o: usbdrv/usbdrvasm.S
	$(CC) $(CFLAGS) -x assembler-with-cpp -c usbdrv/usbdrvasm.S -o usbdrv/usbdrvasm.o

main.elf: $(OBJECTS)
	$(CC) $(CFLAGS) $(OBJECTS) -o main.elf
	$(SIZE) --format=avr --mcu=$(DEVICE) main.elf

main.hex: main.elf
	$(OBJCOPY) -j .text -j .data -O ihex main.elf main.hex

flash: main.hex
	micronucleus --run main.hex

clean:
	rm -f *.o *.elf *.hex
	rm -f usbdrv/*.o

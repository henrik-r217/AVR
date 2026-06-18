DEVICE = attiny85
CLOCK = 16000000

CC = avr-gcc
CFLAGS = -Wall -Os -DF_CPU=$(CLOCK) -mmcu=$(DEVICE)

all: main.hex

main.elf: main.c
    $(CC) $(CFLAGS) -o main.elf main.c

main.hex: main.elf
    avr-objcopy -O ihex main.elf main.hex

flash: main.hex
    micronucleus --run main.hex

clean:
    rm -f *.elf *.hex

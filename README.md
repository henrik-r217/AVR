avr-gcc -mmcu=attiny85 -DF_CPU=16000000 -Os -o main.elf main.c
avr-objcopy -O ihex main.elf main.hex

micronucleus --run main.hex


Med Makefil
    
    make
    make flash
./set_pwm.py --ping
./set_pwm.py 0
./set_pwm.py 64
./set_pwm.py 128
./set_pwm.py 255
./set_pwm.py --percent 25
./set_pwm.py --get
./set_pwm.py --ramp 0 255 5 --delay 0.01
./set_pwm.py --ramp 255 0 5 --delay 0.01

6. Ubuntu-installation
    
sudo apt update
sudo apt install gcc-avr avr-libc make python3-pip
python3 -m pip install pyusb
    
Om du får permission-problem, skapa udev-regel:
sudo nano /etc/udev/rules.d/99-digispark-pwm.rules
lägg till:

    SUBSYSTEM=="usb", ATTR{idVendor}=="16c0", ATTR{idProduct}=="05dc", MODE="0666", GROUP="plugdev"


Ladda om:
    sudo udevadm control --reload-rules
sudo udevadm trigger
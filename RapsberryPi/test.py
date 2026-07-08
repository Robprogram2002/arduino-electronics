from machine import Pin, ADC, PWM
import time

button = Pin(15, Pin.IN, Pin.PULL_DOWN)
# led = Pin(15, Pin.OUT)
pwm_led = PWM(Pin(16))
pot = ADC(Pin(26))
led_on = False

pwm_led.freq(1000)
factor = 3.3 / 65535

while True:
    pot_voltage = pot.read_u16()
    print(pot_voltage*factor)
    
    if button.value() == 1:
        if led_on == False:
            led_on = True
        else:
            led_on = False
    
    if led_on :
        pwm_led.duty_u16(pot_voltage)
    else:
        pwm_led.duty_u16(0)
   
    time.sleep(0.1)
    
#
#    if button.value() == 1 :
#        state = led.value()
#        if state == 1:
#           led.value(0)
#        else:
#            led.value(1)
"""Short beep demo for an active buzzer module on Raspberry Pi.

Wiring: VCC -> 3V3 or 5V (match module rating), GND -> GND, I/O -> GPIO17.
Install: pip install gpiozero
"""

from time import sleep

from gpiozero import Buzzer

BUZZER_PIN = 17


def main() -> None:
    buzzer = Buzzer(BUZZER_PIN)
    try:
        for _ in range(3):
            buzzer.on()
            sleep(0.15)
            buzzer.off()
            sleep(0.25)
    finally:
        buzzer.off()


if __name__ == "__main__":
    main()

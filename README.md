# ESP32 Btns - Learning Project

This is a small educational project for the [Embedded Development course](https://beetroot.academy/courses/online/kurs-embedded-development)

## Task
Use an external pull-down button and the BOOT button to switch between fast and slow LED blinking modes.


## Scheme
```
                        +----------------------+
                        |        ESP32-S3      |
                        |                      |
 GPIO5 -----------------|                      |
 GPIO7 -----------------|                      |
 GPIO8 -----------------|                      |
 GPIO0 (BOOT) ----------|                      |
                        +----------------------+

GPIO5 ───[220Ω]───|>|────────────── GND
                  LED1

GPIO7 ───[220Ω]───|>|────────────── GND
                  LED2


                 +3.3V
                   │
                [BUTTON]
                   │
GPIO8 ─────────────┼───────────────
                   │
                [10kΩ]
                   │
                  GND
```

## Result

![Blink Result](./result.gif)

If GIF preview is not displayed in your viewer, open it directly: [result.gif](./result.gif)

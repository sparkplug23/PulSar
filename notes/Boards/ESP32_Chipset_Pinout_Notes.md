# ESP32-C3 and ESP32-S3 chipset tester pinout notes

Archived from the comments immediately above the former lighting tester definitions in
`code/0_ConfigUser/Secret/01_DevelopingByTypes/SORT_FirmwareGroup_LightingEffects.h`
(and duplicated in the active header). These notes are retained as hardware reference material,
separate from the Category 08 lighting firmware templates.

The original comments are preserved below. They are historical working notes, not verified
pinout specifications: the C3 sketch, function table and restriction annotations contain
inconsistencies (including boot/LED and UART labels). Cross-check the exact board and its
schematic/datasheet before using these labels. The S3 table refers specifically to the Seeed
XIAO ESP32-S3/Sense, not to every ESP32-S3 board; its onboard peripherals and extra pin
labels also need board-specific verification.

## ESP32-C3 SuperMini

See also [ESP32-C3 SuperMini datasheet.pdf](ESP32-C3%20SuperMini%20datasheet.pdf) in this folder.

Former define: `DEVICE_TESTGROUP__LIGHTING_EFFECTS__ESP32C3_TESTER`.

```text
/**
 * @brief 
 * Using bad antenna supermini
 * 
 *          fH (Boot Fail - Pulled High) → Pin must be LOW at boot, else boot may fail
 *          fL (Boot Fail - Pulled Low) → Pin must be HIGH at boot, else boot may fail
 *          key (Key Pin) → GPIO0 on DOIT DevKit v1 (not )
 *          BIL (Built-in LED) → On some boards, pin is used for onboard LED
 *                               *I ~PWM 'NC    
 *                          _____________________
 *                         |5V     |USB|     5|
 *                         |GND              6| 
 *                         |3V3              7|
 *                         |4  (fL, BIL)     8| I2C SDA   - Blue LED
 *                         |3                9| I2C SCL
 *                         |2 fL            10| 
 *                    U1RX |1               20| U0TX
 *                    U1TX |0               21| U0RX
 *                         ____________________
 * 
        Pin	Function	ESP Pin	Input/Output	Description
        1	5V	5V	POWER INPUT	5V power input for the board
        2	GND	GND	POWER GROUNT	Ground connection
        3	3V3	3.3V	POWER OUTPUT	3.3V power output
        4	IO0	A0	BIDIRECTIONAL	GPIO, ADC pin, PWM
        5	IO1	A1	BIDIRECTIONAL	GPIO, ADC pin, PWM
        6	IO2	A2	BIDIRECTIONAL	GPIO, ADC pin, PWM
        7	IO3	A3	BIDIRECTIONAL	GPIO, ADC pin, PWM
        8	IO4	A4	BIDIRECTIONAL	GPIO, ADC pin, SCK, PWM
        9	IO5	A5	BIDIRECTIONAL	GPIO, ADC pin, SPI Master In Slave Out, PWM
        10	IO6	MISO	BIDIRECTIONAL	GPIO, SPI Master Out Slave In, PWM
        11	IO7	SS	BIDIRECTIONAL	GPIO, SPI Slave Select, PWM
        12	IO8	SDA	BIDIRECTIONAL	GPIO, I2C Data line, PWM
        13	IO9	SCL	BIDIRECTIONAL	GPIO, I2C Clock line, PWM
        14	IO10	RX	BIDIRECTIONAL	GPIO, PWM
        15	IO21	TX	BIDIRECTIONAL	GPIO, UART Transmit
        16	IO20	RX	BIDIRECTIONAL	GPIO, UART Receive (secondary)

        Hardware serial port, there are two hardware serial ports on the board:
          USB serial port
          ART serial port

        GPIO Matrix pins with one of the following important functions, as described in Section 2.3.3
          Restrictions for GPIOs:–GPIO2,
          GPIO8, GPIO9 : Strapping pins.–GPIO18,
          GPIO19 : USB_C Serial/JTAG interface.–GPIO4,
          GPIO5, GPIO6, GPIO7 : JTAG interface.–GPIO2
          0, GPIO21 : UART0 interface.–GPIO11: The VDD_SPI pin. The power supply pin for flash by default, and can only be reconfigured
          as a GPIO pin if the flash is powered by an external power supply. */
```

## Seeed Studio XIAO ESP32-S3 / Sense

Former define: `DEVICE_TESTGROUP__LIGHTING_EFFECTS__ESP32S3_TESTER`.

```text
/**
 * @brief Seeed Studio XIAO ESP32S3 (and ESP32S3 Sense) pin map (quick reference)
 *
 * Notes:
 *  - BOOT (GPIO0): hold LOW at reset to enter ROM bootloader (download mode).
 *  - USER_LED: GPIO21 (on-board user LED).
 *  - D4/D5 are I2C SDA/SCL (GPIO5/GPIO6).
 *  - D6/D7 are UART TX/RX (GPIO43/GPIO44).
 *  - SPI: SCK=GPIO7 (D8), MISO=GPIO8 (D9), MOSI=GPIO10 (D10).
 *  - For the Sense variant, the digital mic uses GPIO42 (CLK) and GPIO41 (DATA).
 *
 * ┌───────────────────────────────────────────────────────────────┐
 * │  XIAO Pin   | Function(s)        | ESP32-S3 GPIO | Notes       │
 * ├───────────────────────────────────────────────────────────────┤
 * │  5V         | VBUS               | —             | USB 5V rail  │
 * │  GND        | GND                | —             | Ground       │
 * │  3V3        | 3V3_OUT            | —             | Regulated 3V │
 * │  D0 (A0)    | ADC, TOUCH1        | GPIO1         | GPIO/ADC     │
 * │  D1 (A1)    | ADC, TOUCH2        | GPIO2         | GPIO/ADC     │
 * │  D2 (A2)    | ADC, TOUCH3        | GPIO3         | GPIO/ADC     │
 * │  D3 (A3)    | ADC, TOUCH4        | GPIO4         | GPIO/ADC     │
 * │  D4 (A4)    | ADC, SDA, TOUCH5   | GPIO5         | I2C SDA      │
 * │  D5 (A5)    | ADC, SCL, TOUCH6   | GPIO6         | I2C SCL      │
 * │  D6         | TX                 | GPIO43        | UART TX      │
 * │  D7         | RX                 | GPIO44        | UART RX      │
 * │  D8 (A8)    | ADC, SCK, TOUCH7   | GPIO7         | SPI SCK      │
 * │  D9 (A9)    | ADC, MISO, TOUCH8  | GPIO8         | SPI MISO     │
 * │  D10 (A10)  | ADC, MOSI, TOUCH9  | GPIO10        | SPI MOSI     │
 * │  D11 (A11)  | ADC, TOUCH12       | GPIO42        | GPIO/ADC     │
 * │  D12 (A12)  | ADC, TOUCH13       | GPIO41        | GPIO/ADC     │
 * │  RESET      | EN                 | EN            | Chip enable  │
 * │  BOOT       | Boot strap         | GPIO0         | Bootloader   │
 * │  USER_LED   | User LED           | GPIO21        | On-board LED │
 * │  CHARGE_LED | Charge indicator   | —             | Board LED    │
 * │  U.FL       | Antenna (LNA_IN)   | LNA_IN         | UFL antenna  │
 * └───────────────────────────────────────────────────────────────┘
 *
 * Source: Seeed XIAO ESP32S3 “Pin Map” table (D0..D12, BOOT, USER_LED, etc.).
 */
```

## Category 08 lighting compile tests

The common 100-pixel lighting template is selected by
`DEVICE_TESTBED__LGT__CHIPSET__100PIXELS`. The new serial-flash environments are in
[`platformio27__testbeds__lighting_chipsets.ini`](../../platformio27__testbeds__lighting_chipsets.ini).
The GPIO4 test-bus choice is a firmware test configuration, not a blanket statement about
all development board pinouts.

For the full-size S3 N16R8 board, see the separate
[44-pin board pin map](ESP32-S3-N16R8-44pin/pinmap.jpeg).

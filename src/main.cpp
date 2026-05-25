#include "mbed.h"
#include <cstdio>

// ====== HARDWARE CONFIGURATION ======
I2C i2c(D14, D15);           // SDA=A4 (PB_9), SCL=A5 (PB_8) for LCD I2C
const int LCD_ADDR = 0x4E;   // I2C address for LCD (0x27 << 1)

AnalogIn lightSensor(A0);    // LDR Light Sensor connected to Analog Pin A0

// ====== PERIPHERAL OUTPUTS ======
DigitalOut buzzer(D3);       // Alarm Buzzer
DigitalOut relay(D4);        // Relay for controlling desk lamp
PwmOut     servo(D5);        // PWM Output for SG90 Servo (used to shake/flip blanket)
DigitalOut ledLight(D6);     // Alarm Status Indicator LED 1
DigitalOut ledLight2(D7);    // Bright Light Indicator LED 2

// ====== SYSTEM CONFIGURATION ======
const float LIGHT_THRESHOLD = 0.4f;  // Light threshold value to trigger lamp (0.0 to 1.0)

// ====== LCD I2C DRIVER FUNCTIONS ======
void lcd_send(char data, char mode) {
    char hi = data & 0xF0;
    char lo = (data << 4) & 0xF0;
    char seq[4];
    seq[0] = hi | mode | 0x0C; // Enable high
    seq[1] = hi | mode | 0x08; // Enable low
    seq[2] = lo | mode | 0x0C; // Enable high
    seq[3] = lo | mode | 0x08; // Enable low
    i2c.write(LCD_ADDR, seq, 4, false);
}

void lcd_cmd(char c) {
    lcd_send(c, 0x00);
}

void lcd_data(char d) {
    lcd_send(d, 0x01);
}

void lcd_init() {
    thread_sleep_for(50);
    lcd_cmd(0x33); 
    lcd_cmd(0x32); 
    lcd_cmd(0x28); // 4-bit mode, 2 lines, 5x8 font
    lcd_cmd(0x0C); // Display ON, Cursor OFF
    lcd_cmd(0x06); // Entry mode set
    lcd_cmd(0x01); // Clear display
    thread_sleep_for(5);
}

void lcd_clear() {
    lcd_cmd(0x01);
    thread_sleep_for(2);
}

void lcd_set_cursor(int r, int c) {
    lcd_cmd((r ? 0xC0 : 0x80) + c);
}

void lcd_print(const char *s) {
    while (*s) {
        lcd_data(*s++);
    }
}

// ====== MAIN PROGRAM ENTRY ======
int main() {
    printf("Wake-n-Shake Smart Alarm Clock System Starting...\n");

    lcd_init();
    lcd_clear();
    lcd_set_cursor(0, 0);
    lcd_print("System Starting");
    thread_sleep_for(2000);
    lcd_clear();

    // Initialize all outputs to OFF
    buzzer = 0;
    relay  = 0;
    ledLight = 0;
    ledLight2 = 0;

    // Configure SG90 Servo PWM Period
    servo.period_ms(20); // standard 50Hz PWM cycle for servo motors

    while (true) {
        // --- Read Environmental Light ---
        float rawLight = lightSensor.read(); // Analog reading (0.0 to 1.0)

        // --- Invert value: brighter environment -> larger lightValue ---
        float lightValue = 1.0f - rawLight;
        int lightPercent = (int)(lightValue * 100.0f + 0.5f);

        // --- Determine alarm state based on threshold ---
        bool lampOn = (lightValue > LIGHT_THRESHOLD);

        // --- Control Indicators and Relays ---
        ledLight = lampOn;
        relay = lampOn;

        // LED2 turns ON in extremely bright light conditions (e.g. flashlight test)
        if (rawLight > 0.7f) {
            ledLight2 = 1;
        } else {
            ledLight2 = 0;
        }

        // --- Sync Servo and Buzzer with Alarm State ---
        if (ledLight == 1) {
            // Alarm Triggered: Servo rotates to 180 degrees and Buzzer rings
            servo.pulsewidth_us(2400); // 2.4ms pulse width corresponds to 180 degrees
            buzzer = 1;
        } else {
            // Idle State: Servo returns to 0 degrees and Buzzer is silent
            servo.pulsewidth_us(600);  // 0.6ms pulse width corresponds to 0 degrees
            buzzer = 0;
        }

        // --- Update Local LCD Display ---
        char line1[17], line2[17];
        sprintf(line1, "Light:%3d%%", lightPercent);
        sprintf(line2, "Lamp:%s", lampOn ? "YES" : "NO ");

        lcd_clear();
        lcd_set_cursor(0, 0);
        lcd_print(line1);
        lcd_set_cursor(1, 0);
        lcd_print(line2);

        // --- Debug output to Serial Monitor ---
        printf("Raw=%.2f, Light=%.2f (%d%%), Lamp=%d, Servo=%s, Buzzer=%d\n",
               rawLight, lightValue, lightPercent, lampOn, lampOn ? "180" : "0", buzzer.read());

        thread_sleep_for(500);
    }
}

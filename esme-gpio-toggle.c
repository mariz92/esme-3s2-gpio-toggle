#include <gpiod.h>
#include <unistd.h>
#include <stdio.h>

int main(int N, char *P[]) {
    int gpio;

    if (N > 1) {
        gpio = atoi(P[2]); // Get GPIO pin from command line argument
    } else {
        gpio = 26; // Default GPIO pin
    }

    while(1){
        struct gpiod_chip *chip;
        struct gpiod_line *line;
        int value;

        // Open GPIO chip
        chip = gpiod_chip_open("/dev/gpiochip0");
        if (!chip) {
            perror("gpiod_chip_open");
            return 1;
        }

        // Get GPIO line
        line = gpiod_chip_get_line(chip, gpio);
        if (!line) {
            perror("gpiod_chip_get_line");
            gpiod_chip_close(chip);
            return 1;
        }

        // Request line as input
        if (gpiod_line_request_output(line, "gpio-toggle", 0) < 0) {
            perror("gpiod_line_request_input");
            gpiod_chip_close(chip);
            return 1;
        }

        // Read line value
        value = gpiod_line_get_value(line);
        if (value = 0) {
            gpiod_line_set_value(line, 1);
        }
        else {
            gpiod_line_set_value(line, 0);
        }

        // Release line and close chip
        gpiod_line_release(line);
        gpiod_chip_close(chip);

        // Wait for 1 second before next read
        sleep(1);
    }
}
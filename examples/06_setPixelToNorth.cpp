/* File: 06_setPixelToNorth.cpp
 * Author: Philippe Latu
 * Source: https://github.com/platu/libsensehat-cpp
 *
 * This example program collects direction to north with the senseGetCompass()
 * function.
 *
 * Function prototypes:
 *
 * void senseSetIMUConfig(bool compass_enabled, bool gyro_enabled, bool
 * accel_enabled);
 *
 * double senseGetCompass()
 *   ^- angle in degrees [0..360]
 *
 * The board should be held horizontally: senseGetCompass() uses the raw
 * magnetic field in the board's plane, without tilt compensation. A calibrated
 * compass and an environment free of magnetic interference improve accuracy.
 * The indicated direction is magnetic north, not true north.
 */

#include <chrono>
#include <cmath>
#include <cstdlib>
#include <iomanip>
#include <iostream>
#include <iterator>
#include <thread>

#include <console_io.h>
#include <sensehat.h>

int main() {
    constexpr int led_loop[] = {4,  5,  6,  7,  15, 23, 31, 39, 47, 55,
                                63, 62, 61, 60, 59, 58, 57, 56, 48, 40,
                                32, 24, 16, 8,  0,  1,  2,  3};
    constexpr int led_count = static_cast<int>(std::size(led_loop));
    int previous_offset = -1;
    int exit_status = EXIT_SUCCESS;

    if (!senseInit()) {
        std::cerr << "Sense Hat initialization failed.\n";
        return EXIT_FAILURE;
    }

    std::cout << "-------------------------------\n"
              << "Sense Hat initialization Ok.\n";
    senseClear();
    senseSetIMUConfig(true, true, true);
    std::cout << std::fixed << std::setprecision(2);

    for (int sample = 0; sample < 60; ++sample) {
        std::this_thread::sleep_for(std::chrono::milliseconds(500));
        const double heading = senseGetCompass();
        if (!std::isfinite(heading) || heading < 0.0 || heading > 360.0) {
            std::cerr << "Error: no valid compass measurement.\n";
            exit_status = EXIT_FAILURE;
            continue;
        }

        const double reversed = 360.0 - heading;
        const double direction = reversed == 360.0 ? 0.0 : reversed;
        std::cout << "Compass angle to north in degrees:\t" << direction
                  << std::endl;

        const int led_index =
            static_cast<int>(direction * led_count / 360.0) % led_count;
        const int offset = led_loop[led_index];
        if (offset == previous_offset) continue;

        if (previous_offset >= 0 &&
            !senseSetRGB565pixel(previous_offset % SENSE_LED_WIDTH,
                                 previous_offset / SENSE_LED_WIDTH, 0)) {
            std::cerr << "Error: could not turn off the previous LED.\n";
            exit_status = EXIT_FAILURE;
            break;
        }
        if (!senseSetRGB565pixel(offset % SENSE_LED_WIDTH,
                                 offset / SENSE_LED_WIDTH, 255)) {
            std::cerr << "Error: could not turn on the LED.\n";
            exit_status = EXIT_FAILURE;
            break;
        }
        previous_offset = offset;
    }

    std::cout << "\nWaiting for keypress." << std::endl;
    getch();
    senseShutdown();
    std::cout << "-------------------------------\n"
              << "Sense Hat shut down.\n";
    return exit_status;
}

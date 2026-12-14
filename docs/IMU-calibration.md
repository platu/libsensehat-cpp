# IMU calibration (magnetometer and accelerometers)

The Sense HAT IMU (LSM9DS1) is read through the RTIMULib library. Magnetometer
calibration is essential: without it, compass and fusion results are very poor.
This document explains how to generate a calibrated `RTIMULib.ini` and use it
with programs built on `libsensehat-cpp`.

## How the settings file is found

RTIMULib looks for `RTIMULib.ini` in the **current working directory** of the
program. If the file is missing, it uses defaults and creates a new one.

Below is an example program that begins outputting messages when the
`RTIMULib.ini` file is found.

```text
Settings file RTIMULib.ini loaded
Using fusion algorithm RTQF
Sense Hat LED matrix points to device /dev/fb0
8x8, 16bpp
IMU is opening
Using min/max compass calibration
Using ellipsoid compass calibration
Accel calibration not in use
LSM9DS1 init complete
Joystick points to device event4
-------------------------------
```

Three "not in use" lines indicate an uncalibrated IMU. After a successful
calibration, the "not in use" messages are replaced by "in use" messages.

Therefore, run the calibration tool and your programs from the same directory,
or copy the resulting `RTIMULib.ini` file to each project directory.

## 1. Prerequisites

```bash
sudo apt update
sudo apt install librtimulib-utils
```

Octave is required **only** for the ellipsoid fit (option `e`):

```bash
sudo apt install octave -y
```

For the ellipsoid fit, copy the Octave scripts to your working directory:

```bash
mkdir -p ~/calibration && cd ~/calibration
cp -a /usr/share/librtimulib-utils/RTEllipsoidFit .
cd RTEllipsoidFit
```

The `RTEllipsoidFit` directory only contains Octave `.m` scripts. The
`RTIMULibCal` executable is installed in the `PATH`.

For min/max calibration alone, Octave and the copy step are not needed. Run
`RTIMULibCal` from your project directory.

## 2. Run the calibration tool

```bash
RTIMULibCal
```

If no `RTIMULib.ini` exists in the current directory, one is created. The menu
looks like this:

```text
Options are:
m - calibrate magnetometer with min/max
e - calibrate magnetometer with ellipsoid (do min/max first)
a - calibrate accelerometers
x - exit
Enter option:
```

### 2.1 Magnetometer, min/max (`m`)

1. Press `m`, then any key to start.
2. Move the Raspberry Pi and Sense HAT through every orientation, so that all
   six axes (+x, -x, +y, -y, +z, -z) reach their extrema. Try to make a
   complete circle in each of pitch, roll and yaw.
3. Unplug all non-essential cables to avoid clutter, and do not eject the SD
   card by accident.
4. Watch the scrolling values:

   ```text
   Min x: 51.60 min y: 69.39 min z: 65.91
   Max x: 53.15 max y: 70.97 max z: 67.97
   ```

5. After a few minutes, once the numbers stop changing, press `s` to save.
6. Press `x` to exit the menu, or choose another option.

### 2.2 Magnetometer, ellipsoid fit (`e`) — optional

Run this **after** the min/max calibration. Repeat the same movements as in
section 2.1. It requires Octave and must be launched from the `RTEllipsoidFit`
directory (see section 1).

### 2.3 Accelerometers (`a`)

Press `a` and follow the on-screen instructions. The tool asks you to hold the
board still in each of the six axis orientations.

## 3. Use the calibration file

The tool writes `RTIMULib.ini` in the directory where it was run. Copy it to
the working directory of your project:

```bash
cp ~/calibration/RTEllipsoidFit/RTIMULib.ini ~/myProject/
```

Then run your program from that directory:

```bash
cd ~/myProject
./compassTest
```

The startup messages should now report the calibration as in use.

## 4. Pitfalls

- **Wrong working directory.** If the program is started from another
  directory, RTIMULib creates a fresh default `RTIMULib.ini` and ignores your
  calibration.
- **Other copies of the file.** The Python `sense_hat` library uses
  `~/.config/sense_hat/RTIMULib.ini` and a system-wide `/etc/RTIMULib.ini`.
  These do not affect programs using `libsensehat-cpp` with a local file. Keep
  them in mind if both libraries are used on the same Pi.
- **Axis rotation.** If you change the axis rotation settings, redo the
  magnetometer (and accelerometer) calibration afterwards.
- **Environment.** Calibrate away from metal objects, speakers and power
  cables. Recalibrate if the Pi's case, cooling or power setup changes.
- **Version control.** `RTIMULib.ini` is specific to a physical board. Do not
  commit it to the repository.

## References

- [Raspberry Pi documentation: Sense HAT calibration](https://www.raspberrypi.com/documentation/accessories/sense-hat.html)
- [RTIMULib](https://github.com/RPi-Distro/RTIMULib)
- [RTIMULibCal man page](https://manpages.ubuntu.com/manpages/jammy/man1/RTIMULibCal.1.html)

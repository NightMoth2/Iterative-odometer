# Iterative Odometer

Iterative Odometer is a lightweight Arduino C++ library that generates every combination in a fixed-width numeric range. It is modeled after an odometer: each position has an inclusive minimum and maximum, the rightmost position increments first, and an overflow carries to the next position on the left.

The library provides a small API for configuring the number of digit places, initializing the odometer, reading each place, incrementing through combinations, detecting completion, and resetting the sequence.

## Features

- Generates combinations in a configurable numeric range
- Supports any fixed number of digit places
- Uses least-significant-place-first carry behavior
- Reports when the sequence has passed its final combination
- Has no external runtime dependencies beyond the Arduino core

## Requirements

- An Arduino-compatible board
- Arduino IDE or another Arduino build environment
- C++ support (provided by the Arduino core)

## Installation

### Arduino IDE

1. Download or clone this repository.
2. Copy the `Library` folder to one of the following locations:
   - Arduino IDE user library directory, or
   - a project-specific `libraries/Iterative-odometer/Library` structure used by your build environment.
3. Ensure `KB_Odometer.h` and `KB_Odometer.cpp` are included by the Arduino project.
4. Restart the Arduino IDE so it detects the library.

### Manual project setup

Place `KB_Odometer.h` and `KB_Odometer.cpp` in the project or library directory visible to the compiler. Include the header from your sketch:

```cpp
#include "KB_Odometer.h"
```

## Quick Start

This example generates all combinations for three places in the range `0` to `9`:

```cpp
#include <Arduino.h>
#include "KB_Odometer.h"

KB_Odometer odometer;

void setup() {
  Serial.begin(9600);

  odometer.setPlacesCnt(3);
  odometer.setDigitMinVal(0);
  odometer.setDigitMaxVal(9);
  odometer.initOdometer();

  do {
    Serial.print(odometer.getDigit(2));
    Serial.print(odometer.getDigit(1));
    Serial.println(odometer.getDigit(0));

    odometer.incrementOdometer();
  } while (!odometer.getIsMaxValReached());

  odometer.resetOdometer();
}

void loop() {
}
```

Place indexes are zero-based and least-significant first. For a three-place odometer, `getDigit(0)` is the ones place, `getDigit(1)` is the tens place, and `getDigit(2)` is the hundreds place.

## User Manual

### 1. Create an odometer

```cpp
KB_Odometer odometer;
```

The constructor creates an inactive odometer with no configured places.

### 2. Configure the sequence

Set the number of digit places:

```cpp
odometer.setPlacesCnt(4);
```

Set the inclusive minimum and maximum values applied to every place:

```cpp
odometer.setDigitMinVal(0);
odometer.setDigitMaxVal(9);
```

The maximum offset is calculated as `digitMax - digitMin`, so the generated value in place `i` is:

```text
digitMin + offset(i)
```

### 3. Initialize

```cpp
odometer.initOdometer();
```

This allocates storage for the configured places and resets every place to `digitMinVal`.

The object must be configured with a valid place count and range before initialization. Call `initOdometer()` again after changing the place count to allocate storage for the new size.

### 4. Read a combination

```cpp
int ones = odometer.getDigit(0);
int tens = odometer.getDigit(1);
```

Use place indexes from `0` through `getPlacesCnt() - 1`. A three-place odometer represents combinations from right to left as `[ones, tens, hundreds]`.

### 5. Advance the sequence

```cpp
odometer.incrementOdometer();
```

`incrementOdometer()` advances the least-significant place first. When a place exceeds `digitMaxVal`, it wraps to `digitMinVal` and carries to the next place.

For example, with three places and a `0`-to-`9` range:

```text
[0, 0, 8] -> [9, 0, 8] -> [0, 1, 8] -> [1, 1, 8]
```

### 6. Detect the end of the sequence

```cpp
bool complete = odometer.getIsMaxValReached();
```

The flag becomes `true` after incrementing causes every place to wrap beyond the final combination. For example, after `999` it becomes `true` when the next increment attempts to advance to `000`.

When using `getIsMaxValReached()` to stop iteration, process the current combination before calling `incrementOdometer()`.

### 7. Reset the odometer

```cpp
odometer.resetOdometer();
```

This restores every place to `digitMinVal` and clears the maximum-state flag.

## API Reference

| Method | Description |
|---|---|
| `KB_Odometer()` | Creates an inactive odometer. |
| `~KB_Odometer()` | Releases allocated place storage. |
| `setPlacesCnt(cnt)` | Sets the number of digit places. |
| `setDigitMinVal(min_val)` | Sets the inclusive minimum for every place. |
| `setDigitMaxVal(max_val)` | Sets the inclusive maximum for every place. |
| `initOdometer()` | Allocates places and initializes each place to the minimum value. |
| `getDigit(i)` | Returns the value in place `i`. |
| `getPlacesCnt()` | Returns the configured number of places. |
| `getIsMaxValReached()` | Returns whether the sequence has wrapped past the final combination. |
| `incrementOdometer()` | Advances to the next combination. |
| `resetOdometer()` | Restores the initial combination and clears completion state. |

## Range Examples

### Binary values

```cpp
odometer.setPlacesCnt(4);
odometer.setDigitMinVal(0);
odometer.setDigitMaxVal(1);
odometer.initOdometer();
```

This generates `0000`, `1000`, `0100`, `1100`, `0010`, and subsequent combinations. The method shown here is least-significant place first, so place `0` changes fastest.

### Letters

```cpp
odometer.setPlacesCnt(3);
odometer.setDigitMinVal('A');
odometer.setDigitMaxVal('C');
odometer.initOdometer();
```

This uses numeric character values to generate `AAA`, `CAA`, `BAA`, `DAA`-style combinations, based on the incremental order of the configured ASCII range. Reading and formatting as characters with `char(odometer.getDigit(i))` provides direct character output.

## Important Notes

- All places share the same minimum and maximum values.
- Place `0` is the least-significant place.
- `getDigit(i)` must be called only with a valid index.
- Changing `places_cnt` or digit limits after initialization does not automatically reinitialize the internal state.
- `initOdometer()` allocates memory dynamically and should be called once per configuration.
- `getIsMaxValReached()` is set only after the complete sequence wraps back; it is not set when the highest combination is first reached.

## License

No license file is currently included in this repository. Use and distribution should be confirmed with the repository owner until a license is added.

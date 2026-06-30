# Digital Logic Design Simulator

## Overview

This C++ program implements a Digital Logic Design Simulator with three modules:

1. **Base Conversion** – Converts numbers between bases 2–20, including fractional values.
2. **Binary Arithmetic** – Performs binary arithmetic using different number representations.
3. **CSV Automation** – Processes multiple test cases from CSV files and generates output reports.

## Features

- Base conversion (bases 2–20)
- Binary addition, subtraction, multiplication, and division
- Supports:
  - Unsigned
  - Signed Magnitude
  - One's Complement
  - Two's Complement
- Overflow, underflow, and invalid input detection
- Batch testing using CSV files

## Files

- `main.cpp` – Source code
- `base_conversion_input.csv` – Input for base conversion
- `base_conversion_output.csv` – Generated output
- `binary_arithmetic_input.csv` – Input for binary operations
- `binary_arithmetic_output.csv` – Generated output

## Compilation

```bash
g++ main.cpp -o simulator
./simulator
```

## Menu

- **Module 1:** Interactive base conversion
- **Module 2:** Interactive binary arithmetic
- **Module 3:** CSV-based automated testing

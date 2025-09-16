# CPU Usage

A simple tool to display CPU usage per core and the average usage.

- **Platform:** Windows only
- **Compilers:** `clang` or `cl`

## Features

- Shows CPU usage for each core
- Calculates and displays average CPU usage

## Build

Compile with either `clang` or `cl`:

```sh
./build.bat
```

## Usage

Run the executable:

```sh
cpu_usage.exe -c [columns=4] -s [sample_rate in ms]
```

## Example output

```
--- CPU USAGE --- (16 Cores) ---
Core 0 :   8.6%  Core 1 :  11.6%  Core 2 :  11.6%  Core 3 :   0.0%
Core 4 :  20.8%  Core 5 :  11.6%  Core 6 :  11.6%  Core 7 :   5.5%
Core 8 :  11.6%  Core 9 :  20.8%  Core 10:  20.8%  Core 11:   2.5%
Core 12:  11.6%  Core 13:   0.0%  Core 14:  11.6%  Core 15:  11.6%
---------------------------------------------
Average Usage :     10.7%
```
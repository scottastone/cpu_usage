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

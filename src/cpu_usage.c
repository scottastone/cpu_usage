#include <stdio.h>
#include <windows.h>
#include <pdh.h>
#include <pdhmsg.h>
#include <stdlib.h>
#include <string.h>
#include <intrin.h> // For __cpuid intrinsic
#include "../utils/argparse.h"

static char *get_cpu_brand() {
    int cpuInfo[4] = {0};
    static char cpu_brand[49] = {0};

    // Get the CPU brand string via __cpuid
    __cpuid(cpuInfo, 0x80000002);
    memcpy(cpu_brand, cpuInfo, sizeof(cpuInfo));
    __cpuid(cpuInfo, 0x80000003);
    memcpy(cpu_brand + 16, cpuInfo, sizeof(cpuInfo));
    __cpuid(cpuInfo, 0x80000004);
    memcpy(cpu_brand + 32, cpuInfo, sizeof(cpuInfo));

    return cpu_brand;
}

// Usage information argparse 
static const char *const usages[] = {
    "cpu_usage [options]",
    NULL,
};

int main(int argc, const char **argv) {
    // Argument parsing variables
    int columns = 4;
    int sample_rate = 500;

    struct argparse_option options[] = {
        OPT_HELP(),
        OPT_GROUP("Basic options"),
        OPT_INTEGER('c', "columns", &columns, "number of columns", NULL, 0, 0),
        OPT_INTEGER('s', "sample_rate", &sample_rate, "update rate in ms", NULL, 0, 0),
        OPT_END(),
    };

    struct argparse argparse;
    argparse_init(&argparse, options, usages, 0);
    argparse_describe(&argparse, "A simple program to monitor CPU usage per core and average on Windows.", "");
    argc = argparse_parse(&argparse, argc, argv);

    // Get CPU brand string
    const char* cpu_name = get_cpu_brand();
    if (cpu_name == NULL) {
        printf("Error: Unable to retrieve CPU brand string.\n");
        return 1;
    }

    // 1. Get the number of processors on the system.
    SYSTEM_INFO sysInfo;
    GetSystemInfo(&sysInfo);
    int numProcessors = sysInfo.dwNumberOfProcessors;

    // 2. Create a PDH query and handles for our counters.
    PDH_HQUERY query;
    if (PdhOpenQuery(NULL, 0, &query) != ERROR_SUCCESS) {
        printf("Error: PdhOpenQuery failed.\n");
        return 1;
    }

    PDH_HCOUNTER* counterHandles = (PDH_HCOUNTER*)malloc(sizeof(PDH_HCOUNTER) * (numProcessors + 1));
    if (counterHandles == NULL) {
        printf("Error: Failed to allocate memory.\n");
        PdhCloseQuery(query);
        return 1;
    }

    // 3. Add a counter for each processor core.
    for (int i = 0; i < numProcessors; i++) {
        char counterPath[256];
        sprintf(counterPath, "\\Processor(%d)\\%% Processor Time", i);
        if (PdhAddCounter(query, counterPath, 0, &counterHandles[i]) != ERROR_SUCCESS) {
            printf("Error: PdhAddCounter for core %d failed.\n", i);
            free(counterHandles);
            PdhCloseQuery(query);
            return 1;
        }
    }

    // 4. Add a counter for the total average CPU usage.
    if (PdhAddCounter(query, "\\Processor(_Total)\\% Processor Time", 0, &counterHandles[numProcessors]) != ERROR_SUCCESS) {
        printf("Error: PdhAddCounter for total usage failed.\n");
        free(counterHandles);
        PdhCloseQuery(query);
        return 1;
    }

    printf("Monitoring CPU usage... Press Ctrl+C to exit.\n\n");

    // The first call initializes the counters.
    PdhCollectQueryData(query);
    
    // Clear the console out
    system("cls"); // is this the best way to clear?

    while (1) {        
        if (PdhCollectQueryData(query) != ERROR_SUCCESS) {
            printf("Error: PdhCollectQueryData failed.\n");
            break;
        }

        // Move cursor to the top for a refreshing display.
        COORD coord = {0, 0};
        SetConsoleCursorPosition(GetStdHandle(STD_OUTPUT_HANDLE), coord);
        printf("--- %s --- (%d Cores) ---\n", cpu_name, numProcessors);
        
        PDH_FMT_COUNTERVALUE displayValue;

        // --- MODIFIED DISPLAY LOGIC ---
        // 5. Loop through each core and print in columns.
        for (int i = 0; i < numProcessors; i++) {
            if (PdhGetFormattedCounterValue(counterHandles[i], PDH_FMT_DOUBLE, NULL, &displayValue) == ERROR_SUCCESS) {
                // Print the core usage, padded for alignment.
                printf("Core %-2d: %5.1f%%  ", i, displayValue.doubleValue);
                
                // If we've printed the last item in a row, print a newline.
                // The check `(i + 1) % COLUMNS == 0` determines the end of a row.
                if ((i + 1) % columns == 0) {
                    printf("\n");
                }
            }
        }
        
        // If the number of cores isn't a multiple of COLUMNS, the last line won't
        // have a newline. This adds it to ensure the "Average" prints correctly.
        if (numProcessors % columns != 0) {
            printf("\n");
        }

        // 6. Get and display the value for the total average.
        if (PdhGetFormattedCounterValue(counterHandles[numProcessors], PDH_FMT_DOUBLE, NULL, &displayValue) == ERROR_SUCCESS) {
            printf("---------------------------------------------\n");
            printf("Average Usage : %8.1f%%\n", displayValue.doubleValue);
        }
        Sleep(sample_rate);
    }

    // 7. Clean up resources.
    free(counterHandles);
    PdhCloseQuery(query);

    return 0;
}
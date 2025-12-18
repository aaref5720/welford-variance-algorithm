# Online Statistics Module: Welford's Algorithm

[![License](https://img.shields.io/badge/License-Academic-blue.svg)](LICENSE)
[![C Standard](https://img.shields.io/badge/C-ANSI%20C-green.svg)](https://en.wikipedia.org/wiki/ANSI_C)
[![Platform](https://img.shields.io/badge/Platform-Embedded%20%7C%20Desktop-lightgrey.svg)](README.md)

A numerically stable, memory-efficient C implementation of online statistical algorithms for embedded automotive systems. This module computes running mean, variance, and standard deviation using Welford's algorithm without storing historical data.

## Overview

Traditional batch statistics require storing all measurements and recomputing values with each new sample—impractical for resource-constrained ECUs. This implementation provides:

- **O(1) memory complexity**: Only 6 values stored regardless of dataset size
- **O(1) time per update**: Constant-time processing for deterministic real-time operation
- **Numerical stability**: Welford's algorithm prevents precision loss that affects naive variance formulas
- **Modular architecture**: Clean separation of interface, implementation, and configuration layers

## Features

- ✅ Online arithmetic mean calculation
- ✅ Welford's variance and standard deviation (numerically stable)
- ✅ Optional min/max tracking
- ✅ Configurable compile-time features
- ✅ Comprehensive error handling with return codes
- ✅ Edge case handling (n=1, identical values, large numbers)
- ✅ Full test suite with batch verification

## Mathematical Background

### Online Mean Update

The mean updates incrementally without storing previous values:

```
μₙ = μₙ₋₁ + (xₙ - μₙ₋₁) / n
```

### Welford's Variance Algorithm

Maintains a running sum of squared differences (M2):

```
δ₁ = xₙ - μₙ₋₁
μₙ = μₙ₋₁ + δ₁ / n
δ₂ = xₙ - μₙ
M2ₙ = M2ₙ₋₁ + δ₁ · δ₂
σ² = M2 / (n - 1)
```

This approach avoids the catastrophic cancellation that occurs in the naive formula `σ² = E[X²] - (E[X])²` when variance is small relative to the mean.

## Project Structure

```
online-statistics/
├── src/
│   ├── STA_OnlineStats.c       # Implementation (Welford's algorithm)
│   ├── STA_OnlineStats.h       # Public API
│   └── STA_OnlineStats_cfg.h   # Configuration options
├── test/
│   └── main.c                  # Test harness and demo
├── docs/
│   └── C-Programming.pdf       # Full case study documentation
└── README.md
```

## Quick Start

### Basic Usage

```c
#include "STA_OnlineStats.h"

int main(void) {
    STA_OnlineStats stats;
    double mean, variance, stddev;
    
    // Initialize
    STA_Init(&stats);
    
    // Process measurements
    STA_Update(&stats, 10.0);
    STA_Update(&stats, 20.0);
    STA_Update(&stats, 30.0);
    
    // Retrieve statistics
    STA_GetMean(&stats, &mean);
    STA_GetVariance(&stats, &variance);
    STA_GetStdDev(&stats, &stddev);
    
    printf("Mean: %.2f, Variance: %.2f, StdDev: %.2f\n", 
           mean, variance, stddev);
    
    return 0;
}
```

### Configuration

Edit `STA_OnlineStats_cfg.h` to enable/disable features:

```c
// Enable min/max tracking (adds 2 comparisons per update)
#define STA_ENABLE_MIN_MAX_TRACKING 1

// Enable debug output (for development only)
#define STA_ENABLE_DEBUG_OUTPUT 0
```

## API Reference

### Initialization

```c
int STA_Init(STA_OnlineStats *stats);
int STA_Reset(STA_OnlineStats *stats);
```

### Data Processing

```c
int STA_Update(STA_OnlineStats *stats, double newValue);
```

### Statistics Retrieval

```c
int STA_GetMean(STA_OnlineStats const * const stats, double *mean);
int STA_GetVariance(STA_OnlineStats const * const stats, double *variance);
int STA_GetStdDev(STA_OnlineStats const * const stats, double *stdDev);
int STA_GetMin(STA_OnlineStats const * const stats, double *min);
int STA_GetMax(STA_OnlineStats const * const stats, double *max);
int STA_GetCount(STA_OnlineStats const * const stats, uint32_t *count);
```

### Return Codes

- `E_OK` (0): Success
- `E_INVALID_PARAM` (-2): NULL pointer passed
- `E_DIV_BY_ZERO` (-3): Insufficient data (e.g., variance with n < 2)

## Building and Testing

### Compile

```bash
gcc -Wall -Wextra -std=c99 -o test_stats \
    src/STA_OnlineStats.c \
    test/main.c \
    -lm
```

### Run Tests

```bash
./test_stats
```

Expected output includes sequential processing, batch verification, and edge case tests.

## Validation Results

The implementation has been validated against batch calculations:

| n | Value | Mean | Variance | Std Dev |
|---|-------|------|----------|---------|
| 1 | 10.0  | 10.0000 | — | — |
| 2 | 20.0  | 15.0000 | 50.0000 | 7.0711 |
| 3 | 30.0  | 20.0000 | 100.0000 | 10.0000 |
| ... | ... | ... | ... | ... |

Online and batch calculations match to machine precision (< 10⁻⁹).

## Performance Characteristics

- **Memory**: 48 bytes per instance (6 doubles + 1 uint32_t)
- **Computation**: ~15 floating-point operations per update
- **Numerical Stability**: Maintains precision even with values near 10⁸

## Use Cases

- Real-time sensor data analysis in automotive ECUs
- Continuous monitoring of temperature, pressure, acceleration
- Signal quality metrics for communication systems
- Adaptive algorithms requiring running statistics
- Any embedded system with limited memory and processing power

## References

1. Welford, B.P. (1962). "Note on a method for calculating corrected sums of squares and products." *Technometrics*, 4(3), 419-420.
2. Knuth, D.E. (1997). *The Art of Computer Programming, Volume 2: Seminumerical Algorithms* (3rd ed.). Addison-Wesley.
3. Chan, T.F., Golub, G.H., & LeVeque, R.J. (1983). "Algorithms for computing the sample variance: Analysis and recommendations." *The American Statistician*, 37(3), 242-247.

## Academic Context

This project was developed as part of the course "C in Automotive Software Development" at Technische Hochschule Deggendorf, demonstrating practical application of numerical algorithms in embedded systems.

**Author**: Abdelrahman Mohamed  
**Supervisor**: Prof. Thomas Limbrunner  
**Institution**: Technische Hochschule Deggendorf, Faculty of Applied Computer Science  
**Program**: Automotive Software Engineering M.Eng.

## License

Copyright (c) 2025, Technische Hochschule Deggendorf. All rights reserved.

This is an academic project developed for educational purposes.

## Contributing

This is an academic case study. For questions or suggestions, please contact the author.

---

*For detailed mathematical derivations, numerical stability analysis, and comprehensive documentation, see the included case study document (`docs/C-Programming.pdf`).*

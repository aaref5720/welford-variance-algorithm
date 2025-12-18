
/**********************************************************************************************************************
 ***********************************************************************************************************************
 * 
 * Copyright (c) 2025, Technische Hochschule Deggendorf. All rights reserved!
 * 
 ***********************************************************************************************************************
 Component    OnlineStatistics
 Filename     main.c
 
 @brief       Simple demo and test harness for the OnlineStatistics module
 @author      Abdelrahman Mohamed
 ***********************************************************************************************************************
 * Changes
 ***********************************************************************************************************************
 Version    Date         Sign    Description
 --------   ----------   ----    -----------
 01.00.00   2025-12-07   SN      Initial version
 **********************************************************************************************************************/

#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include "STA_OnlineStats.h"

#define TEST_DATA_SIZE 10
#define EPSILON 1e-6

static const double testData[TEST_DATA_SIZE] = {
    10.0, 20.0, 30.0, 40.0, 50.0, 60.0, 70.0, 80.0, 90.0, 100.0
};

/* Forward declarations of helper functions used by the demo */
/**
 * @brief Print application header
 */
static void PrintHeader(void);

/**
 * @brief Print a horizontal separator line
 */
static void PrintSeparator(void);

/**
 * @brief Demonstrate online statistics updating and print intermediate results
 */
static void TestOnlineStatistics(void);

/**
 * @brief Verify online results against batch (offline) calculations
 */
static void VerifyWithBatchCalculation(void);

/**
 * @brief Compute arithmetic mean of an array (batch)
 *
 * @param data Pointer to data array
 * @param size Number of elements in array
 * @return Arithmetic mean (0.0 for size == 0)
 */
static double CalculateBatchMean(const double *data, uint32_t size);

/**
 * @brief Compute sample variance (batch) using N-1 denominator
 *
 * @param data Pointer to data array
 * @param size Number of elements in array
 * @return Sample variance (0.0 for size < 2)
 */
static double CalculateBatchVariance(const double *data, uint32_t size);

/**
 * @brief Test edge cases (single value, identical values, large numbers, reset)
 */
static void TestEdgeCases(void);

/**
 * @brief Program entry point for demo application
 *
 * Initializes the module, runs a set of tests and prints results to stdout.
 */
int main(void)
{
    uint8_t major = 0;
    uint8_t minor = 0;
    uint8_t patch = 0;
    
    PrintHeader();
    
    if (STA_GetVersion(&major, &minor, &patch) == E_OK)
    {
        printf("Online Statistics Module Version: %u.%u.%u\n\n", major, minor, patch);
    }
    
    PrintSeparator();
    printf("TEST 1: Online Statistics with Sequential Data\n");
    PrintSeparator();
    TestOnlineStatistics();
    
    PrintSeparator();
    printf("TEST 2: Verification with Batch Calculation\n");
    PrintSeparator();
    VerifyWithBatchCalculation();
    
    PrintSeparator();
    printf("TEST 3: Edge Cases\n");
    PrintSeparator();
    TestEdgeCases();
    
    PrintSeparator();
    printf("\nAll tests completed successfully!\n");
    printf("Press any key to exit...\n");
    getchar();
    
    return 0;
}

/**
 * @brief Print demo application header
 */
static void PrintHeader(void)
{
    printf("========================================================================\n");
    printf("  Online Statistics Demo Application\n");
    printf("  Topic 7: Variance according to Welford and Arithmetic Mean\n");
    printf("  Technische Hochschule Deggendorf\n");
    printf("========================================================================\n\n");

}

/**
 * @brief Print a separator line used in the sample output
 */
static void PrintSeparator(void)
{
    printf("------------------------------------------------------------------------\n");
}

/**
 * @brief Process `testData` sequentially using the online statistics API
 */
static void TestOnlineStatistics(void)
{
    STA_OnlineStats stats;
    int iRet = E_OK;
    uint32_t i = 0;
    double mean = 0.0;
    double variance = 0.0;
    double stdDev = 0.0;
    double min = 0.0;
    double max = 0.0;
    uint32_t count = 0;
    
    iRet = STA_Init(&stats);
    if (iRet != E_OK)
    {
        printf("ERROR: Failed to initialize statistics module\n");
        return;
    }
    
    printf("Processing %d values sequentially...\n\n", TEST_DATA_SIZE);
    printf("%-5s %-10s %-12s %-12s %-12s %-10s %-10s\n", 
           "n", "Value", "Mean", "Variance", "Std Dev", "Min", "Max");
    PrintSeparator();
    
    for (i = 0; i < TEST_DATA_SIZE; i++)
    {
        iRet = STA_Update(&stats, testData[i]);
        if (iRet != E_OK)
        {
            printf("ERROR: Failed to update statistics\n");
            continue;
        }
        
        STA_GetMean(&stats, &mean);
        STA_GetCount(&stats, &count);
        
        if (count > 1)
        {
            STA_GetVariance(&stats, &variance);
            STA_GetStdDev(&stats, &stdDev);
        }
        else
        {
            variance = 0.0;
            stdDev = 0.0;
        }
        
        STA_GetMin(&stats, &min);
        STA_GetMax(&stats, &max);
        
        printf("%-5u %-10.2f %-12.4f %-12.4f %-12.4f %-10.2f %-10.2f\n",
               count, testData[i], mean, variance, stdDev, min, max);
    }
    
    printf("\n");
    printf("Final Statistics:\n");
    printf("  Count:            %u\n", count);
    printf("  Mean:             %.4f\n", mean);
    printf("  Variance:         %.4f\n", variance);
    printf("  Std Deviation:    %.4f\n", stdDev);
    printf("  Min:              %.2f\n", min);
    printf("  Max:              %.2f\n", max);
    printf("\n");
}

/**
 * @brief Compute arithmetic mean for a data array (batch)
 */
static double CalculateBatchMean(const double *data, uint32_t size)
{
    double sum = 0.0;
    uint32_t i = 0;
    
    if (size == 0)
    {
        return 0.0;
    }
    
    for (i = 0; i < size; i++)
    {
        sum += data[i];
    }
    
    return sum / (double)size;
}

/**
 * @brief Compute sample variance (batch) using N-1 denominator
 */
static double CalculateBatchVariance(const double *data, uint32_t size)
{
    double mean = 0.0;
    double variance = 0.0;
    double sumSquaredDiff = 0.0;
    uint32_t i = 0;
    
    if (size < 2)
    {
        return 0.0;
    }
    
    mean = CalculateBatchMean(data, size);
    
    for (i = 0; i < size; i++)
    {
        double diff = data[i] - mean;
        sumSquaredDiff += diff * diff;
    }
    
    variance = sumSquaredDiff / (double)(size - 1);
    
    return variance;
}

/**
 * @brief Compare online results with batch calculations and print a summary
 */
static void VerifyWithBatchCalculation(void)
{
    STA_OnlineStats stats;
    uint32_t i = 0;
    double onlineMean = 0.0;
    double onlineVariance = 0.0;
    double batchMean = 0.0;
    double batchVariance = 0.0;
    double meanDiff = 0.0;
    double varDiff = 0.0;
    
    STA_Init(&stats);
    
    for (i = 0; i < TEST_DATA_SIZE; i++)
    {
        STA_Update(&stats, testData[i]);
    }
    
    STA_GetMean(&stats, &onlineMean);
    STA_GetVariance(&stats, &onlineVariance);
    
    batchMean = CalculateBatchMean(testData, TEST_DATA_SIZE);
    batchVariance = CalculateBatchVariance(testData, TEST_DATA_SIZE);
    
    meanDiff = fabs(onlineMean - batchMean);
    varDiff = fabs(onlineVariance - batchVariance);
    
    printf("Comparison between Online (Welford) and Batch calculation:\n\n");
    printf("%-20s %-15s %-15s %-15s\n", "Metric", "Online", "Batch", "Difference");
    PrintSeparator();
    printf("%-20s %-15.6f %-15.6f %-15.9f\n", "Mean", onlineMean, batchMean, meanDiff);
    printf("%-20s %-15.6f %-15.6f %-15.9f\n", "Variance", onlineVariance, batchVariance, varDiff);
    printf("\n");
    
    if ((meanDiff < EPSILON) && (varDiff < EPSILON))
    {
        printf("PASS: Online and batch calculations match (within epsilon = %.0e)\n", EPSILON);
    }
    else
    {
        printf("FAIL: Online and batch calculations differ\n");
    }
    printf("\n");
}

/**
 * @brief Run several edge-case tests and print results
 */
static void TestEdgeCases(void)
{
    STA_OnlineStats stats;
    double mean = 0.0;
    double variance = 0.0;
    int iRet = E_OK;
    
    printf("Edge Case 1: Single value\n");
    PrintSeparator();
    STA_Init(&stats);
    STA_Update(&stats, 42.0);
    STA_GetMean(&stats, &mean);
    iRet = STA_GetVariance(&stats, &variance);
    printf("  n=1, value=42.0\n");
    printf("  Mean: %.4f\n", mean);
    printf("  Variance: %s\n", (iRet == E_DIV_BY_ZERO) ? "undefined (n<2)" : "defined");
    printf("\n");
    
    printf("Edge Case 2: Two identical values\n");
    PrintSeparator();
    STA_Init(&stats);
    STA_Update(&stats, 50.0);
    STA_Update(&stats, 50.0);
    STA_GetMean(&stats, &mean);
    STA_GetVariance(&stats, &variance);
    printf("  n=2, values=50.0, 50.0\n");
    printf("  Mean: %.4f (expected: 50.0)\n", mean);
    printf("  Variance: %.4f (expected: 0.0)\n", variance);
    printf("\n");
    
    printf("Edge Case 3: Large values (numerical stability test)\n");
    PrintSeparator();
    STA_Init(&stats);
    STA_Update(&stats, 1e8);
    STA_Update(&stats, 1e8 + 1.0);
    STA_Update(&stats, 1e8 + 2.0);
    STA_GetMean(&stats, &mean);
    STA_GetVariance(&stats, &variance);
    printf("  n=3, values=1e8, 1e8+1, 1e8+2\n");
    printf("  Mean: %.2f (expected: ~1e8+1)\n", mean);
    printf("  Variance: %.4f (expected: ~1.0)\n", variance);
    printf("  Note: Welford's algorithm maintains numerical stability\n");
    printf("\n");
    
    printf("Edge Case 4: Reset functionality\n");
    PrintSeparator();
    STA_Update(&stats, 999.0);
    printf("  Before reset - Mean: %.4f\n", stats.mean);
    STA_Reset(&stats);
    printf("  After reset - Mean: %.4f (expected: 0.0)\n", stats.mean);
    printf("  After reset - Count: %u (expected: 0)\n", stats.count);
    printf("\n");
}
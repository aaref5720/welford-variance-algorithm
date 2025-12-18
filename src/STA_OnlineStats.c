/**********************************************************************************************************************
 ***********************************************************************************************************************
 * 
 * Copyright (c) 2025, Technische Hochschule Deggendorf. All rights reserved!
 * 
 ***********************************************************************************************************************
 Component    OnlineStatistics
 Filename     STA_OnlineStats.c
 
 @brief       Implementation of online statistics (Welford's algorithm).
 @author      Abdelrahman Mohamed
 ***********************************************************************************************************************
 * Changes
 ***********************************************************************************************************************
 Version    Date         Sign    Description
 --------   ----------   ----    -----------
 01.00.00   2025-12-07   SN      Initial version
 **********************************************************************************************************************/

#include "STA_OnlineStats.h"
#include "STA_OnlineStats_cfg.h"
#include <math.h>
#include <float.h>
#include <stdio.h>

/**
 * @brief Get module version
 * 
 * @param[out] major Major version number
 * @param[out] minor Minor version number
 * @param[out] patch Patch version number
 * 
 * @return E_OK if successful, E_INVALID_PARAM if any pointer is NULL
 */
int STA_GetVersion(uint8_t *major, uint8_t *minor, uint8_t *patch)
{
    int iRet = E_OK;
    
    if ((major == NULL) || (minor == NULL) || (patch == NULL))
    {
        iRet = E_INVALID_PARAM;
    }
    else
    {
        *major = STA_MAJOR_VERSION;
        *minor = STA_MINOR_VERSION;
        *patch = STA_PATCH_VERSION;
    }
    
    return iRet;
}

/**
 * @brief Initialize the online statistics structure to default values
 *
 * @param[out] stats Pointer to statistics structure to initialize
 * @return E_OK on success, E_INVALID_PARAM if stats is NULL
 */
int STA_Init(STA_OnlineStats *stats)
{
    int iRet = E_OK;
    
    if (stats == NULL)
    {
        iRet = E_INVALID_PARAM;
    }
    else
    {
        stats->count = 0u;
        stats->mean = 0.0;
        stats->M2 = 0.0;
        stats->variance = 0.0;
        stats->min = DBL_MAX;
        stats->max = -DBL_MAX;
    }
    
    return iRet;
}

/**
 * @brief Update statistics with a new value using Welford's algorithm
 * 
 * @param[in,out] stats Pointer to statistics structure
 * @param[in] newValue New measurement value to process
 * 
 * @return E_OK on success, E_INVALID_PARAM if stats is NULL
 */
int STA_Update(STA_OnlineStats *stats, double newValue)
{
    int iRet = E_OK;
    double delta = 0.0;
    double delta2 = 0.0;
    
    if (stats == NULL)
    {
        iRet = E_INVALID_PARAM;
    }
    else
    {
        stats->count++;
        
        delta = newValue - stats->mean;
        stats->mean = stats->mean + (delta / (double)stats->count);
        delta2 = newValue - stats->mean;
        stats->M2 = stats->M2 + (delta * delta2);
        
        if (stats->count > 1u)
        {
            stats->variance = stats->M2 / (double)(stats->count - 1u);
        }
        else
        {
            stats->variance = 0.0;
        }
        
#if (STA_ENABLE_MIN_MAX_TRACKING == 1)
        if (newValue < stats->min)
        {
            stats->min = newValue;
        }
        
        if (newValue > stats->max)
        {
            stats->max = newValue;
        }
#endif

#if (STA_ENABLE_DEBUG_OUTPUT == 1)
        printf("[STA] n=%u, x=%.4f, mean=%.4f, M2=%.4f, var=%.4f\n",
               stats->count, newValue, stats->mean, stats->M2, stats->variance);
#endif
    }
    
    return iRet;
}

/**
 * @brief Get current arithmetic mean
 * 
 * @param[in] stats Pointer to statistics structure (const)
 * @param[out] mean Pointer to store the mean value
 * 
 * @return E_OK if successful, E_INVALID_PARAM if any pointer is NULL
 */
int STA_GetMean(STA_OnlineStats const * const stats, double *mean)
{
    int iRet = E_OK;
    
    if ((stats == NULL) || (mean == NULL))
    {
        iRet = E_INVALID_PARAM;
    }
    else
    {
        *mean = stats->mean;
    }
    
    return iRet;
}

/**
 * @brief Get current sample variance
 * 
 * @param[in] stats Pointer to statistics structure (const)
 * @param[out] variance Pointer to store the variance value
 * 
 * @return E_OK if successful, E_INVALID_PARAM if pointer is NULL,
 *         E_DIV_BY_ZERO if count < 2
 */
int STA_GetVariance(STA_OnlineStats const * const stats, double *variance)
{
    int iRet = E_OK;
    
    if ((stats == NULL) || (variance == NULL))
    {
        iRet = E_INVALID_PARAM;
    }
    else if (stats->count < 2u)
    {
        iRet = E_DIV_BY_ZERO;
        *variance = 0.0;
    }
    else
    {
        *variance = stats->variance;
    }
    
    return iRet;
}

/**
 * @brief Get current sample standard deviation
 * 
 * @param[in] stats Pointer to statistics structure (const)
 * @param[out] stdDev Pointer to store the standard deviation
 * 
 * @return E_OK if successful, E_INVALID_PARAM if pointer is NULL,
 *         E_DIV_BY_ZERO if count < 2
 */
int STA_GetStdDev(STA_OnlineStats const * const stats, double *stdDev)
{
    int iRet = E_OK;
    
    if ((stats == NULL) || (stdDev == NULL))
    {
        iRet = E_INVALID_PARAM;
    }
    else if (stats->count < 2u)
    {
        iRet = E_DIV_BY_ZERO;
        *stdDev = 0.0;
    }
    else
    {
        *stdDev = sqrt(stats->variance);
    }
    
    return iRet;
}

/**
 * @brief Get minimum value
 * 
 * @param[in] stats Pointer to statistics structure (const)
 * @param[out] min Pointer to store minimum value
 * 
 * @return E_OK if successful, E_INVALID_PARAM if pointer is NULL
 */
int STA_GetMin(STA_OnlineStats const * const stats, double *min)
{
    int iRet = E_OK;
    
    if ((stats == NULL) || (min == NULL))
    {
        iRet = E_INVALID_PARAM;
    }
    else
    {
        *min = stats->min;
    }
    
    return iRet;
}

/**
 * @brief Get maximum value
 * 
 * @param[in] stats Pointer to statistics structure (const)
 * @param[out] max Pointer to store maximum value
 * 
 * @return E_OK if successful, E_INVALID_PARAM if pointer is NULL
 */
int STA_GetMax(STA_OnlineStats const * const stats, double *max)
{
    int iRet = E_OK;
    
    if ((stats == NULL) || (max == NULL))
    {
        iRet = E_INVALID_PARAM;
    }
    else
    {
        *max = stats->max;
    }
    
    return iRet;
}

/**
 * @brief Get number of processed values
 * 
 * @param[in] stats Pointer to statistics structure (const)
 * @param[out] count Pointer to store count
 * 
 * @return E_OK if successful, E_INVALID_PARAM if pointer is NULL
 */
int STA_GetCount(STA_OnlineStats const * const stats, uint32_t *count)
{
    int iRet = E_OK;
    
    if ((stats == NULL) || (count == NULL))
    {
        iRet = E_INVALID_PARAM;
    }
    else
    {
        *count = stats->count;
    }
    
    return iRet;
}

/**
 * @brief Reset statistics to initial state
 * 
 * @param[out] stats Pointer to statistics structure to reset
 * 
 * @return E_OK if successful, E_INVALID_PARAM if stats is NULL
 */
int STA_Reset(STA_OnlineStats *stats)
{
    int iRet = E_OK;
    
    iRet = STA_Init(stats);
    
    return iRet;
}
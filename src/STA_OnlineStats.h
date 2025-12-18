
/**********************************************************************************************************************
 ***********************************************************************************************************************
 * 
 * Copyright (c) 2025, Technische Hochschule Deggendorf. All rights reserved!
 * 
 ***********************************************************************************************************************
 Component    OnlineStatistics
 Filename     STA_OnlineStats.h
 
 @brief       Header file for online statistics module (Welford's algorithm)
 @author      Abdelrahman Mohamed
 ***********************************************************************************************************************
 * Changes
 ***********************************************************************************************************************
 Version    Date         Sign    Description
 --------   ----------   ----    -----------
 01.00.00   2025-12-07   SN      Initial version
 **********************************************************************************************************************/

#ifndef STA_ONLINESTATS_H
#define STA_ONLINESTATS_H

/**********************************************************************************************************************
 INCLUDES
 **********************************************************************************************************************/
#include <stdint.h>

/**********************************************************************************************************************
 MACROS
 **********************************************************************************************************************/
#define STA_MAJOR_VERSION 01u
#define STA_MINOR_VERSION 00u
#define STA_PATCH_VERSION 00u

#define E_OK     0
#define E_NOT_OK -1
#define E_INVALID_PARAM -2
#define E_DIV_BY_ZERO -3

/**********************************************************************************************************************
 TYPEDEFS
 **********************************************************************************************************************/

/**
 * @brief Structure to hold online statistics state
 */
typedef struct {
    uint32_t count;          /**< Number of values processed */
    double mean;             /**< Current arithmetic mean */
    double M2;               /**< Sum of squared differences from mean */
    double variance;         /**< Current variance (sample variance) */
    double min;              /**< Minimum value seen */
    double max;              /**< Maximum value seen */
} STA_OnlineStats;

/**********************************************************************************************************************
 FUNCTION PROTOTYPES
 **********************************************************************************************************************/

/**
 * @brief Get module version
 * 
 * @param[out] major Major version number
 * @param[out] minor Minor version number
 * @param[out] patch Patch version number
 * 
 * @return E_OK if successful
 */
int STA_GetVersion(uint8_t *major, uint8_t *minor, uint8_t *patch);

/**
 * @brief Initialize the online statistics structure
 * 
 * @param[out] stats Pointer to statistics structure to initialize
 * 
 * @return E_OK if successful, E_INVALID_PARAM if stats is NULL
 */
int STA_Init(STA_OnlineStats *stats);

/**
 * @brief Update statistics with a new value (Welford's algorithm)
 * 
 * This function updates the running mean and variance using Welford's
 * numerically stable online algorithm.
 * 
 * @param[in,out] stats Pointer to statistics structure
 * @param[in] newValue New measurement value to process
 * 
 * @return E_OK if successful, E_INVALID_PARAM if stats is NULL
 */
int STA_Update(STA_OnlineStats *stats, double newValue);

/**
 * @brief Get current arithmetic mean
 * 
 * @param[in] stats Pointer to statistics structure (const)
 * @param[out] mean Pointer to store the mean value
 * 
 * @return E_OK if successful, E_INVALID_PARAM if pointer is NULL
 */
int STA_GetMean(STA_OnlineStats const * const stats, double *mean);

/**
 * @brief Get current sample variance
 * 
 * @param[in] stats Pointer to statistics structure (const)
 * @param[out] variance Pointer to store the variance value
 * 
 * @return E_OK if successful, E_INVALID_PARAM if pointer is NULL,
 *         E_DIV_BY_ZERO if count < 2
 */
int STA_GetVariance(STA_OnlineStats const * const stats, double *variance);

/**
 * @brief Get current sample standard deviation
 * 
 * @param[in] stats Pointer to statistics structure (const)
 * @param[out] stdDev Pointer to store the standard deviation
 * 
 * @return E_OK if successful, E_INVALID_PARAM if pointer is NULL,
 *         E_DIV_BY_ZERO if count < 2
 */
int STA_GetStdDev(STA_OnlineStats const * const stats, double *stdDev);

/**
 * @brief Get minimum value
 * 
 * @param[in] stats Pointer to statistics structure (const)
 * @param[out] min Pointer to store minimum value
 * 
 * @return E_OK if successful, E_INVALID_PARAM if pointer is NULL
 */
int STA_GetMin(STA_OnlineStats const * const stats, double *min);

/**
 * @brief Get maximum value
 * 
 * @param[in] stats Pointer to statistics structure (const)
 * @param[out] max Pointer to store maximum value
 * 
 * @return E_OK if successful, E_INVALID_PARAM if pointer is NULL
 */
int STA_GetMax(STA_OnlineStats const * const stats, double *max);

/**
 * @brief Get number of processed values
 * 
 * @param[in] stats Pointer to statistics structure (const)
 * @param[out] count Pointer to store count
 * 
 * @return E_OK if successful, E_INVALID_PARAM if pointer is NULL
 */
int STA_GetCount(STA_OnlineStats const * const stats, uint32_t *count);

/**
 * @brief Reset statistics to initial state
 * 
 * @param[out] stats Pointer to statistics structure to reset
 * 
 * @return E_OK if successful, E_INVALID_PARAM if stats is NULL
 */
int STA_Reset(STA_OnlineStats *stats);

#endif /* STA_ONLINESTATS_H */

/**********************************************************************************************************************
 EOF
 **********************************************************************************************************************/
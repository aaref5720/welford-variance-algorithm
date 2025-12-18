
/**********************************************************************************************************************
 ***********************************************************************************************************************
 * 
 * Copyright (c) 2025, Technische Hochschule Deggendorf. All rights reserved!
 * 
 ***********************************************************************************************************************
 Component    OnlineStatistics
 Filename     STA_OnlineStats_cfg.h
 
 @brief       Configuration header for OnlineStatistics module
 @author      Abdelrahman Mohamed
 ***********************************************************************************************************************
 * Changes
 ***********************************************************************************************************************
 Version    Date         Sign    Description
 --------   ----------   ----    -----------
 01.00.00   2025-12-07   SN      Initial version
 **********************************************************************************************************************/

#ifndef STA_ONLINESTATS_CFG_H
#define STA_ONLINESTATS_CFG_H

/**
 * @brief Enable tracking of minimum and maximum values
 *
 * Set to 1 to update `min` and `max` in the statistics structure when
 * new samples arrive. Disable to save a couple of operations.
 */
#define STA_ENABLE_MIN_MAX_TRACKING 1

/**
 * @brief Enable debug output from module
 *
 * Set to 1 to print debug information to stdout during updates.
 */
#define STA_ENABLE_DEBUG_OUTPUT 0

/**
 * @brief Small epsilon value used for numeric comparisons in tests
 */
#define STA_EPSILON 1e-10

#endif /* STA_ONLINESTATS_CFG_H */

/**********************************************************************************************************************
 EOF
 **********************************************************************************************************************/
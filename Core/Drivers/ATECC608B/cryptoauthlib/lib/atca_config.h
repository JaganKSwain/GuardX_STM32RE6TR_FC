/* Auto-generated config file atca_config.h for STM32 */
#ifndef ATCA_CONFIG_H
#define ATCA_CONFIG_H

#include <stdlib.h>

/* Enable deprecated names like slave_address */
#define ATCA_ENABLE_DEPRECATED

/* Platform memory allocation */
#define ATCA_PLATFORM_MALLOC malloc
#define ATCA_PLATFORM_FREE free

/* Included HALS */
#define ATCA_HAL_I2C

/* Included device support */
#define ATCA_ATECC608_SUPPORT
#define ATCA_ATECC608A_SUPPORT

#define ATCA_PREPROCESSOR_WARNING 0
#define ATCA_CHECK_PARAMS_EN 1

#ifndef ATCA_POST_DELAY_MSEC
#define ATCA_POST_DELAY_MSEC 25
#endif

#define MAX_PACKET_SIZE 192U

#endif // ATCA_CONFIG_H

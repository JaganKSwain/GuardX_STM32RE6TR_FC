#ifndef ATECC608B_DRIVER_H
#define ATECC608B_DRIVER_H

#ifdef __cplusplus
extern "C" {
#endif

#include "main.h"

/* Status Codes */
typedef enum {
    ATECC_OK = 0,
    ATECC_ERROR = 1,
} ATECC_Status_t;

/* High level functions */
ATECC_Status_t ATECC608B_Init(void);
ATECC_Status_t ATECC608B_ReadSerial(uint8_t *serial_num);

#ifdef __cplusplus
}
#endif

#endif /* ATECC608B_DRIVER_H */

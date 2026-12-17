#ifndef STATUS_H
#define STATUS_H
typedef enum {
    ST_OK = 0,
    ST_PENDING = 1,          /* not an error: need more data */
    ST_ERR_ARG = -1,         /* NULL pointer or nonsense argument */
    ST_ERR_RANGE = -2,
    ST_ERR_TIMEOUT = -3,
    ST_ERR_OVERFLOW = -4,
    ST_ERR_CRC = -5,
    ST_ERR_EMPTY = -6,
    ST_ERR_BUS = -7,         /* UART line error / I2C NACK */
    ST_ERR_MODEL = -8,
    ST_TODO = -100           /* exercise not implemented yet */
} status_t;
#endif

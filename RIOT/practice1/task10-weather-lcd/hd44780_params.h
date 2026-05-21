/*
 * HD44780 16x2 pinout for Unwired Range L1 R3 (4-bit mode, RW tied to GND on LCD)
 *
 * Adjust pins to match our bench wiring / UMDK LCD module
 * Defaults use free GPIOs on the expansion header (see board.h)
 */

#ifndef HD44780_PARAMS_H
#define HD44780_PARAMS_H

#include "board.h"
#include "periph/gpio.h"
#include "hd44780.h"

#ifdef __cplusplus
extern "C" {
#endif

#define HD44780_PARAM_COLS              (16U)
#define HD44780_PARAM_ROWS              (2U)

#define HD44780_PARAM_PIN_RS            UNWD_GPIO_5
#define HD44780_PARAM_PIN_RW            GPIO_UNDEF
#define HD44780_PARAM_PIN_ENABLE        UNWD_GPIO_6
#define HD44780_PARAM_PINS_DATA         {   UNWD_GPIO_7,   \
                                            UNWD_GPIO_16,  \
                                            UNWD_GPIO_17,  \
                                            UNWD_GPIO_26,  \
                                            GPIO_UNDEF,    \
                                            GPIO_UNDEF,    \
                                            GPIO_UNDEF,    \
                                            GPIO_UNDEF }

#define HD44780_PARAMS                  {  .cols   = HD44780_PARAM_COLS,       \
                                           .rows   = HD44780_PARAM_ROWS,       \
                                           .rs     = HD44780_PARAM_PIN_RS,     \
                                           .rw     = HD44780_PARAM_PIN_RW,     \
                                           .enable = HD44780_PARAM_PIN_ENABLE, \
                                           .data   = HD44780_PARAM_PINS_DATA }

static const hd44780_params_t hd44780_params[] = { HD44780_PARAMS };

#ifdef __cplusplus
}
#endif

#endif /* HD44780_PARAMS_H */

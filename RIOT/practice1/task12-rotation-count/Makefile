APPLICATION = task12-rotation-count

BOARD ?= unwd-range-l1-r3
PROGRAMMER ?= jlink

# Minimum |g| per sample (raw LSB) to accept flip detection
MIN_MAG ?= 400

USEMODULE += lsm6ds3
USEMODULE += periph_gpio
USEMODULE += periph_i2c
USEMODULE += xtimer
USEMODULE += stdio_uart

RIOTBASE ?= $(CURDIR)/../..
DEVELHELP ?= 1
QUIET ?= 1

CFLAGS += -DMIN_MAG=$(MIN_MAG)

include $(RIOTBASE)/Makefile.include
include $(CURDIR)/../unwd-jlink.mk

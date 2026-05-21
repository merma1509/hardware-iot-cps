APPLICATION = task11-shock-accel

BOARD ?= unwd-range-l1-r3
PROGRAMMER ?= jlink

# Raw |delta| per axis above this => shock/movement (tune at demo)
THRESHOLD ?= 2500

USEMODULE += lsm6ds3
USEMODULE += periph_gpio
USEMODULE += periph_i2c
USEMODULE += xtimer
USEMODULE += stdio_uart

RIOTBASE ?= $(CURDIR)/../..
DEVELHELP ?= 1
QUIET ?= 1

CFLAGS += -DTHRESHOLD=$(THRESHOLD)

include $(RIOTBASE)/Makefile.include
include $(CURDIR)/../unwd-jlink.mk

APPLICATION = task01-lamp

BOARD ?= nucleo-l152re

# Demo mode: 1=polling, 2=IRQ+debounce, 3=blink+long press
MODE ?= 3

USEMODULE += periph_gpio
USEMODULE += periph_gpio_irq
USEMODULE += xtimer
USEMODULE += atomic_utils

RIOTBASE ?= $(CURDIR)/../..
DEVELHELP ?= 1
QUIET ?= 1

include $(RIOTBASE)/Makefile.include

CFLAGS += -DLAMP_MODE=$(MODE)

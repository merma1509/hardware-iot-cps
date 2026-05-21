APPLICATION = task08-prio-inversion

BOARD ?= nucleo-l152re

USEMODULE += fmt

ENABLE_INHERITANCE ?= 1
ifneq ($(ENABLE_INHERITANCE),0)
  USEMODULE += core_mutex_priority_inheritance
endif

ifneq ($(RIOT_CI_BUILD),1)
  FANCY ?= 1
else
  FANCY ?= 0
endif

RIOTBASE ?= $(CURDIR)/../..
DEVELHELP ?= 1
QUIET ?= 1

include $(RIOTBASE)/Makefile.include

CFLAGS += -DFANCY=$(FANCY)
CFLAGS += -DTHREAD_STACKSIZE_MAIN=THREAD_STACKSIZE_SMALL
CFLAGS += -DENABLE_INHERITANCE=$(ENABLE_INHERITANCE)

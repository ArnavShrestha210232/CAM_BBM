include $(APPDIR)/Make.defs

PROGNAME  = launcher
PRIORITY  = 100
STACKSIZE = 4096
MODULE    = $(CONFIG_EXAMPLES_CAMERA_LAUNCHER)

MAINSRC = launcher.c
CFLAGS += -I$(APPDIR)/examples/camera_MSN2
CFLAGS += ${INCDIR_PREFIX}$(TOPDIR)$(DELIM)arch$(DELIM)arm$(DELIM)src$(DELIM)stm32
CFLAGS += ${INCDIR_PREFIX}$(TOPDIR)$(DELIM)arch$(DELIM)arm$(DELIM)src$(DELIM)common
include $(APPDIR)/Application.mk

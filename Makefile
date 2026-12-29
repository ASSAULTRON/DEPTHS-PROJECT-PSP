TARGET = depths
OBJS = src/main.o src/worldgen.o

INCDIR =
CFLAGS = -O2 -G0 -Wall -Wextra
CXXFLAGS = $(CFLAGS)
ASFLAGS = $(CFLAGS)

LIBS = -lpspdebug -lpspdisplay -lpspctrl -lpspkernel

EXTRA_TARGETS = EBOOT.PBP
PSP_EBOOT_TITLE = DEPTHS - PSP Survival Project
BUILD_PRX = 1

include $(PSPSDK)/lib/build.mak

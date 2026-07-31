#==============================================================================
# dir, var Initial Setting
#==============================================================================

ifdef DEBUG
MODE = debug
else
MODE = release
endif


DLIB = $(DSDK)/gp/gplibads/$(MODE)
DINC = $(DSDK)/gp


# libs for link
LIB = $(DLIB)/gpfont.a $(DLIB)/gpfont16.a $(DLIB)/gpfont8.a \
	$(DLIB)/gpgraphic.a $(DLIB)/gpgraphic16.a $(DLIB)/gpgraphic8.a \
	$(DLIB)/gpmem.a $(DLIB)/gpnet.a $(DLIB)/gpos.a $(DLIB)/gpsound.a \
	$(DLIB)/gpstdio.a $(DLIB)/gpstdlib.a \


# includes for c-complie
INC = -I"$(DINC)/src/target" \
	-I"$(DINC)/gplibads/$(MODE)" \
	-I"$(DINC)/gplibads/gp_entry_Data/$(MODE)/ObjectCode" \
	-I"$(DINC)/include" \
	-I"$(DSRC)"


# precomplied objects
INIT_O = $(DSDK)/gp/gplibads/gp_entry_Data/$(MODE)/ObjectCode/init.o
OBJBASE  = $(INIT_O) $(DOBJ)/gpstart.o $(DOBJ)/user_init.o


# premaked(?) sources
GPSTART_C = $(DSDK)/gp/src/target/gpstart.c
USER_INIT_S = $(DSDK)/gp/src/target/user_init.s



ELF = $(PRGNAME).elf
GXB = $(PRGNAME).gxb
GXF = $(PRGNAME).gxf
FXE = $(PRGNAME).fxe


#==============================================================================
# Compiler, Linker Setting
#==============================================================================

## C Compiler 설정
ifdef DEBUG
CCOPTION = -c -O2 -cpu ARM9TDMI -DGP_DBG=1 -Otime -Wb -zc
ADSCC = zarmcc $(CCOPTION) $(INC) -o
else
CCOPTION = -c -O2 -cpu ARM9TDMI -DGP_DBG=0 -Otime -Wb -zc
ADSCC = zarmcc $(CCOPTION) $(INC) -o
endif


## ASM Compiler 설정
ifdef DEBUG
ACOPTION = -PD "GP_DBG SETL {TRUE}" -cpu ARM9TDMI -fpu None -g 
ADSAC =	zarmasm $(ACOPTION) 
else
ACOPTION = -PD "GP_DBG SETL {FALSE}" -cpu ARM9TDMI -fpu None -g 
ADSAC =	zarmasm $(ACOPTION) 
endif


## Linker 설정
LOPTION = -info totals -strict -remove -scan \
	-ro-base $(ROBASE) -rw-base $(RWBASE) \
	-first "init.o(init)" -entry "init.o(init)"
ADSLINK = zarmlink $(LOPTION) $(LIB) -output


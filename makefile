
#==============================================================================
# dir, var setting
#==============================================================================

# MakeFile Manager를 사용하지 않고 직접적인 수정을 원하면 주석처리 하기 바람.
USEMANAGER=1

# 디버깅을 위한 설정. 시도도 안해놨음 건드리지 말것. 
#DEBUG=1

#디렉토리 설정
DSDK = C:/gpsdk
DOBJ = obj
DSRC = src
DMAK = mak

#나머지 기본설정
include mak/makeinit.mak



#==============================================================================
# 
#==============================================================================


# Manager를 사용할 경우
ifdef USEMANAGER
include zmakfile.mak
# Manager를 사용하지 않을 경우
else
##@@수정(1): 확장자 제외한 파일명, 제목, 제작자(?), 아이콘 파일(32x32x8,bmp)
PRGNAME = _gpApp
TITLE = "Title"
AUTHOR = "Name"
ICON = "c:\gpsdk\icon_bumzz.bmp"
endif



# Manager를 사용할 경우
ifdef USEMANAGER
include zmakobj.mak
# Manager를 사용하지 않을 경우
else
##@@수정(2): Link 해야할 Object 리스트 추가
## 한줄넘어갈 때마다 '\' 넣어주어야 함. '\' 뒤에 공백절대 안됨
OBJ = $(OBJBASE) \
	$(DOBJ)/gpmain.o \
	$(DOBJ)/img_background.o \
	$(DOBJ)/img_sprite.o
endif


##@@수정(3): ARM9 CPU 메모리 설정
ROBASE = 0x0C000000
RWBASE = 0x0C100000
#RWBASE = 0x0C800000


#==============================================================================
# Compiler, Linker Setting
#==============================================================================
include mak/makecc.mak



#==============================================================================
# Link
#==============================================================================

$(PRGNAME)	: $(OBJ)
	@mak\msg Linking... 'ELF'
	$(ADSLINK) $(ELF) $(OBJ)


#==============================================================================
# Complie - 사용자 정의 
#==============================================================================

# Manager를 사용할 경우
ifdef USEMANAGER
include zmakcc.mak
# Manager를 사용하지 않을 경우
else
##@@수정(4): Complie 해야할 C Source 리스트 추가, 
## 아래와 같은 경우는 gpmain.c -> gpmain.o
$(DOBJ)/gpmain.o	: $(DSRC)/gpmain.c 
	@mak\msg Compiling... [User] $<
	$(ADSCC) $@ $<
$(DOBJ)/img_background.o	: $(DSRC)/img_background.c 
	@mak\msg Compiling... [User] $<
	$(ADSCC) $@ $<
$(DOBJ)/img_sprite.o	: $(DSRC)/img_sprite.c 
	@mak\msg Compiling... [User] $<
	$(ADSCC) $@ $<
endif


#==============================================================================
# Complie - GP32 Core
#==============================================================================
include mak/makecore.mak



#==============================================================================
# Build ALL : Link -> 'ELF' -> 'AXF/GXB'
#==============================================================================
all	: $(PRGNAME) gxb rungxb
	@mak\msg All Done !!!


#==============================================================================
# Convert 'ELF' --> 'GXB/AXF'
# Convert 'GXB/AXF' --> 'GXF'
# Convert 'GXB/AXF' --> 'FXE'
# Clean Object & Target
# Execute Emulator + Run .gxb, .fxe File
#==============================================================================
include mak/makeutil.mak


#==============================================================================
# Convert 'ELF' --> 'GXB/AXF'
#==============================================================================
gxb	: 
	@mak\msg Converting... 'ELF' to 'GXB/AXF'
	zfromelf -bin -output $(GXB) $(ELF)


# 아무리봐도 필요없을것 같아 기본옵션에서 삭제
#==============================================================================
# Convert 'GXB/AXF' --> 'GXF'
#==============================================================================
gxf	:
	@mak\msg Converting... 'GXB/AXF' to 'GXF'
	axf2gxf $(GXB) $(GXF)


# 버그가 존재하는 것 같아 기본옵션에선 삭제
#==============================================================================
# Convert 'GXB/AXF' --> 'FXE'
#==============================================================================
fxe	:
	@mak\msg Converting... 'GXB/AXF' to 'FXE'
	b2fxec -t $(TITLE) -a $(AUTHOR) -b $(ICON) $(GXB) $(FXE)


#==============================================================================
# Clean Object & Target
#==============================================================================
clean	:
	@mak\msg Clean OBJ/TARGET
	echo y|del $(DOBJ)\*.o
	echo y|del $(ELF)
	echo y|del $(GXB)
	echo y|del $(GXF)
	echo y|del $(FXE)

#==============================================================================
# Executable Emulator & Run
#==============================================================================

rungxb	:
	@mak\msg Execute_Emulator_and_Run_GXB_File
	$(DSDK)\geepee32\geepee32 /GXB=$(GXB) /RUN /NOSPLASH

runfxe	:
	@mak\msg Execute_Emulator_and_Run_FXE_File
	$(DSDK)\geepee32\geepee32 /FXE=$(FXE) /RUN /NOSPLASH

#==============================================================================
# Complie - GP32 Core
#==============================================================================

$(DOBJ)/gpstart.o	: $(GPSTART_C)
	@mak\msg Compiling... [GP-Core] $<
	$(ADSCC) $@ $<

$(DOBJ)/user_init.o	: $(USER_INIT_S)
	@mak\msg Compiling... [GP-Core] $<
	$(ADSAC) $< -o $@



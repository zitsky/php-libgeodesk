libgeodesk.la: $(SHARED_LIBTOOL_OBJECTS)
	$(LIBTOOL) --mode=link $(CC) $(COMMON_FLAGS) $(CFLAGS_CLEAN) $(EXTRA_CFLAGS) $(SHARED_LIBTOOL_FLAGS) \
		-o $@ -export-dynamic -avoid-version -prefer-pic -module -rpath $(phplibdir) \
		$(EXTRA_LDFLAGS) $(SHARED_LIBTOOL_OBJECTS) $(LIBGEODESK_SHARED_LIBADD)


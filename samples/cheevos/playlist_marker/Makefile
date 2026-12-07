include ../../sample_objdir.mk

# cheevos/cheevos_playlist.c's fingerprinting, marked sets and cache
# files, linked with the vendored rcheevos and libretro-common; the
# frontend surface the file also reaches (settings, tasks, HTTP,
# playlists) is stubbed in stubs.c, where those tests never call it, and
# faked in scan_test.c, which drives the scan task by hand.
#    make && make check
REPO_ROOT := ../../..
RC        := $(REPO_ROOT)/deps/rcheevos
LRC       := $(REPO_ROOT)/libretro-common

# scan_test fakes the frontend itself; the others link stubs.c, whose
# frontend stubs abort if called
STUBBED := hash_test marked_set_test cache_test
TESTS   := $(STUBBED) scan_test

COMMON := $(REPO_ROOT)/cheevos/cheevos_playlist.c \
   $(RC)/src/rapi/rc_api_common.c \
   $(RC)/src/rapi/rc_api_info.c \
   $(RC)/src/rapi/rc_api_user.c \
   $(RC)/src/rhash/hash.c \
   $(RC)/src/rhash/hash_disc.c \
   $(RC)/src/rhash/hash_encrypted.c \
   $(RC)/src/rhash/hash_rom.c \
   $(RC)/src/rhash/hash_zip.c \
   $(RC)/src/rhash/cdreader.c \
   $(RC)/src/rc_util.c \
   $(RC)/src/rc_compat.c \
   $(wildcard $(RC)/src/rcheevos/*.c) \
   $(REPO_ROOT)/cheevos/cheevos_aes.c \
   $(LRC)/crypto/crypto.c \
   $(LRC)/utils/md5.c \
   $(LRC)/formats/json/rjson.c \
   $(LRC)/file/archive_file.c \
   $(LRC)/file/archive_file_zlib.c \
   $(LRC)/streams/trans_stream.c \
   $(LRC)/streams/trans_stream_zlib.c \
   $(LRC)/streams/trans_stream_pipe.c \
   $(LRC)/streams/trans_stream_deflate.c \
   $(LRC)/encodings/encoding_deflate.c \
   $(LRC)/streams/file_stream.c \
   $(LRC)/vfs/vfs_implementation.c \
   $(LRC)/file/file_path.c \
   $(LRC)/file/file_path_io.c \
   $(LRC)/file/retro_dirent.c \
   $(LRC)/lists/dir_list.c \
   $(LRC)/lists/string_list.c \
   $(LRC)/string/stdstring.c \
   $(LRC)/string/rstrtod.c \
   $(LRC)/encodings/encoding_utf.c \
   $(LRC)/encodings/encoding_crc32.c \
   $(LRC)/compat/compat_strl.c \
   $(LRC)/compat/compat_strcasestr.c \
   $(LRC)/compat/compat_posix_string.c \
   $(LRC)/compat/fopen_utf8.c \
   $(LRC)/features/features_cpu.c \
   $(LRC)/time/rtime.c \
   $(LRC)/rthreads/rthreads.c

COMMON_OBJS := $(call sample_objs,$(COMMON:.c=.o))

CFLAGS  += -Wall -std=gnu99 -g1 -O1 \
           -DRARCH_INTERNAL -DHAVE_CHEEVOS -DHAVE_COMPRESSION -DHAVE_ZLIB \
           -DHAVE_THREADS -DHAVE_NETWORKING -DRC_CLIENT_SUPPORTS_HASH -DCRYPTO_AES_ONLY \
           -I$(REPO_ROOT) -I$(LRC)/include -I$(REPO_ROOT)/deps \
           -I$(RC)/include
LDFLAGS += -lz -lm -lpthread

CFLAGS  += $(EXTRA_CFLAGS)

ifneq ($(SANITIZER),)
   CFLAGS  := -fsanitize=$(SANITIZER) -fno-omit-frame-pointer $(CFLAGS)
   LDFLAGS := -fsanitize=$(SANITIZER) $(LDFLAGS)
endif
ifneq ($(findstring undefined,$(SANITIZER)),)
   CFLAGS  += -fno-sanitize-recover=undefined
   LDFLAGS += -fno-sanitize-recover=undefined
endif

all: $(TESTS)

$(STUBBED): %: %.o stubs.o $(COMMON_OBJS)
	$(CC) -o $@ $^ $(LDFLAGS)

scan_test: %: %.o $(COMMON_OBJS)
	$(CC) -o $@ $^ $(LDFLAGS)

# hash_test fails one allocation on purpose (see __wrap_realloc there)
hash_test: LDFLAGS += -Wl,--wrap=realloc

%.o: %.c
	$(CC) -c -o $@ $< $(CFLAGS)

$(SAMPLE_OBJDIR)/%.o: $$(call sample_src,$$*).c
	@mkdir -p $(@D)
	$(CC) -c -o $@ $< $(CFLAGS)

# Each test takes a scratch directory it may fill
check: $(TESTS)
	@dir=$$(mktemp -d) && for t in $(TESTS); do ./$$t "$$dir" || exit 1; done; rm -rf "$$dir"

clean:
	rm -rf $(SAMPLE_OBJDIR)
	rm -f $(TESTS) $(TESTS:=.o) stubs.o

.PHONY: all check clean

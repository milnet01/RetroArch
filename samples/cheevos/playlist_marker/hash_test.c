/* INV-1: the hash recorded for a playlist entry is the one a game load
 * computes. A zipped Mega Drive image in a Mega Drive playlist must be
 * hashed as its member (RetroArch extracts it for the core, and the
 * load hashes what it extracted), not as an arcade file name. */
#include <stdint.h>

#include <encodings/crc32.h>
#include <rc_consoles.h>
#include <rc_hash.h>

#include "../../../cheevos/cheevos_playlist.h"
#include "test_common.h"

#define ROM_SIZE (256 * 1024)

static void put16(uint8_t **p, unsigned v)
{
   (*p)[0] = (uint8_t)v;
   (*p)[1] = (uint8_t)(v >> 8);
   *p     += 2;
}

static void put32(uint8_t **p, uint32_t v)
{
   put16(p, v & 0xFFFF);
   put16(p, v >> 16);
}

/* A zip of stored (uncompressed) members */
static void write_zip(const char *path, const char **names,
      const uint8_t **datas, const size_t *lens, unsigned count)
{
   size_t total = 1024;
   unsigned i;
   uint8_t *zip, *p, *cd;
   uint32_t offsets[8], crcs[8], cd_offset;

   for (i = 0; i < count; i++)
      total += lens[i] + 2 * (64 + strlen(names[i]));
   p = zip = (uint8_t*)malloc(total);

   for (i = 0; i < count; i++)
   {
      size_t name_len = strlen(names[i]);
      crcs[i]         = encoding_crc32(0, datas[i], lens[i]);
      offsets[i]      = (uint32_t)(p - zip);
      put32(&p, 0x04034b50);
      put16(&p, 20); put16(&p, 0); put16(&p, 0);  /* version, flags, stored */
      put16(&p, 0);  put16(&p, 0x21);             /* time, date */
      put32(&p, crcs[i]);
      put32(&p, (uint32_t)lens[i]); put32(&p, (uint32_t)lens[i]);
      put16(&p, (unsigned)name_len); put16(&p, 0);
      memcpy(p, names[i], name_len); p += name_len;
      memcpy(p, datas[i], lens[i]);  p += lens[i];
   }
   cd_offset = (uint32_t)(p - zip);
   cd        = p;
   for (i = 0; i < count; i++)
   {
      size_t name_len = strlen(names[i]);
      put32(&p, 0x02014b50);
      put16(&p, 20); put16(&p, 20); put16(&p, 0); put16(&p, 0);
      put16(&p, 0);  put16(&p, 0x21);
      put32(&p, crcs[i]);
      put32(&p, (uint32_t)lens[i]); put32(&p, (uint32_t)lens[i]);
      put16(&p, (unsigned)name_len); put16(&p, 0); put16(&p, 0);
      put16(&p, 0); put16(&p, 0); put32(&p, 0);
      put32(&p, offsets[i]);
      memcpy(p, names[i], name_len); p += name_len;
   }
   {
      uint32_t cd_size = (uint32_t)(p - cd);
      put32(&p, 0x06054b50);
      put16(&p, 0); put16(&p, 0);
      put16(&p, count); put16(&p, count);
      put32(&p, cd_size); put32(&p, cd_offset);
      put16(&p, 0);
   }
   test_write(path, zip, (size_t)(p - zip));
   free(zip);
}

/* hash_test links with -Wl,--wrap=realloc. When armed, the first
 * allocation of a hash list (realloc(NULL, 4 hashes), in
 * rcheevos_pl_hashes_add) fails, as it would out of memory. */
static int fail_hash_list_alloc;
void *__real_realloc(void *ptr, size_t size);
void *__wrap_realloc(void *ptr, size_t size)
{
   if (     fail_hash_list_alloc
         && !ptr
         && size == 4 * sizeof(rcheevos_pl_hash_t))
      return NULL;
   return __real_realloc(ptr, size);
}

/* A file reader that opens nothing, as a CISO or RVZ reader opens no
 * text file */
static void *broken_open(const char *path)
{
   (void)path;
   return NULL;
}

static int has_pair(const rcheevos_pl_hash_t *hashes, unsigned count,
      uint32_t console_id, const char *hash)
{
   unsigned i;
   for (i = 0; i < count; i++)
      if (hashes[i].console_id == console_id && !strcmp(hashes[i].hash, hash))
         return 1;
   return 0;
}

int main(int argc, char **argv)
{
   char zip_path[1024], member_path[1100], rom_path[1024], missing[1024];
   char expected[33], arcade[33];
   const char *names[2];
   const uint8_t *datas[2];
   size_t lens[2];
   uint8_t *rom;
   rcheevos_pl_hash_t *hashes = NULL;
   unsigned count             = 0;
   uint32_t md;
   unsigned i;
   const char *readme = "not a game";
   rc_hash_iterator_t iterator;

   if (argc < 2)
   {
      printf("usage: %s <scratch dir>\n", argv[0]);
      return 2;
   }

   /* A generated Mega Drive image, never a commercial ROM */
   rom = (uint8_t*)malloc(ROM_SIZE);
   for (i = 0; i < ROM_SIZE; i++)
      rom[i] = (uint8_t)((i * 2654435761u) >> 24);
   memcpy(rom + 0x100, "SEGA MEGA DRIVE ", 16);
   rc_hash_generate_from_buffer(expected, RC_CONSOLE_MEGA_DRIVE, rom, ROM_SIZE);

   snprintf(zip_path, sizeof(zip_path), "%s/game.zip", argv[1]);
   snprintf(rom_path, sizeof(rom_path), "%s/game.md", argv[1]);
   snprintf(missing, sizeof(missing), "%s/missing.md", argv[1]);
   snprintf(member_path, sizeof(member_path), "%s#game.md", zip_path);
   /* The readme sorts first; the core's extensions pass it over */
   names[0] = "a_readme.txt"; datas[0] = (const uint8_t*)readme; lens[0] = strlen(readme);
   names[1] = "game.md";      datas[1] = rom;                    lens[1] = ROM_SIZE;
   write_zip(zip_path, names, datas, lens, 2);
   test_write(rom_path, rom, ROM_SIZE);

   md = rcheevos_playlist_console_for_system("Sega - Mega Drive - Genesis");
   CHECK(md == RC_CONSOLE_MEGA_DRIVE, "the Mega Drive playlist maps to RC_CONSOLE_MEGA_DRIVE");
   CHECK(rcheevos_playlist_console_for_system("Not A System") == RC_CONSOLE_UNKNOWN,
         "an unlisted system is RC_CONSOLE_UNKNOWN");

   CHECK(rcheevos_playlist_hash_content(zip_path, md, "md|bin|gen", &hashes, &count),
         "a zipped Mega Drive game is readable");
   CHECK(count == 1 && has_pair(hashes, count, RC_CONSOLE_MEGA_DRIVE, expected),
         "INV-1: the zip records the unzipped image's Mega Drive hash, and only it");
   free(hashes);

   CHECK(rcheevos_playlist_hash_content(member_path, md, NULL, &hashes, &count),
         "a zip#member entry is readable");
   CHECK(count == 1 && has_pair(hashes, count, RC_CONSOLE_MEGA_DRIVE, expected),
         "INV-1: a zip#member entry records the member's hash");
   free(hashes);

   CHECK(rcheevos_playlist_hash_content(rom_path, md, NULL, &hashes, &count),
         "a plain Mega Drive file is readable");
   CHECK(count == 1 && has_pair(hashes, count, RC_CONSOLE_MEGA_DRIVE, expected),
         "INV-1: a plain file records its whole-file hash");
   free(hashes);

   /* Unmapped: every candidate of the archive and of its member */
   rc_hash_initialize_iterator(&iterator, zip_path, NULL, 0);
   rc_hash_generate(arcade, RC_CONSOLE_ARCADE, &iterator);
   rc_hash_destroy_iterator(&iterator);
   CHECK(rcheevos_playlist_hash_content(zip_path, RC_CONSOLE_UNKNOWN, "md", &hashes, &count)
         && has_pair(hashes, count, RC_CONSOLE_MEGA_DRIVE, expected)
         && has_pair(hashes, count, RC_CONSOLE_ARCADE, arcade),
         "unmapped: the member's and the archive's candidate hashes are kept");
   free(hashes);

   CHECK(rcheevos_playlist_hash_content(zip_path, RC_CONSOLE_ARCADE, NULL, &hashes, &count)
         && count == 1 && has_pair(hashes, count, RC_CONSOLE_ARCADE, arcade),
         "arcade: the file name hash alone");
   free(hashes);

   CHECK(!rcheevos_playlist_hash_content(missing, md, NULL, &hashes, &count)
         && count == 0 && hashes == NULL,
         "a missing file is unreadable, with no hashes");

   /* A hash lost to out of memory: no record, so the entry is tried
    * again on the next scan rather than cached unmarked */
   fail_hash_list_alloc = 1;
   hashes = NULL;
   CHECK(!rcheevos_playlist_hash_content(rom_path, md, NULL, &hashes, &count)
         && count == 0 && hashes == NULL,
         "a hash that cannot be stored makes the file unreadable this time");
   fail_hash_list_alloc = 0;
   free(hashes);

   /* A game load leaves its file reader as rc_hash's global one. A
    * scan's .m3u is still read with the iterator's own readers: rc_hash
    * reads the .m3u on the first rc_hash_iterate, after they are set. */
   {
      char m3u_path[1100];
      struct rc_hash_filereader broken;
      memset(&broken, 0, sizeof(broken));
      broken.open = broken_open;
      snprintf(m3u_path, sizeof(m3u_path), "%s/game.m3u", argv[1]);
      test_write_str(m3u_path, "game.md\n");
      rc_hash_init_custom_filereader(&broken);
      CHECK(rcheevos_playlist_hash_content(m3u_path, md, NULL, &hashes, &count)
            && count == 1 && has_pair(hashes, count, RC_CONSOLE_MEGA_DRIVE, expected),
            "INV-1: an .m3u is read with the scan's readers, not a load's global one");
      rc_hash_init_custom_filereader(NULL);
      free(hashes);
      remove(m3u_path);
   }

   remove(zip_path);
   remove(rom_path);
   free(rom);
   return test_end("hash_test");
}

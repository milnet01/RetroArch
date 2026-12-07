/* INV-9: a cache file that is truncated, malformed, of another version
 * or of another user loads as empty, without a crash, and the next
 * save writes a valid file. */
#include <stdint.h>

#include "../../../cheevos/cheevos_playlist.h"
#include "test_common.h"

#define HASH_A "0123456789abcdef0123456789abcdef"
#define HASH_B "fedcba9876543210fedcba9876543210"

static char *read_all(const char *path, size_t *len)
{
   char *buf;
   long size;
   FILE *f = fopen(path, "rb");
   if (!f)
      return NULL;
   fseek(f, 0, SEEK_END);
   size = ftell(f);
   fseek(f, 0, SEEK_SET);
   buf = (char*)malloc((size_t)size + 1);
   *len = fread(buf, 1, (size_t)size, f);
   buf[*len] = '\0';
   fclose(f);
   return buf;
}

static int set_loads_empty(const char *file, const char *user)
{
   rcheevos_pl_set_t set;
   int ok = !rcheevos_playlist_set_load(file, user, &set)
         && set.count == 0 && set.hashes == NULL;
   rcheevos_playlist_set_free(&set);
   return ok;
}

static int records_load_empty(const char *file)
{
   rcheevos_pl_records_t records;
   int ok = !rcheevos_playlist_records_load(file, &records)
         && records.count == 0 && records.list == NULL;
   rcheevos_playlist_records_free(&records);
   return ok;
}

static void test_console_files(const char *dir)
{
   char file[1024];
   char hashes[2][33];
   rcheevos_pl_set_t set, loaded;
   size_t len;
   char *text;

   snprintf(file, sizeof(file), "%s/consoles/3.json", dir);
   memcpy(hashes[0], HASH_A, 33);
   memcpy(hashes[1], HASH_B, 33);
   set.hashes  = hashes;
   set.count   = 2;
   set.fetched = 1764500000;
   CHECK(rcheevos_playlist_set_save(file, "Player", &set),
         "a console set saves (its directory is created)");
   CHECK(rcheevos_playlist_set_load(file, "player", &loaded)
         && loaded.count == 2 && loaded.fetched == 1764500000
         && rcheevos_playlist_set_has(&loaded, HASH_A)
         && rcheevos_playlist_set_has(&loaded, HASH_B),
         "it loads back whole (user names compare without case)");
   rcheevos_playlist_set_free(&loaded);

   CHECK(set_loads_empty(file, "someone_else"), "INV-9: another user's set loads empty");

   text = read_all(file, &len);
   test_write(file, text, len / 2);
   CHECK(set_loads_empty(file, "Player"), "INV-9: a truncated set loads empty");
   free(text);

   test_write_str(file, "{\"version\":2,\"fetched\":1,\"user\":\"Player\",\"hashes\":[]}");
   CHECK(set_loads_empty(file, "Player"), "INV-9: version 2 loads empty");

   test_write_str(file, "{\"version\":1,\"fetched\":1,\"user\":\"Player\",\"hashes\":[\"abc\"]}");
   CHECK(set_loads_empty(file, "Player"), "INV-9: a short hash loads empty");

   test_write_str(file, "{\"version\":1,\"fetched\":\"soon\",\"user\":\"Player\",\"hashes\":[]}");
   CHECK(set_loads_empty(file, "Player"), "INV-9: a string where a number belongs loads empty");

   test_write_str(file, "{\"version\":1,\"user\":\"Player\",\"hashes\":[]}");
   CHECK(set_loads_empty(file, "Player"), "INV-9: a missing field loads empty");

   test_write_str(file, "\x01\x02 not json {{{");
   CHECK(set_loads_empty(file, "Player"), "INV-9: garbage loads empty");

   test_write_str(file, "{\"version\":1,\"fetched\":1,\"user\":\"Player\",\"hashes\":[]} trailing");
   CHECK(set_loads_empty(file, "Player"), "INV-9: trailing data loads empty");

   CHECK(rcheevos_playlist_set_save(file, "Player", &set)
         && rcheevos_playlist_set_load(file, "Player", &loaded)
         && loaded.count == 2,
         "INV-9: the next save writes a valid set");
   rcheevos_playlist_set_free(&loaded);
}

static void test_entries_files(const char *dir)
{
   char file[1024];
   rcheevos_pl_records_t records, loaded;
   rcheevos_pl_hash_t *hashes;
   const rcheevos_pl_record_t *record;
   size_t len;
   char *text;
   const char *odd_path = "/roms/Odd \"name\" \\ caf\xc3\xa9.md";

   snprintf(file, sizeof(file), "%s/entries/Sega - Mega Drive - Genesis.lpl.json", dir);
   memset(&records, 0, sizeof(records));
   hashes = (rcheevos_pl_hash_t*)calloc(2, sizeof(*hashes));
   hashes[0].console_id = 1;
   memcpy(hashes[0].hash, HASH_A, 33);
   hashes[1].console_id = 27;
   memcpy(hashes[1].hash, HASH_B, 33);
   rcheevos_playlist_records_add(&records, odd_path, 262144, 1764400000, hashes, 2);
   rcheevos_playlist_records_add(&records, "/roms/none.md", 10, -1, NULL, 0);
   CHECK(records.count == 2, "two records added");
   CHECK(rcheevos_playlist_records_save(file, &records), "an entries file saves");

   CHECK(rcheevos_playlist_records_load(file, &loaded) && loaded.count == 2,
         "it loads back with both records");
   record = rcheevos_playlist_records_find(&loaded, odd_path);
   CHECK(record && record->size == 262144 && record->mtime == 1764400000
         && record->count == 2
         && record->hashes[0].console_id == 1 && !strcmp(record->hashes[0].hash, HASH_A)
         && record->hashes[1].console_id == 27 && !strcmp(record->hashes[1].hash, HASH_B),
         "a path with quotes, a backslash and UTF-8 keeps its size, mtime and hashes");
   record = rcheevos_playlist_records_find(&loaded, "/roms/none.md");
   CHECK(record && record->count == 0 && record->mtime == -1,
         "a record with no hashes and a negative mtime survives");
   rcheevos_playlist_records_free(&loaded);

   text = read_all(file, &len);
   test_write(file, text, len - 4);
   CHECK(records_load_empty(file), "INV-9: a truncated entries file loads empty");
   free(text);

   test_write_str(file, "{\"version\":3,\"entries\":{}}");
   CHECK(records_load_empty(file), "INV-9: version 3 loads empty");

   test_write_str(file, "{\"version\":1,\"entries\":{\"/a.md\":{\"size\":\"big\",\"mtime\":1,\"hashes\":[]}}}");
   CHECK(records_load_empty(file), "INV-9: a string size loads empty");

   test_write_str(file, "{\"version\":1,\"entries\":{\"/a.md\":{\"size\":1,\"mtime\":1,\"hashes\":[[999,\"" HASH_A "\"]]}}}");
   CHECK(records_load_empty(file), "INV-9: a console id out of range loads empty");

   test_write_str(file, "{\"version\":1,\"entries\":{\"/a.md\":{\"size\":1,\"mtime\":1,\"hashes\":[[1,\"" HASH_A "\",5]]}}}");
   CHECK(records_load_empty(file), "INV-9: a hash pair of three items loads empty");

   test_write_str(file, "{\"version\":1,\"entries\":{\"/a.md\":{\"size\":1.5,\"mtime\":1,\"hashes\":[]}}}");
   CHECK(records_load_empty(file), "INV-9: a fractional size loads empty");

   test_write_str(file, "{\"version\":1,\"entries\":[]}");
   CHECK(records_load_empty(file), "INV-9: entries of the wrong type load empty");

   test_write_str(file, "{\"entries\":{}}");
   CHECK(records_load_empty(file), "INV-9: no version loads empty");

   CHECK(records_load_empty("/nonexistent/dir/file.json"), "a missing file loads empty");

   CHECK(rcheevos_playlist_records_save(file, &records)
         && rcheevos_playlist_records_load(file, &loaded) && loaded.count == 2,
         "INV-9: the next save writes a valid entries file");
   rcheevos_playlist_records_free(&loaded);
   rcheevos_playlist_records_free(&records);
}

/* §4.5: a path's bytes are kept as they are (a legacy playlist can hold
 * a Latin-1 name, which is not UTF-8), and a pair whose console id the
 * reader refuses is not written, so the rest of the file still loads */
static void test_entries_kept(const char *dir)
{
   char file[1024];
   rcheevos_pl_records_t records, loaded;
   rcheevos_pl_hash_t *hashes;
   const rcheevos_pl_record_t *record = NULL;
   const char *latin1 = "/roms/caf\xe9.md";

   snprintf(file, sizeof(file), "%s/entries/kept.json", dir);
   memset(&records, 0, sizeof(records));
   rcheevos_playlist_records_add(&records, latin1, 10, 1, NULL, 0);
   CHECK(rcheevos_playlist_records_save(file, &records)
         && rcheevos_playlist_records_load(file, &loaded)
         && rcheevos_playlist_records_find(&loaded, latin1),
         "§4.5: a path that is not UTF-8 is kept byte for byte");
   rcheevos_playlist_records_free(&loaded);
   rcheevos_playlist_records_free(&records);

   memset(&records, 0, sizeof(records));
   hashes = (rcheevos_pl_hash_t*)calloc(3, sizeof(*hashes));
   hashes[0].console_id = 1;
   memcpy(hashes[0].hash, HASH_A, 33);
   hashes[1].console_id = 200;
   memcpy(hashes[1].hash, HASH_B, 33);
   hashes[2].console_id = 0;
   memcpy(hashes[2].hash, HASH_B, 33);
   rcheevos_playlist_records_add(&records, "/roms/ids.md", 10, 1, hashes, 3);
   CHECK(rcheevos_playlist_records_save(file, &records)
         && rcheevos_playlist_records_load(file, &loaded)
         && (record = rcheevos_playlist_records_find(&loaded, "/roms/ids.md"))
         && record->count == 1 && record->hashes[0].console_id == 1
         && !strcmp(record->hashes[0].hash, HASH_A),
         "§4.5: console ids 0 and 200 are not written; the rest loads");
   rcheevos_playlist_records_free(&loaded);
   rcheevos_playlist_records_free(&records);
}

int main(int argc, char **argv)
{
   if (argc < 2)
   {
      printf("usage: %s <scratch dir>\n", argv[0]);
      return 2;
   }
   test_console_files(argv[1]);
   test_entries_files(argv[1]);
   test_entries_kept(argv[1]);
   return test_end("cache_test");
}

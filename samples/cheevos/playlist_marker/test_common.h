/* Shared by the playlist_marker tests: a check macro and file helpers */
#ifndef PLAYLIST_MARKER_TEST_COMMON_H
#define PLAYLIST_MARKER_TEST_COMMON_H

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#if defined(__GNUC__)
#define TEST_UNUSED __attribute__((unused))
#else
#define TEST_UNUSED
#endif

static int test_failures;

#define CHECK(cond, what) \
   do { \
      if (cond) \
         printf("[ok]   %s\n", what); \
      else \
      { \
         printf("[FAIL] %s (%s:%d)\n", what, __FILE__, __LINE__); \
         test_failures++; \
      } \
   } while (0)

static TEST_UNUSED void test_write(const char *path, const void *data, size_t len)
{
   FILE *f = fopen(path, "wb");
   if (!f)
   {
      printf("[FAIL] cannot write %s\n", path);
      exit(2);
   }
   fwrite(data, 1, len, f);
   fclose(f);
}

static TEST_UNUSED void test_write_str(const char *path, const char *text)
{
   test_write(path, text, strlen(text));
}

static int test_end(const char *name)
{
   if (test_failures)
   {
      printf("%s: %d check(s) failed\n", name, test_failures);
      return 1;
   }
   printf("%s: all checks passed\n", name);
   return 0;
}

#endif

/* INV-2: an entry is marked only if its hash is in the console's hash
 * library AND that game has achievements in the progress response. The
 * hash library lists every registered game, so game B (listed there,
 * absent from progress as the server sends it) must stay unmarked. */
#include <rc_error.h>

#include "../../../cheevos/cheevos_playlist.h"
#include "test_common.h"

#define HASH_A "0123456789abcdef0123456789abcdef"
#define HASH_B "fedcba9876543210fedcba9876543210"
#define HASH_C "00112233445566778899aabbccddeeff"
#define HASH_A_UPPER "0123456789ABCDEF0123456789ABCDEF"

static const char *library =
   "{\"Success\":true,\"MD5List\":{"
   "\"" HASH_A_UPPER "\":1,"
   "\"" HASH_B "\":2,"
   "\"" HASH_C "\":3,"
   "\"not-a-hash\":1}}";

/* Game 3 has a zero count: the server omits such games, the filter
 * holds either way */
static const char *progress =
   "{\"Success\":true,\"Response\":{"
   "\"1\":{\"Achievements\":5,\"Unlocked\":0,\"UnlockedHardcore\":0},"
   "\"3\":{\"Achievements\":0,\"Unlocked\":0,\"UnlockedHardcore\":0}}}";

static const char *bad_token =
   "{\"Success\":false,\"Error\":\"Invalid user/token combination.\","
   "\"Code\":\"invalid_credentials\",\"Status\":401}";

int main(int argc, char **argv)
{
   rcheevos_pl_set_t set;
   int result;
   (void)argc;
   (void)argv;

   result = rcheevos_playlist_marked_set_build(
         library, strlen(library), 200, progress, strlen(progress), 200, &set);
   CHECK(result == RC_OK, "canned responses build a set");
   CHECK(rcheevos_playlist_set_has(&set, HASH_A),
         "INV-2: game A (5 achievements, in both) is marked; its hash is lower-cased");
   CHECK(!rcheevos_playlist_set_has(&set, HASH_B),
         "INV-2: game B (hash library only) is not marked");
   CHECK(!rcheevos_playlist_set_has(&set, HASH_C),
         "INV-2: a game with 0 achievements is not marked");
   CHECK(set.count == 1, "the set holds only game A's hash");
   CHECK(set.fetched > 0, "the set records when it was fetched");
   rcheevos_playlist_set_free(&set);

   result = rcheevos_playlist_marked_set_build(
         library, strlen(library), 200, bad_token, strlen(bad_token), 401, &set);
   CHECK(result == RC_INVALID_CREDENTIALS || result == RC_EXPIRED_TOKEN,
         "a refused token is reported as a token error");
   CHECK(set.count == 0 && set.hashes == NULL, "and leaves the set empty");

   result = rcheevos_playlist_marked_set_build(
         "<html>", 6, 502, progress, strlen(progress), 200, &set);
   CHECK(result != RC_OK && set.count == 0 && set.hashes == NULL,
         "a broken hash library response fails with an empty set");

   result = rcheevos_playlist_marked_set_build(
         library, strlen(library), 200, NULL, 0, -1, &set);
   CHECK(result != RC_OK && set.count == 0, "no progress response fails");

   return test_end("marked_set_test");
}

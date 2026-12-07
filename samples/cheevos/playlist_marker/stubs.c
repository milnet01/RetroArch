/* Stubs for the playlist_marker tests: the frontend surface
 * cheevos/cheevos_playlist.c reaches outside its fingerprinting, set
 * and cache code. The tests call none of it; each stub aborts if it is
 * called, except the logger. */
#include <stdarg.h>
#include <stdio.h>
#include <stdlib.h>

#include <queues/task_queue.h>
#include <rc_hash.h>
#include <rc_consoles.h>

#include "../../../cheevos/cheevos_client.h"
#include "../../../cheevos/cheevos_locals.h"
#include "../../../configuration.h"
#include "../../../core_info.h"
#include "../../../msg_hash.h"
#include "../../../playlist.h"
#include "../../../runloop.h"
#include "../../../tasks/tasks_internal.h"

#define NOT_CALLED(name) \
   do { fprintf(stderr, "stub %s called\n", name); abort(); } while (0)

static void *stub_file_open(const char *path) { return fopen(path, "rb"); }
static void stub_file_seek(void *handle, int64_t offset, int origin)
{
   fseek((FILE*)handle, (long)offset, origin);
}
static int64_t stub_file_tell(void *handle) { return ftell((FILE*)handle); }
static size_t stub_file_read(void *handle, void *buffer, size_t len)
{
   return fread(buffer, 1, len, (FILE*)handle);
}
static void stub_file_close(void *handle) { fclose((FILE*)handle); }

/* Like the production version (cheevos.c), sets the iterator's own file
 * and CD readers, whatever rc_hash's global ones are. That one also
 * installs the RVZ, CISO and CHD readers; for the plain files and
 * buffers these tests hash, a stdio reader reads the same bytes. */
uint32_t rcheevos_hash_set_callbacks(struct rc_hash_callbacks *callbacks,
      const char *path)
{
   (void)path;
   rc_hash_get_default_cdreader(&callbacks->cdreader);
   callbacks->filereader.open  = stub_file_open;
   callbacks->filereader.seek  = stub_file_seek;
   callbacks->filereader.tell  = stub_file_tell;
   callbacks->filereader.read  = stub_file_read;
   callbacks->filereader.close = stub_file_close;
   return RC_CONSOLE_UNKNOWN;
}

void RARCH_LOG(const char *fmt, ...)
{
   va_list ap;
   va_start(ap, fmt);
   vprintf(fmt, ap);
   va_end(ap);
}

settings_t *config_get_ptr(void) { NOT_CALLED("config_get_ptr"); return NULL; }
runloop_state_t *runloop_state_get_ptr(void) { NOT_CALLED("runloop_state_get_ptr"); return NULL; }
rcheevos_locals_t *get_rcheevos_locals(void) { NOT_CALLED("get_rcheevos_locals"); return NULL; }
void rcheevos_get_user_agent(rcheevos_locals_t *locals, char *buffer, size_t len)
{ NOT_CALLED("rcheevos_get_user_agent"); }
const char *msg_hash_to_str(enum msg_hash_enums msg) { NOT_CALLED("msg_hash_to_str"); return NULL; }
bool core_info_find(const char *core_path, core_info_t **core_info)
{ NOT_CALLED("core_info_find"); return false; }
playlist_t *playlist_get_cached(void) { NOT_CALLED("playlist_get_cached"); return NULL; }
void playlist_get_index(playlist_t *playlist, size_t idx,
      const struct playlist_entry **entry) { NOT_CALLED("playlist_get_index"); }
char *playlist_get_conf_path(playlist_t *playlist) { NOT_CALLED("playlist_get_conf_path"); return NULL; }
uint32_t playlist_get_size(playlist_t *playlist) { NOT_CALLED("playlist_get_size"); return 0; }
const char *playlist_get_default_core_path(playlist_t *playlist)
{ NOT_CALLED("playlist_get_default_core_path"); return NULL; }
retro_task_t *task_init(void) { NOT_CALLED("task_init"); return NULL; }
bool task_queue_push(retro_task_t *task) { NOT_CALLED("task_queue_push"); return false; }
bool task_queue_find(task_finder_data_t *find_data) { NOT_CALLED("task_queue_find"); return false; }
uint8_t task_get_flags(retro_task_t *task) { NOT_CALLED("task_get_flags"); return 0; }
void task_set_flags(retro_task_t *task, uint8_t flags, bool set) { NOT_CALLED("task_set_flags"); }
void task_set_progress(retro_task_t *task, int8_t progress) { NOT_CALLED("task_set_progress"); }
void *task_push_http_post_transfer_with_user_agent(const char *url,
      const char *post_data, bool mute, const char *type,
      const char *user_agent, retro_task_callback_t cb, void *user_data)
{ NOT_CALLED("task_push_http_post_transfer_with_user_agent"); return NULL; }

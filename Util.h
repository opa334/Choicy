#ifndef __UTIL_H
#define __UTIL_H

#include <os/log.h>
#include <plist.h>

typedef struct {
	char **strings;
	size_t count;
} string_list_t;

bool string_has_prefix(const char *str, const char* prefix);
bool string_has_suffix(const char* str, const char* suffix);
char *path_copy_basename(const char *path);
char *path_copy_dirname(const char *path);
string_list_t *string_list_create(void);
int string_list_resize(string_list_t *list, size_t newCount);
int string_list_append(string_list_t *list, const char *string);
bool string_list_contains(string_list_t *list, const char *string);
char *string_list_copy_description(string_list_t *list);
void log_string_list(const char *message, string_list_t *list);
string_list_t *string_list_create_from_plist_array(plist_object_t *array);

extern bool gShouldLog;
#define os_log_dbg(args ...) if (gShouldLog) os_log_with_type(OS_LOG_DEFAULT, OS_LOG_TYPE_DEBUG, args)
#define os_log_err(args ...) if (gShouldLog) os_log_with_type(OS_LOG_DEFAULT, OS_LOG_TYPE_ERROR, args)

#endif
#include <mach/mach.h>
#include <stdlib.h>
#include <mach-o/dyld.h>
#include <sys/stat.h>
#include <libgen.h>
#include "Util.h"

bool string_has_prefix(const char *str, const char* prefix)
{
	if (!str || !prefix) {
		return false;
	}

	size_t str_len = strlen(str);
	size_t prefix_len = strlen(prefix);

	if (str_len < prefix_len) {
		return false;
	}

	return !strncmp(str, prefix, prefix_len);
}

bool string_has_suffix(const char* str, const char* suffix)
{
	if (!str || !suffix) {
		return false;
	}

	size_t str_len = strlen(str);
	size_t suffix_len = strlen(suffix);

	if (str_len < suffix_len) {
		return false;
	}

	return !strcmp(str + str_len - suffix_len, suffix);
}

char *path_copy_basename(const char *path)
{
	char pathdup[strlen(path) + 1];
	strcpy(pathdup, path);
	return strdup(basename(pathdup));
}

char *path_copy_dirname(const char *path)
{
	char pathdup[strlen(path) + 1];
	strcpy(pathdup, path);
	return strdup(dirname(pathdup));
}

string_list_t *string_list_create(void)
{
	return calloc(1, sizeof(string_list_t));
}

// Grows or shrinks the list to newCount entries
// New entries are NULL, entries that get removed are freed
int string_list_resize(string_list_t *list, size_t newCount)
{
	if (!list) return -1;
	if (newCount == list->count) return 0;

	// Free leftover strings when shrinking
	for (size_t i = newCount; i < list->count; i++) {
		if (list->strings[i]) {
			free(list->strings[i]);
		}
	}

	if (newCount == 0) {
		free(list->strings);
		list->strings = NULL;
	}
	else {
		char **newStrings = realloc(list->strings, newCount * sizeof(char *));
		if (!newStrings) {
			// When expanding, realloc failing is an error
			if (newCount > list->count) return -1;
			// When shrinking, fall through
		}
		else {
			list->strings = newStrings;
		}
	}

	// Set new fields to NULL when expanding
	for (size_t i = list->count; i < newCount; i++) {
		list->strings[i] = NULL;
	}

	list->count = newCount;
	return 0;
}

int string_list_append(string_list_t *list, const char *string)
{
	if (!list || !string) return -1;
	char *copy = strdup(string);
	if (!copy) return -1;
	if (string_list_resize(list, list->count + 1) != 0) {
		free(copy);
		return -1;
	}
	list->strings[list->count - 1] = copy;
	return 0;
}

bool string_list_contains(string_list_t *list, const char *string)
{
	if (!list || !string) return false;
	for (size_t i = 0; i < list->count; i++) {
		if (list->strings[i] && !strcmp(list->strings[i], string)) return true;
	}
	return false;
}

char *string_list_copy_description(string_list_t *list)
{
	if (!list) return NULL;
	size_t len = 3; // "[" + "]" + NUL
	for (size_t i = 0; i < list->count; i++) {
		if (list->strings[i]) len += strlen(list->strings[i]);
		len += 2; // ", "
	}
	char *desc = malloc(len);
	if (!desc) return NULL;
	strlcpy(desc, "[", len);
	for (size_t i = 0; i < list->count; i++) {
		if (i != 0) strlcat(desc, ", ", len);
		if (list->strings[i]) strlcat(desc, list->strings[i], len);
	}
	strlcat(desc, "]", len);
	return desc;
}

void log_string_list(const char *message, string_list_t *list)
{
	if (!gShouldLog) return;
	if (!os_log_debug_enabled(OS_LOG_DEFAULT)) return;

	char *desc = string_list_copy_description(list);
	os_log_dbg("%{public}s: %{public}s", message, desc ?: "<none>");
	if (desc) free(desc);
}

string_list_t *string_list_create_from_plist_array(plist_object_t *array)
{
	string_list_t *list = string_list_create();
	if (!list) return NULL;
	uint16_t count = plist_array_get_count(array);
	for (uint16_t i = 0; i < count; i++) {
		char *string = plist_get_string(plist_array_get(array, i));
		if (string) string_list_append(list, string);
	}
	return list;
}

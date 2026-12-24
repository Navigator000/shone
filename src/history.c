#include "shone.h"

#define HISTORY_FILE ".shone_history"
#define HISTORY_PATH_SIZE 4096

static char *history[MAX_HISTORY];
static int history_count = 0;
static bool can_save = true;

static bool historyPath(char *path, size_t size) {
	const char *home = getenv("HOME");
	if (home == NULL || home[0] == '\0')
		home = ".";
	int written = snprintf(path, size, "%s/%s", home, HISTORY_FILE);
	return written > 0 && (size_t)written < size;
}

static bool addHistoryEntry(const char *cmd) {
	if (cmd == NULL)
		return false;
	size_t len = strlen(cmd);
	if (len == 0 || len >= MAX_LINE)
		return false;
	if (history_count > 0 && strcmp(history[history_count - 1], cmd) == 0)
		return false;

	char *copy = strdup(cmd);
	if (copy == NULL)
		return false;

	if (history_count < MAX_HISTORY) {
		history[history_count++] = copy;
	}
	else {
		free(history[0]);
		memmove(history, history + 1, sizeof(char *) * (MAX_HISTORY - 1));
		history[MAX_HISTORY - 1] = copy;
	}
	return true;
}

void addHist(const char *cmd) {
	if (addHistoryEntry(cmd))
		saveHistory();
}

int historyCount(void) {
	return history_count;
}

const char *historyGet(int index) {
	if (index < 0 || index >= history_count)
		return "";
	return history[index];
}

int builtin_history(char **args) {
	(void)args;
	for (int i = 0; i < history_count; i++)
		printf("%s\n", history[i]);
	return 0;
}

void loadHistory(void) {
	char path[HISTORY_PATH_SIZE];
	if (!historyPath(path, sizeof(path)))
		return;

	FILE *fp = fopen(path, "r");
	if (fp == NULL) {
		if (errno != ENOENT)
			can_save = false;
		return;
	}

	char line[MAX_LINE + 2];
	bool skip = false;
	while (fgets(line, sizeof(line), fp) != NULL) {
		size_t len = strlen(line);
		if (len > 0 && line[len - 1] == '\n') {
			line[--len] = '\0';
			if (len > 0 && line[len - 1] == '\r')
				line[--len] = '\0';
			if (!skip && len < MAX_LINE)
				addHistoryEntry(line);
			skip = false;
		}
		else if (feof(fp)) {
			if (!skip && len < MAX_LINE)
				addHistoryEntry(line);
			skip = false;
		}
		else {
			skip = true;
		}
	}
	if (ferror(fp))
		can_save = false;
	fclose(fp);
}

void saveHistory(void) {
	if (!can_save || history_count == 0)
		return;

	char path[HISTORY_PATH_SIZE];
	if (!historyPath(path, sizeof(path)))
		return;

	char tmp[HISTORY_PATH_SIZE + 32];
	int written = snprintf(tmp, sizeof(tmp), "%s.%ld.tmp", path, (long)getpid());
	if (written < 0 || (size_t)written >= sizeof(tmp))
		return;

	FILE *fp = fopen(tmp, "w");
	if (fp == NULL)
		return;

	for (int i = 0; i < history_count; i++) {
		if (fputs(history[i], fp) == EOF || fputc('\n', fp) == EOF) {
			fclose(fp);
			remove(tmp);
			return;
		}
	}
	bool failed = fflush(fp) != 0;
	if (fclose(fp) != 0)
		failed = true;
	if (failed) {
		remove(tmp);
		return;
	}
	if (rename(tmp, path) != 0)
		remove(tmp);
}

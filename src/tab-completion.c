#include "shone.h"

#define WORD_BREAKS " \t\"|&<>"

// Run by shone itself, so they don't work after a pipe or sudo
static const char *builtins[] = {"cd", "exit", "help", "history", "plsmake", "sayhi", "plschecksum", "syntax", NULL};

// POSIX utilities, plus sudo and pacman
static const char *commands[] = {
    "awk", "basename", "cat", "chgrp", "chmod", "chown", "cksum", "cmp", "comm",
    "cp", "cut", "date", "dd", "df", "diff", "dirname", "du", "echo", "env",
    "expr", "false", "find", "grep", "head", "id", "kill", "ln", "ls", "make",
    "man", "mkdir", "mkfifo", "mv", "nice", "nohup", "od", "pacman", "paste",
    "printf", "ps", "pwd", "rm", "rmdir", "sed", "sh", "sleep", "sort", "split",
    "sudo", "tail", "tee", "test", "touch", "tr", "true", "tty", "uname", "uniq",
    "wc", "who", "xargs", NULL};

_Static_assert(sizeof(builtins) / sizeof(*builtins) + sizeof(commands) / sizeof(*commands) <= MAX_MATCHES,
	       "raise MAX_MATCHES");

// True if a command name belongs at buf[start]
static bool isCommandPosition(const char *buf, int start, bool *allow_builtins) {
	int seg = start;
	while (seg > 0 && buf[seg - 1] != '|' && buf[seg - 1] != '&')
		seg--;
	*allow_builtins = seg == 0 || buf[seg - 1] != '|';

	int i = seg + (int)strspn(&buf[seg], " \t\"");
	if (i >= start)
		return true;

	// Otherwise only sudo and its flags may come before the command
	if (strncmp(&buf[i], "sudo", 4) != 0 || (buf[i + 4] != ' ' && buf[i + 4] != '\t'))
		return false;
	*allow_builtins = false;
	for (i += 4; i < start; i += (int)strcspn(&buf[i], " \t")) {
		i += (int)strspn(&buf[i], " \t");
		if (i < start && buf[i] != '-')
			return false;
	}
	return true;
}

static size_t addMatches(const char **matches, size_t count, const char *const *list, const char *word, size_t n) {
	for (int i = 0; list[i] != NULL; i++) {
		if (strncmp(list[i], word, n) == 0)
			matches[count++] = list[i];
	}
	return count;
}

static bool insertText(char *buf, int *len, int *cursor, const char *text, int n) {
	if (*len + n > MAX_LINE - 1)
		return false;
	memmove(&buf[*cursor + n], &buf[*cursor], *len - *cursor + 1);
	memcpy(&buf[*cursor], text, n);
	*cursor += n;
	*len += n;
	return true;
}

size_t findCompletion(const char *buf, int len, int cursor, const char **matches, size_t *typed, size_t *common) {
	int start = cursor;
	while (start > 0 && strchr(WORD_BREAKS, buf[start - 1]) == NULL)
		start--;
	size_t n = (size_t)(cursor - start);

	// Skip empty words and a cursor in the middle of a word
	bool allow_builtins;
	if (n == 0 || (cursor < len && strchr(WORD_BREAKS, buf[cursor]) == NULL) ||
	    !isCommandPosition(buf, start, &allow_builtins))
		return 0;

	size_t count = 0;
	if (allow_builtins)
		count = addMatches(matches, count, builtins, &buf[start], n);
	count = addMatches(matches, count, commands, &buf[start], n);
	if (count == 0)
		return 0;

	// Length of the prefix shared by every match
	size_t shared = strlen(matches[0]);
	for (size_t i = 1; i < count; i++) {
		size_t j = 0;
		while (j < shared && matches[i][j] == matches[0][j])
			j++;
		shared = j;
	}

	*typed = n;
	*common = shared;
	return count;
}

void completeTab(const char *prompt, char *buf, int *len, int *cursor) {
	const char *matches[MAX_MATCHES];
	size_t n, common;
	size_t count = findCompletion(buf, *len, *cursor, matches, &n, &common);
	if (count == 0)
		return;

	if (common > n && !insertText(buf, len, cursor, matches[0] + n, (int)(common - n)))
		return;

	if (count == 1) {
		if (buf[*cursor] == ' ')
			(*cursor)++;
		else
			insertText(buf, len, cursor, " ", 1);
	}
	else if (common == n) {
		printf("\n");
		for (size_t i = 0; i < count; i++)
			printf("%s  ", matches[i]);
		printf("\n");
	}
	refLine(prompt, buf, *cursor);
}

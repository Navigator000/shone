#include "shone.h"
#include <sys/stat.h>

static int execute_args(char **args) {
	if (args[0] == NULL)
		return 0;

	char **current_cmd = args;
	bool syntax_error = false;

	for (int j = 0; args[j] != NULL; j++) {
		if (strcmp(args[j], "&&") == 0) {
			if (current_cmd == &args[j] || args[j + 1] == NULL) {
				printf(RED "Syntax Error near '&&'\n" RESET);
				syntax_error = true;
				break;
			}
			args[j] = NULL;
			child_running = 1;
			int status = execute_command(current_cmd);
			child_running = 0;

			if (status != 0) {
				current_cmd = NULL;
				break;
			}
			current_cmd = &args[j + 1];
		}
	}

	if (!syntax_error && current_cmd != NULL) {
		child_running = 1;
		int status = execute_command(current_cmd);
		child_running = 0;
		return status;
	}
	return 0;
}

static bool isExecutable(const char *path) {
	struct stat st;
	return stat(path, &st) == 0 && S_ISREG(st.st_mode) && access(path, X_OK) == 0;
}

static bool isCommandToken(const char *token) {
	if (token == NULL || token[0] == '\0' || token[0] == '-')
		return false;

	static const char *plain_args[] = {"test", "[", "dir", "as", "env", "true", "false", "yes", "time", "expr", "seq", NULL};
	for (int i = 0; plain_args[i] != NULL; i++) {
		if (strcmp(token, plain_args[i]) == 0)
			return false;
	}

	if (strcmp(token, "cd") == 0 || strcmp(token, "sayhi") == 0 ||
	    strcmp(token, "plsmake") == 0 || strcmp(token, "history") == 0 ||
	    strcmp(token, "exit") == 0)
		return true;

	if (strchr(token, '/') != NULL)
		return isExecutable(token);

	const char *path = getenv("PATH");
	if (path == NULL)
		return false;

	const char *p = path;
	while (true) {
		const char *colon = strchr(p, ':');
		size_t len = colon != NULL ? (size_t)(colon - p) : strlen(p);
		char candidate[MAX_LINE * 2 + 2];
		int written;

		if (len == 0)
			written = snprintf(candidate, sizeof(candidate), "./%s", token);
		else
			written = snprintf(candidate, sizeof(candidate), "%.*s/%s", (int)len, p, token);

		if (written > 0 && (size_t)written < sizeof(candidate) && isExecutable(candidate))
			return true;
		if (colon == NULL)
			break;
		p = colon + 1;
	}
	return false;
}

static int runSlice(char **args, int start, int end) {
	char *saved = args[end];
	args[end] = NULL;
	int status = execute_args(&args[start]);
	args[end] = saved;
	return status;
}

static int execute_line(char *line) {
	bool has_operators = strpbrk(line, "&|<>") != NULL;

	char *args[MAX_LINE / 2 + 1];
	int count = 0;
	char *token = strtok(line, " \t\"");

	while (token != NULL && count < MAX_LINE / 2) {
		args[count] = token;
		count++;
		token = strtok(NULL, " \t\"");
	}
	args[count] = NULL;

	if (count == 0)
		return 0;

	if (has_operators || strcmp(args[0], "plsmake") == 0)
		return execute_args(args);

	int status = 0;
	int start = 0;
	for (int i = 1; i < count; i++) {
		if (isCommandToken(args[i])) {
			status = runSlice(args, start, i);
			start = i;
		}
	}
	status = runSlice(args, start, count);
	return status;
}

int execute_multiline(const char *input) {
	if (input == NULL)
		return 0;

	char *copy = strdup(input);
	if (copy == NULL)
		return 1;

	int status = 0;
	char *line = copy;
	while (true) {
		char *end = line;
		while (*end != '\0' && *end != '\n' && *end != '\r')
			end++;

		char sep = *end;
		*end = '\0';

		if (line[0] != '\0')
			status = execute_sequence(line, execute_line);

		if (sep == '\0' || !isOn)
			break;

		line = end + 1;
		if (sep == '\r' && *line == '\n')
			line++;
	}

	free(copy);
	return status;
}

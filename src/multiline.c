#include "shone.h"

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

static int execute_line(char *line) {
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

	return execute_args(args);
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

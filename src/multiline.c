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

static int tokenize_line(char *line, char **args, int max_args) {
	int count = 0;
	int read_ind = 0;
	int write_ind = 0;

	while (line[read_ind] != '\0' && count < max_args - 1) {
		while (line[read_ind] == ' ' || line[read_ind] == '\t') {
			read_ind++;
		}
		if (line[read_ind] == '\0') { // check for terminating character \0
			break;
		}
		if (line[read_ind] == '#') { // check for comments
			break;
		}
		
		args[count++] = &line[write_ind];
		QuoteState state = QUOTE_NONE;

		if (line[read_ind] == '"') {
			state = QUOTE_DOUBLE;
			line[write_ind++] = '\x01';
			read_ind++;
		}
		else if (line[read_ind] == '\'') {
			state = QUOTE_SINGLE;
			line[write_ind++] = '\x01';
			read_ind++;
		}

		while (line[read_ind] != '\0') {
			char c = line[read_ind];
			if (state == QUOTE_NONE) {
				if (c == ' ' || c == '\t') {
					read_ind++;
					break;
				}
				if (c == '"') {
					state = QUOTE_DOUBLE;
					read_ind++; // strip opening quote
					continue;
				}
				if (c == '\'') {
					state = QUOTE_SINGLE;
					read_ind++; // strip opening quote
					continue;
				}
			}
			else if (state == QUOTE_DOUBLE && c == '"') {
				state = QUOTE_NONE;
				read_ind++; // strip closing quote
				continue;
			}
			else if (state == QUOTE_SINGLE && c == '\'') {
				state = QUOTE_NONE;
				read_ind++; // strip closing quote
				continue;
			}
			line[write_ind++] = c;
			read_ind++;
		}
		line[write_ind++] = '\0';

		if (state != QUOTE_NONE) {
			printf(RED "Syntax Error: unclosed quote\n" RESET);
			return -1;
		}
	}
	args[count] = NULL;
	return count;
} // never again

static int execute_line(char *line) {
	char *args[MAX_LINE / 2 + 1];
	int count = tokenize_line(line, args, MAX_LINE / 2 + 1);
	if (count <= 0)
		return count < 0 ? 1 : 0; // this shit is a ternary: [condition] ? [val if true] : [val if false]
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

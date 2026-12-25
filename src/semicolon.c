#include "shone.h"

// Runs each ';'-separated command on a line, in order
int execute_sequence(char *line, int (*run)(char *)) {
	int status = 0;
	char *start = line;
	char quote = '\0';

	for (char *p = line;; p++) {
		if (*p == quote) {
			quote = '\0';
			if (*p != '\0')
				continue;
		}
		// Only a quote with a matching partner hides a ';' or '#'
		else if (quote == '\0' && (*p == '"' || *p == '\'') && strchr(p + 1, *p) != NULL) {
			quote = *p;
			continue;
		}

		else if (quote == '\0' && *p == '#' && (p == line || *(p - 1) == ' ' || *(p - 1) == '\t' || *(p - 1) == ';')) {
			*p = '\0';
		}
		// this looks mad confusing but essentially we check if quote is terminated, pointer to current character is
		// '#', and then we check if p is the first character in line OR p-1 is a space OR p-1 is a tab
		// OR p-1 is a semicolon
		// we then slime out the rest using \0

		if (*p != '\0' && (*p != ';' || quote != '\0'))
			continue;

		bool last = *p == '\0';
		*p = '\0';
		status = run(start);
		if (last || status == SYNTAX_ERROR || !isOn)
			break;
		start = p + 1;
	}
	return status;
}

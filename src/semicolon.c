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
		// Only a quote with a matching partner hides a ';'
		else if (quote == '\0' && (*p == '"' || *p == '\'') && strchr(p + 1, *p) != NULL)
			quote = *p;

		if (*p != '\0' && (*p != ';' || quote != '\0'))
			continue;

		bool last = *p == '\0';
		*p = '\0';
		status = run(start);
		if (last || !isOn)
			break;
		start = p + 1;
	}
	return status;
}

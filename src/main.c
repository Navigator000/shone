/*
=================================================================================================

Copyright (c) 2026 Navigator000 (AKA "Navigator0", "navigator0")
This program is licensed under the MIT License. You may distribute and edit this code with
attribution. For more details, see LICENSE.

Credits to contributors:
- nafia1337
- maxlongartist
- MonkeFaceMode
- shrug26
- Eljees 

=================================================================================================
*/

#include "shone.h"

int main(void) {
	signal(SIGINT, handler);

	if (startup() != 0) {
		printf("An error occurred");
		return 1;
	}
	else {
		loadHistory();
		atexit(saveHistory);
		while (isOn) {
			char cwd[1024];
			getcwd(cwd, sizeof(cwd));

			char prompt[1100];
			snprintf(prompt, sizeof(prompt), "%s on shone> ", cwd);

			char *str = readCL(prompt);
			if (str == NULL) {
				printf(RED "Error\n" RESET);
				return -1;
			}
			if (str[0] == '\0') {
				free(str);
				break;
			}

			execute_multiline(str);
			free(str);
		}
		return 0;
	}
}

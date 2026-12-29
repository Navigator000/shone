#include "shone.h"

int builtin_verifyChkSm(char **args) {

	if (args[1] == NULL || args[2] == NULL) {
		printf(RED "shone: usage: plsverify <expected_hash> [-f <file> | <text>]\n" RESET);
		return 1;
	}

	if (args[1] != NULL && strcmp(args[1], "help") == 0){
		printf("syntax: plsverify " GREEN "<expected_hash> " YELLOW "[-f <file> | <text>]\n" RESET);
		return 1;
	}

	const char *expected_hash = args[1];
	createSHA actual = builtin_plschecksum(args + 1);

	if (actual.returnCode != 0) {
		return actual.returnCode;
	}

	if (strcasecmp(expected_hash, actual.hex) == 0) {
		printf(GREEN "shone: checksum verified\n" RESET);
		return 0;
	}
	else {
		printf(RED "shone: checksum mismatch\n" RESET);
		printf("Expected: %s\n", expected_hash);
		printf("Actual:   %s\n", actual.hex);
		return 1;
	}
}

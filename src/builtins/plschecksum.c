#include "shone.h"
#pragma GCC diagnostic push
#pragma GCC diagnostic ignored "-Wunused-function"
#define LONESHA256_IMPLEMENTATION
#include "lonesha256.h"
#pragma GCC diagnostic pop

int run_plschecksum(char **args) {
	return builtin_plschecksum(args).returnCode;
}

createSHA builtin_plschecksum(char **args) {
	unsigned char hash[32];

	if (args[1] == NULL) {
		printf(RED "shone: no args entered for plschecksum\n" RESET);
		return (createSHA){.returnCode = 1, .hex = {0}};
	}

	if (args[1] != NULL && strcmp(args[1], "help") == 0){
		printf("syntax: plschecksum " GREEN "-f | string " YELLOW "<file>\n" RESET );
	}

	if (strcmp(args[1], "-f") == 0) {
		if (args[2] == NULL) {
			printf(RED "shone: no file added\n" RESET);
			return (createSHA){.returnCode = 1, .hex = {0}};
		}

		FILE *fp = fopen(args[2], "rb");
		if (!fp) {
			printf(RED "shone: file not found\n" RESET);
			return (createSHA){.returnCode = 1, .hex = {0}};
		}

		fseek(fp, 0, SEEK_END);
		long size = ftell(fp);
		if (size < 0) {
			fclose(fp);
			return (createSHA){.returnCode = 1, .hex = {0}};
		}
		rewind(fp);

		unsigned char *buf = malloc((size_t)size);

		if (!buf) {
			fclose(fp);
			printf(RED "shone: out of memory\n" RESET); // rare but shit happens innit
			return (createSHA){.returnCode = 1, .hex = {0}};
		}

		size_t bytes_read = fread(buf, 1, (size_t)size, fp);
		fclose(fp);

		if (lonesha256(hash, buf, bytes_read) != 0) {
			free(buf);
			printf(RED "shone: sha256 failed\n" RESET);
			return (createSHA){.returnCode = 1, .hex = {0}};
		}
		free(buf);
	}
	else {
		char combined[MAX_LINE] = {0};
		for (int i = 1; args[i] != NULL; i++) {
			if (i > 1) {
				strncat(combined, " ", sizeof(combined) - strlen(combined) - 1); // string concat
			}
			strncat(combined, args[i], sizeof(combined) - strlen(combined) - 1);
		}

		if (lonesha256(hash, (const unsigned char *)combined, strlen(combined)) != 0) {
			printf(RED "shone: sha256 failed\n" RESET);
			return (createSHA){.returnCode = 1, .hex = {0}};
		}
	}
	createSHA result = {.returnCode = 0};
	for (int j = 0; j < 32; j++) {
		sprintf(result.hex + (j * 2), "%02x", hash[j]); // print for mortals because we are not truly high
	} // enough to understand such a complex language
	result.hex[64] = '\0'; // the ending needs to be a null terminator otherwise it just becomes garbage

	printf("%s\n", result.hex); // yay for the human
	return result;
}

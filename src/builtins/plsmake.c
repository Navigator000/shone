#include "shone.h"

static int makeFiles(char *files[], int file_count, char *flags, char *output) {
	FILE *fp = fopen("Makefile", "w");
	if (fp == NULL) {
		printf("Makefile writing failed");
		return 1;
	}
	// for plsmake all
	else if (files == NULL && file_count == 0) {
		fprintf(fp, "CC := gcc\n");
		fprintf(fp, "CFLAGS := %s\n", flags);
		fprintf(fp, "TARGET := %s\n", output);
		fprintf(fp, "SRCS := $(shell find . -type f \\( -name \"*.c\" -o -name \"*.cpp\" \\))\n");
		fprintf(fp, "INCS := $(addprefix -I,$(shell find . -type f \\( -name \"*.h\" -o -name \"*.hpp\" \\) -exec dirname {} + | sort -u))\n");
		fprintf(fp, "ifneq ($(filter %%.cpp,$(SRCS)),)\n"); // for C/C++
		fprintf(fp, "CC := g++\n");
		fprintf(fp, "endif\n");
		fprintf(fp, "\n\n");
		fprintf(fp, "all: $(TARGET)\n\n");
		fprintf(fp, "$(TARGET): $(SRCS)\n");
		fprintf(fp, "\t$(CC) $(CFLAGS) $(INCS) $(SRCS) -o $(TARGET)\n\n");
		fprintf(fp, "clean:\n");
		fprintf(fp, "\trm -f $(TARGET)\n");
		fclose(fp);
		return 0;
	}
	else {
		fprintf(fp, "CC = gcc\n");
		fprintf(fp, "CFLAGS = %s\n", flags);
		fprintf(fp, "TARGET = %s\n", output);
		fprintf(fp, "SRC =");
		for (int j = 0; j < file_count; j++) {
			fprintf(fp, " %s", files[j]);
		}
		fprintf(fp, "\n\n");
		fprintf(fp, "all: $(TARGET)\n\n");
		fprintf(fp, "$(TARGET): $(SRC)\n");
		fprintf(fp, "\t$(CC) $(CFLAGS) $(SRC) -o $(TARGET)\n\n");
		fprintf(fp, "clean:\n");
		fprintf(fp, "\trm -f $(TARGET)\n");
		fclose(fp);
		return 0;
	}
}

int builtin_plsmake(char **args) {
	char *files[1028];
	int file_count = 0;
	char *flags = "-Wall -Wextra -g -fsanitize=address";
	char *output = "main";
	int i = 1;
	if (args[1] != NULL && strcmp(args[1], "help") == 0) {
		printf("predefined flags:\n");
		printf("safe:		gcc -Wall -Wextra -g -fsanitize=address\n");
		printf("fast:		gcc -O2\n");
		printf("fastdebug:	gcc -O2 -g\n");
		printf("release:	gcc -O3 -DNDEBUG\n");
		printf("Syntax: plsmake" YELLOW " [file1.c] ... [fileN.c]" GREEN " as" YELLOW " <bin>" GREEN " with" YELLOW " <flag>" RESET " (or " GREEN "with" YELLOW " <flag>" GREEN " as" YELLOW " <bin>" RESET ")\n");
		return 0;
	}
	else if (args[1] != NULL && strcmp(args[1], "all") == 0) {
		if (args[2] != NULL && strcmp(args[2], "with") == 0) {
			if (args[3] == NULL) {
				printf(RED "shone: no flag provided (hint: use help to see usable flags)\n" RESET);
				return 1;
			}
			else {
				if (strcmp(args[3], "safe") == 0) {
					flags = "-Wall -Wextra -g -fsanitize=address";
				}
				else if (strcmp(args[3], "fast") == 0) {
					flags = "-O2";
				}
				else if (strcmp(args[3], "fastdebug") == 0) {
					flags = "-O2 -g";
				}
				else if (strcmp(args[3], "release") == 0) {
					flags = "-O3 -DNDEBUG";
				}
				else {
					printf(RED "Invalid flag. (hint: use flagch to see usable flags)\n" RESET);
					return 1;
				}
			}
		}
		printf("Writing to makefile...\n");
		printf("Note: Compiled binary will be named "
		       "main"
		       ". If you wish to change this, please go to Makefile and change TARGET.\n"); // lazy for now
		makeFiles(NULL, 0, flags, output);
		return 0;
	}

	while (args[i] != NULL && strcmp(args[i], "with") != 0 && strcmp(args[i], "as") != 0) {
		if (file_count < 128) {
			files[file_count] = args[i];
			file_count++;
		}
		i++;
	}

	if (file_count == 0) {
		printf(RED "No files added\n" RESET);
		return 1;
	}

	bool has_with = false;
	bool has_as = false;

	while (args[i] != NULL) {
		if (strcmp(args[i], "with") == 0) {
			if (has_with) {
				printf(RED "Cannot pair flags. Provide a single valid flag. (hint: use flagch to see usable flags)\n" RESET);
				return 1;
			}
			i++;
			if (args[i] == NULL) {
				printf(RED "No flag provided (hint: use flagch to see usable flags)\n" RESET);
				return 1;
			}
			if (strcmp(args[i], "safe") == 0) {
				flags = "-Wall -Wextra -g -fsanitize=address";
			}
			else if (strcmp(args[i], "fast") == 0) {
				flags = "-O2";
			}
			else if (strcmp(args[i], "fastdebug") == 0) {
				flags = "-O2 -g";
			}
			else if (strcmp(args[i], "release") == 0) {
				flags = "-O3 -DNDEBUG";
			}
			else {
				printf(RED "Invalid flag. (hint: use flagch to see usable flags)\n" RESET);
				return 1;
			}
			has_with = true;
			i++;
		}
		else if (strcmp(args[i], "as") == 0) {
			if (has_as) {
				printf(RED "Error: Duplicate 'as' keyword.\n" RESET);
				return 1;
			}
			i++;
			if (args[i] == NULL) {
				printf(RED "Error:" RESET " No filename provided\n");
				return 1;
			}
			output = args[i];
			has_as = true;
			i++;
		}
		else {
			break;
		}
	}

	if (args[i] != NULL) {
		printf(YELLOW "warning:" RESET " ignoring everything starting from '%s'. Do you want to continue? [y/n]\n", args[i]);
		char *choice = readCL("> ");

		if (choice == NULL) {
			printf("Writing to makefile...\n");
		}
		else {
			choice[strcspn(choice, "\n")] = '\0';

			if (strcmp(choice, "y") == 0 || strcmp(choice, "Y") == 0) {
				printf("Writing to makefile...\n");
				free(choice);
			}
			else if (strcmp(choice, "n") == 0 || strcmp(choice, "N") == 0) {
				printf("Restarting...\n");
				free(choice);
				return 1;
			}
			else {
				printf("Invalid choice\n");
				free(choice);
				return 1;
			}
		}
	}

	return makeFiles(files, file_count, flags, output);
}

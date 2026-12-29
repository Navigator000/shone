/* for shone syntax printing */
#include "shone.h"

int builtin_printHelp(char **args) {
	(void)args;
	printf("cmd  |	usage:\n");
	printf("sayhi  | 	prints hii\n");
	printf("plsmake  | 	generates makefiles on command\n");
	printf("plschecksum  | 	generates SHA-256 checksum on command\n");
	printf("plsverifysum  |	verifies provided sum with file or string of text\n");
	printf("cd  | 	changes directory\n");
	printf("history  |	prints history");
	printf("exit  | 	exits shone\n");
	// printf("if you're looking for the syntax of each command, run <command> <help>\n");
	printf("for shell commands, run bash -c \"compgen -c\"\n");
	return 0;
}
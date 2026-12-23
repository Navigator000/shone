#include "shone.h"

volatile sig_atomic_t isOn = false;
volatile sig_atomic_t child_running = 0;

int shell_prompt(void) {
	char cwd[1024];
	if (getcwd(cwd, sizeof(cwd)) != NULL) {
		char prompt[1100];
		int len = snprintf(prompt, sizeof(prompt), "%s on shone> ", cwd);
		if (len > 0) {
			write(STDOUT_FILENO, prompt, (size_t)len);
		}
	}
	return 0;
}

void handler(int sig) {
	(void)sig;
	if (!child_running) {
		clearSuggestion();
		write(STDOUT_FILENO, "^C\n", 3);
		shell_prompt();
	}
	else {
		write(STDOUT_FILENO, "\n", 1);
	}
}

void onSignalReceived(int signum) {
	if (signum == SIGCONT)
		isOn = 1;
	else if (signum == SIGTERM)
		isOn = 0;
}

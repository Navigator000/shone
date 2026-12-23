#include "shone.h"

static volatile sig_atomic_t shown = 0;

// Prints what Tab would insert, in gray, leaving the cursor where it was
void showSuggestion(int column, const char *buf, int cursor) {
	shown = 0;
	const char *matches[MAX_MATCHES];
	size_t typed, common;
	// Only called with the cursor at the end of the line
	if (findCompletion(buf, cursor, cursor, matches, &typed, &common) == 0 || common == typed)
		return;
	int n = (int)(common - typed);

	// Moving back can't go up a row, so don't let the suggestion wrap
	struct winsize ws;
	if (ioctl(STDOUT_FILENO, TIOCGWINSZ, &ws) == 0 && ws.ws_col > 0 && column % ws.ws_col + n >= ws.ws_col)
		return;

	printf(GRAY "%.*s" RESET "\033[%dD", n, matches[0] + typed, n);
	shown = 1;
}

// Erases a visible suggestion. Uses write() so the signal handler can call it
void clearSuggestion(void) {
	if (!shown)
		return;
	if (write(STDOUT_FILENO, "\033[K", 3) == 3)
		shown = 0;
}

#include "shone.h"
#include <poll.h>
#include <termios.h>

static struct termios orig_termios;

static bool appendText(char **buf, size_t *len, size_t *cap, const char *text, size_t n) {
	if (*len + n + 1 > *cap) {
		size_t new_cap = *cap ? *cap * 2 : 256;
		while (new_cap < *len + n + 1)
			new_cap *= 2;
		char *grown = realloc(*buf, new_cap);
		if (grown == NULL)
			return false;
		*buf = grown;
		*cap = new_cap;
	}
	memcpy(*buf + *len, text, n);
	*len += n;
	(*buf)[*len] = '\0';
	return true;
}

static bool inputPending(void) {
	struct pollfd pfd;
	pfd.fd = STDIN_FILENO;
	pfd.events = POLLIN;
	pfd.revents = 0;
	return poll(&pfd, 1, 0) > 0 && (pfd.revents & POLLIN);
}

void disableRaw(void) {
	tcsetattr(STDIN_FILENO, TCSANOW, &orig_termios);
}

void enableRaw(void) {
	tcgetattr(STDIN_FILENO, &orig_termios);
	atexit(disableRaw);
	struct termios raw = orig_termios;
	raw.c_lflag &= ~(ECHO | ICANON);
	tcsetattr(STDIN_FILENO, TCSANOW, &raw);
}

void refLine(const char *prompt, const char *buf, int cursor) {
	printf("\r\033[K%s%s", prompt, buf);
	int back = strlen(buf) - cursor;
	if (back > 0)
		printf("\033[%dD", back);
	else
		showSuggestion((int)(strlen(prompt) + strlen(buf)), buf, cursor);
	fflush(stdout);
}

char *readCL(const char *prompt) {
	enableRaw();
	char *buf = calloc(MAX_LINE, sizeof(char));
	if (buf == NULL) {
		disableRaw();
		return NULL;
	}

	char *result = NULL;
	size_t result_len = 0, result_cap = 0;
	bool failed = false;
	int len = 0, cursor = 0;
	int hist_count = historyCount();
	int hist_idx = hist_count;

	printf("%s", prompt);
	fflush(stdout);

	while (true) {
		char c;
		if (read(STDIN_FILENO, &c, 1) <= 0) {
			if (len > 0) {
				if (!appendText(&result, &result_len, &result_cap, buf, (size_t)len) ||
				    !appendText(&result, &result_len, &result_cap, "\n", 1))
					failed = true;
				else
					addHist(buf);
			}
			break;
		}

		if (c == '\n' || c == '\r') {
			clearSuggestion();
			printf("\n");
			if (!appendText(&result, &result_len, &result_cap, buf, (size_t)len) ||
			    !appendText(&result, &result_len, &result_cap, "\n", 1)) {
				failed = true;
				break;
			}
			addHist(buf);
			if (!inputPending())
				break;
			len = cursor = 0;
			buf[0] = '\0';
			hist_count = historyCount();
			hist_idx = hist_count;
			continue;
		}
		else if (c == '\t') {
			// Pasted tabs are ignored, not completed
			if (!inputPending())
				completeTab(prompt, buf, &len, &cursor);
		}
		else if (c == 127 || c == '\b') {
			if (cursor > 0) {
				memmove(&buf[cursor - 1], &buf[cursor], len - cursor + 1);
				cursor--;
				len--;
				refLine(prompt, buf, cursor);
			}
		}
		else if (c == '\033') {
			char seq[2];
			if (read(STDIN_FILENO, &seq[0], 1) == 0)
				continue;
			if (read(STDIN_FILENO, &seq[1], 1) == 0)
				continue;

			if (seq[0] == '[') {
				if (seq[1] == 'A' && hist_idx > 0) {
					hist_idx--;
					strcpy(buf, historyGet(hist_idx));
					len = cursor = strlen(buf);
					refLine(prompt, buf, cursor);
				}
				else if (seq[1] == 'B') {
					if (hist_idx < hist_count - 1) {
						hist_idx++;
						strcpy(buf, historyGet(hist_idx));
					}
					else {
						hist_idx = hist_count;
						buf[0] = '\0';
					}
					len = cursor = strlen(buf);
					refLine(prompt, buf, cursor);
				}
				else if (seq[1] == 'C' && cursor < len) {
					cursor++;
					refLine(prompt, buf, cursor);
				}
				else if (seq[1] == 'D' && cursor > 0) {
					cursor--;
					refLine(prompt, buf, cursor);
				}
			}
		}
		else if (c >= 32 && c < 127 && len < MAX_LINE - 1) {
			memmove(&buf[cursor + 1], &buf[cursor], len - cursor + 1);
			buf[cursor++] = c;
			len++;
			refLine(prompt, buf, cursor);
		}
	}

	disableRaw();
	free(buf);
	if (failed) {
		free(result);
		return NULL;
	}
	if (result == NULL)
		result = calloc(1, sizeof(char));
	return result;
}

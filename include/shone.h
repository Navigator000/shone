#ifndef SHONE_H
#define SHONE_H

/* include packages */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <fcntl.h>
#include <sys/types.h>
#include <sys/wait.h>
#include <stdbool.h>
#include <signal.h>
#include <sys/ioctl.h>
#include <poll.h>
#include <termios.h>
#include <stdint.h>
#include <errno.h>
/*===================*/

/* color definitions */
#define BLACK "\033[30m"
#define RED "\033[31m"
#define GREEN "\033[32m"
#define YELLOW "\033[33m"
#define BLUE "\033[34m"
#define GRAY "\033[90m" // tab-suggestion.c
#define RESET "\033[0m"
/*===================*/

/* max definitions and other defs */
#define MAX_HISTORY 100
#define MAX_LINE 1024
#define MAX_MATCHES 128 // tab-completion.c, tab-suggestion.c
#define SYNTAX_ERROR 2
#define SHA256_HEX_SIZE (64 + 1)
#define SHA256_BYTES_SIZE 32
/*==============================*/

/* structs and enums */
typedef struct {
	char *input;
	int output_mode; // 0 none, 1 truncate (>), 2 append (>>)
	char *output;
} Redirect;

typedef enum {
	QUOTE_NONE,
	QUOTE_SINGLE,
	QUOTE_DOUBLE
} QuoteState;

typedef struct { /* plschecksum.c */
	int returnCode;
	char hex[65];
} createSHA;

typedef enum {
    BLACK_COLOR,
    RED_COLOR,
    GREEN_COLOR,
    YELLOW_COLOR,
    BLUE_COLOR,
    GRAY_COLOR,
    RESET_COLOR
} colors;


const char *COLOR_CODES[] = {
    "\033[30m", // BLACK_COLOR
    "\033[31m", // RED
    "\033[32m", // GREEN
    "\033[33m", // YELLOW
    "\033[34m", // BLUE
    "\033[90m", // GRAY
    "\033[0m"   // RESET
};

// Usage: printf("%sHello%s\n", COLOR_CODES[RED], COLOR_CODES[RESET]);

/* important variables */
extern volatile sig_atomic_t isOn;
extern volatile sig_atomic_t child_running;
/*========================================*/

/* src/input.c */
void disableRaw(void);
void enableRaw(void);
void refLine(const char *prompt, const char *buf, int cursor);
char *readCL(const char *prompt);
/*============================================================*/

/* src/history.c */
void addHist(const char *cmd);
void loadHistory(void);
void saveHistory(void);
int historyCount(void);
const char *historyGet(int index);
int builtin_history(char **args);
/*=================================*/

/* src/ui.c */
void printCentered(const char *color, const char *text);
const char *getOS(void);
int startup(void);
/*=======================================================*/

/* src/exec.c */
int execute_command(char **args);
/*==============================*/

/* src/multiline.c */
int execute_multiline(const char *input);
/*======================================*/

/* src/semicolon.c */
int execute_sequence(char *line, int (*run)(char *));
/*==================================================*/

/* src/redirect.c */
int parse_redirection(char **args, Redirect *redir);
int apply_redirection(const Redirect *redir);
int run_redirected_builtin(char **args, int (*run)(char **));
/*==========================================================*/

/* src/signals.c */
int shell_prompt(void);
void handler(int sig);
void onSignalReceived(int signum);
/*===============================*/

/* src/builtins/plsmake.c */
int builtin_plsmake(char **args);
/*==============================*/

/* src/tab-completion.c */
size_t findCompletion(const char *buf, int len, int cursor, const char **matches, size_t *typed, size_t *common);
void completeTab(const char *prompt, char *buf, int *len, int *cursor);
/*==============================================================================================================*/

/* src/tab-suggestion.c */
void showSuggestion(int column, const char *buf, int cursor);
void clearSuggestion(void);
/*==========================================================*/

/* src/builtins/plschecksum.c */
int run_plschecksum(char **args);
createSHA builtin_plschecksum(char **args);
/*=================================*/

/*src/builtins/syntax.c*/
int builtin_printHelp(char **args);
/*=====================*/

/* src/sayhi_asm.s*/
int sayhi_asm(char **args); // im so sorry this is so useless but i had to do it
/*========================*/

/* src/builtins/plsverify.c */
int builtin_verifyChkSm(char **args);

#endif

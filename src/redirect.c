#include <shone.h>

int parse_redirection(char **args, Redirect *redir) {
	redir->input = NULL;
	redir->output_mode = 0;
	redir->output = NULL;

	for (int i = 0; args[i] != NULL; i++) {
		int kind = 0; // 1 input, 2 output, 3 append
		char *path = NULL;
		int consumed = 0;
		
		if (args[i][0] == '\x01') {
    		args[i]++; /* strip sentinel and treat as normal literal argument */
    		continue;
		}

		if (strcmp(args[i], "<") == 0) {
			kind = 1;
			path = args[i + 1];
			consumed = 2;
		}
		else if (strcmp(args[i], ">") == 0) {
			kind = 2;
			path = args[i + 1];
			consumed = 2;
		}
		else if (strcmp(args[i], ">>") == 0) {
			kind = 3;
			path = args[i + 1];
			consumed = 2;
		}
		else if (args[i][0] == '<' && args[i][1] != '\0') {
			kind = 1;
			path = &args[i][1];
			consumed = 1;
		}
		else if (args[i][0] == '>' && args[i][1] == '>' && args[i][2] != '\0') {
			kind = 3;
			path = &args[i][2];
			consumed = 1;
		}
		else if (args[i][0] == '>' && args[i][1] != '\0' && args[i][1] != '>') {
			kind = 2;
			path = &args[i][1];
			consumed = 1;
		}

		if (kind == 0)
			continue;

		if (kind == 1 && redir->input != NULL) {
			fprintf(stderr, "shone: multiple input redirections are not supported\n");
			return -1;
		}
		if (kind != 1 && redir->output_mode != 0) {
			fprintf(stderr, "shone: multiple output redirections are not supported\n");
			return -1;
		}
		if (path == NULL || path[0] == '\0') {
			fprintf(stderr, "shone: syntax error: expected a file after '%s'\n", args[i]);
			return -1;
		}

		if (kind == 1)
			redir->input = path;
		else {
			redir->output_mode = kind == 2 ? 1 : 2;
			redir->output = path;
		}

		int j = i;
		while (args[j + consumed] != NULL) {
			args[j] = args[j + consumed];
			j++;
		}
		args[j] = NULL;
		i--;
	}
	return 0;
}

int open_redirect(const char *path, int flags, int target) {
	int fd = open(path, flags, 0644);
	if (fd == -1) {
		perror(path);
		return -1;
	}
	if (dup2(fd, target) == -1) {
		perror("dup2");
		close(fd);
		return -1;
	}
	if (fd != target)
		close(fd);
	return 0;
}

int apply_redirection(const Redirect *redir) {
	if (redir->input != NULL && open_redirect(redir->input, O_RDONLY, STDIN_FILENO) != 0)
		return -1;
	if (redir->output_mode == 1 && open_redirect(redir->output, O_WRONLY | O_CREAT | O_TRUNC, STDOUT_FILENO) != 0)
		return -1;
	if (redir->output_mode == 2 && open_redirect(redir->output, O_WRONLY | O_CREAT | O_APPEND, STDOUT_FILENO) != 0)
		return -1;
	return 0;
}

static int restore_descriptor(int saved, int target) {
	if (saved < 0)
		return 0;
	int restored = dup2(saved, target);
	if (restored == -1)
		perror("shone: restore descriptor");
	close(saved);
	return restored == -1 ? 1 : 0;
}

int run_redirected_builtin(char **args, int (*run)(char **)) {
	Redirect redir;
	if (parse_redirection(args, &redir) != 0)
		return 1;
	if (redir.input == NULL && redir.output_mode == 0)
		return run(args);

	int saved_input = -1, saved_output = -1;
	int status = 1;
	if (redir.input != NULL && (saved_input = dup(STDIN_FILENO)) == -1) {
		perror("shone: save stdin");
		return 1;
	}
	if (redir.output_mode != 0) {
		if (fflush(stdout) == EOF || (saved_output = dup(STDOUT_FILENO)) == -1) {
			perror("shone: save stdout");
			goto restore;
		}
	}

	if (apply_redirection(&redir) == 0) {
		status = run(args);
		if (saved_output >= 0 && fflush(stdout) == EOF) {
			perror("shone: flush redirected stdout");
			clearerr(stdout);
			status = 1;
		}
	}

restore:
	if (restore_descriptor(saved_output, STDOUT_FILENO) != 0)
		status = 1;
	if (restore_descriptor(saved_input, STDIN_FILENO) != 0)
		status = 1;
	return status;
}

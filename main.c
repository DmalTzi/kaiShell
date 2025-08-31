#include "header.h"

volatile sig_atomic_t sigint_flag = 0;

int main(void) {
	char	*input;
	char	**argv;
	int		argc;
	char	*input_status;

	input = malloc(sizeof(char) * 64);
	if (input < 0) {
		perror("malloc fail\n");
		return 1;
	}
	argv = malloc(sizeof(char *) * 64);
	if (argv < 0) {
		perror("malloc fail\n");
		return 1;
	}

	while (1) {
		printf("kaiShell:~ $ ");
		input_status = fgets(input, sizeof(char)*64, stdin);
		if (input_status == NULL) {
			free(argv);
			free(input);
			execlp("clear", "", NULL);
			return 0;
		}

		tokenizer(input, &argc, argv);

		if (argc == 0) continue;

		pid_t pid;
		pid = fork();
		if (pid < 0) {
			perror("cannot create child process\n");
			free(input);
			return 1;
		}
		if (pid == 0) {
			execvp(argv[0], argv);
			printf("kaiShell: %s command not found\n", argv[0]);
		}else {
			while(wait(NULL) != -1);
		}
	}
	free(argv);
	free(input);
	return 0;
}

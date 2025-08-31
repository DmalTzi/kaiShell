#include "header.h"

void tokenizer(char *input, int *argc, char **argv) {
	*argc = 0;
	if (input[0] == '\n') return;
	char *token;
	token = strtok(input, " \t\n");
	while (token != NULL) {
		argv[(*argc)++] = token;
		token = strtok(NULL, " \t\n");
	}
	argv[*argc] = NULL;
}

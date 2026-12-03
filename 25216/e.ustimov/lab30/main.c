#include <stdio.h>
#include <sys/socket.h>
#include <unistd.h>
#include <stdlib.h>
#define BUF_SIZE 1024 * 4


int main(int argc, char** argv) {



	if (argc >= 2) {
		FILE* text = fopen(argv[1], "r");
		if (text == NULL) {
			perror("ошибка открытия файла через fopen");
		}
		else {
			dup2(fileno(text), STDIN_FILENO);
		}
	}

	char* buf = malloc(sizeof(char) * BUF_SIZE);
	if (buf == NULL) {
		perror("ошибка выделения памяти через malloc");
		return 1;
	}

	while (read(STDIN_FILENO, buf, BUF_SIZE)) {

	}



	return 0;
}
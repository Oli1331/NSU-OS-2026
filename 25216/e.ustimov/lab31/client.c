#include <locale.h>
#include <stddef.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <sys/un.h>
#include <unistd.h>
#define BUF_SIZE 1024 * 4

int main(int argc, char **argv) {

	if (argc >= 2) {
		FILE *text = fopen(argv[1], "r");
		if (text == NULL) {
			perror("fopen");
		} else {
			dup2(fileno(text), STDIN_FILENO);
		}
	}

	char path_to_socket[] = "/tmp/socket_lab31";
	int fd;
	if ((fd = socket(AF_UNIX, SOCK_STREAM, 0)) == -1) {
		perror("socket");
		return 1;
	}
	struct sockaddr_un addr = {0};
	strcpy(addr.sun_path, path_to_socket);
	addr.sun_family = AF_UNIX;

	if (connect(fd, (struct sockaddr *)&addr,
				offsetof(struct sockaddr_un, sun_path) +
					strlen(path_to_socket)) == -1) {
		perror("ошибка connect");
		return 1;
	}

	int c;

	while ((c = getchar()) != EOF) {
		write(fd, &c, sizeof(unsigned char));
	}

	close(fd);
	close(STDIN_FILENO);

	return 0;
}
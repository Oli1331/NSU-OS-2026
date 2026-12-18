#include <locale.h>
#include <stddef.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <sys/un.h>
#include <unistd.h>
#define BUF_SIZE 64

int main(int argc, char **argv) {
	char buf[BUF_SIZE];
	sprintf(buf, "i'm %d!..\n", (int)getpid());
	int len = strlen(buf);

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
		perror("connect");
		return 1;
	}

	while (1) {
		if (write(fd, buf, len) <= 0) {
			perror("write");
			break;
		}
		sleep(1);
	}
	close(fd);
	close(STDIN_FILENO);

	return 0;
}
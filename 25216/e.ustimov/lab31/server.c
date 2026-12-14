#include <_inttypes.h>
#include <ctype.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/select.h>
#include <sys/socket.h>
#include <sys/types.h>
#include <sys/uio.h>
#include <sys/un.h>
#include <unistd.h>
#define SIZE_BUF 1024 * 4

#define MAX_COUNT_CLIENTS 10

int main(void) {
	int socket_fd;
	char socket_path[] = "/tmp/socket_lab31";
	if ((socket_fd = socket(AF_UNIX, SOCK_STREAM, 0)) == -1) {
		perror("socket");
		exit(EXIT_FAILURE);
	}

	unlink(socket_path);
	struct sockaddr_un addr = {0};
	addr.sun_family = AF_UNIX;
	strncpy(addr.sun_path, socket_path, sizeof(socket_path));

	if (bind(socket_fd, (struct sockaddr *)&addr, sizeof(addr)) == -1) {
		perror("bind");
		exit(EXIT_FAILURE);
	}

	if (listen(socket_fd, 1) == -1) {
		perror("listen");
		exit(EXIT_FAILURE);
	}

	int fd_clients[MAX_COUNT_CLIENTS];
	for (size_t i = 0; i < MAX_COUNT_CLIENTS; i++) {
		fd_clients[i] = -1;
	}

	fd_set read_set, cp_read_set;
	FD_ZERO(&read_set);
	FD_SET(socket_fd, &read_set);
	cp_read_set = read_set;
	int max_fd = socket_fd;
	int count_ready_fd;

	char buf[SIZE_BUF];
	while (1) {
		fflush(stdout);
		read_set = cp_read_set;
		count_ready_fd = select(max_fd + 1, &read_set, NULL, NULL, NULL);
		if (count_ready_fd < 0) {
			perror("select");
			exit(EXIT_FAILURE);
		}

		if (FD_ISSET(socket_fd, &read_set)) {
			int new_client = accept(socket_fd, NULL, NULL);
			int flag = 0;
			printf("©©© new client: %d\n", new_client);
			if (new_client == -1) {
				perror("accept");
				exit(EXIT_FAILURE);
			}
			for (size_t i = 0; i < MAX_COUNT_CLIENTS; i++) {
				if (fd_clients[i] == -1) {
					fd_clients[i] = new_client;
					flag = 1;
					break;
				}
			}
			if (flag == 0) {
				close(new_client);
			} else {
				FD_SET(new_client, &cp_read_set);
				max_fd = new_client > max_fd ? new_client : max_fd;
			}
		}

		for (size_t i = 0; i < MAX_COUNT_CLIENTS; i++) {
			int current_fd = fd_clients[i];
			if (current_fd != -1 && FD_ISSET(current_fd, &read_set)) {
				int n = read(current_fd, buf, SIZE_BUF);
				if (n <= 0) {
					close(current_fd);
					FD_CLR(current_fd, &cp_read_set);
					fd_clients[i] = -1;
				} else {

					for (int j = 0; j < n; j++) {
						putc(toupper(buf[j]), stdout);
					}
				}
			}
		}
	}

	for (int i = 0; i < MAX_COUNT_CLIENTS; i++) {
		if (fd_clients[i] != -1) {
			close(fd_clients[i]);
		}
	}
	close(socket_fd);
	unlink(socket_path);

	return 0;
}

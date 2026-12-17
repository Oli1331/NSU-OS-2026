all: client server lazy_client

client : client.c
	gcc client.c -o client -lsocket

server : server.c 
	gcc server.c -o server -lsocket

lazy_client : lazy_client.c
	gcc lazy_client.c -o lazy -lsocket

touch:
	touch client.c server.c lazy_client.c
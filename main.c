#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <unistd.h>

int main(int argc, char *argv[])
{
  char message[1024] = {"HTTP/1.1 200 OK\r\n"
                        "Content-Type: text/plain\r\n"
                        "Content-Length: 12\r\n"
                        "\r\n"
                        "Hello World\n"}; 

  int socket_descriptor = socket(AF_INET, SOCK_STREAM, 0);

  if (socket_descriptor == -1) {
    printf("Error, could not create socket");
    return EXIT_FAILURE;
  }

  struct sockaddr_in address;
  address.sin_family = AF_INET;
  address.sin_port = htons(8080);
  address.sin_addr.s_addr = htonl(INADDR_ANY);
  socklen_t addrlen = sizeof(address);

  if (bind(socket_descriptor, (struct sockaddr *) &address, addrlen) == -1) {
    printf("Error, could not bind with port");
    return EXIT_FAILURE;
  }

  if (listen(socket_descriptor, 10) == -1) {
    printf("Error, listen() failed");
    return EXIT_FAILURE;
  }

  while (1) {
    int client_fd = accept(socket_descriptor, NULL, NULL);
    send(client_fd, message, strlen(message), 0);
    close(client_fd);
  }

  close(socket_descriptor);
  return EXIT_SUCCESS;
} 

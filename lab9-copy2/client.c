#include <arpa/inet.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <unistd.h>

#define PORT 8000
#define BUF_SIZE 64
#define ADDR "127.0.0.1"

#define handle_error(msg)                                                                          \
  do {                                                                                             \
    perror(msg);                                                                                   \
    exit(EXIT_FAILURE);                                                                            \
  } while (0)

/*
 * Questions to answer at top of client.c:
 * (You should not need to change the code in client.c)
 * 1. What is the address of the server it is trying to connect to (IP address and port number).
 * Ans: The address and port number of the server it is trying to connect to is as defined above:
 *  a. ADDR: "127.0.0.1"
 *  b. PORT: 8000
 * 2. Is it UDP or TCP? How do you know?
 * Ans: It is a TCP. This is because on the 6th line of main, it says "sfd = socket(AF_INET,
 * SOCK_STREAM, 0);". From the lecture slides we know that SOCK_STREAM is for TCP (while SOCK_DGRAM
 * is for UDP).
 * 3. The client is going to send some data to the server. Where does it get this data from? How can
 * you tell in the code?
 * Ans: This data comes from when we read the standard input in the line "read (STDIN_FILENO, buf,
 * BUF_SIZE).
 * 4. How does the client program end? How can you tell that in the code?
 * Ans: The loop keeps going on till the condition num_read = read(STDIN_FILENO, buf, BUF_SIZE)) >
 * 1. So when that loop condition doesn't meet anymore, the code will likely just keep running till
 * we CTRL+C out of it. Otherwise if num_read == -1 as shown in the next loop, the code will exit
 * with an error. At the end it will do close(sfd) and exit(EXIT_SUCCESS); ending the program
 * normally.
 */
int main() {
  struct sockaddr_in addr;
  int sfd;
  ssize_t num_read;
  char buf[BUF_SIZE];

  sfd = socket(AF_INET, SOCK_STREAM, 0);
  if (sfd == -1) {
    handle_error("socket");
  }

  memset(&addr, 0, sizeof(struct sockaddr_in));
  addr.sin_family = AF_INET;
  addr.sin_port = htons(PORT);
  if (inet_pton(AF_INET, ADDR, &addr.sin_addr) <= 0) {
    handle_error("inet_pton");
  }

  int res = connect(sfd, (struct sockaddr *)&addr, sizeof(struct sockaddr_in));
  if (res == -1) {
    handle_error("connect");
  }

  while ((num_read = read(STDIN_FILENO, buf, BUF_SIZE)) > 1) {
    if (write(sfd, buf, num_read) != num_read) {
      handle_error("write");
    }
    printf("Just sent %zd bytes.\n", num_read);
  }

  if (num_read == -1) {
    handle_error("read");
  }

  close(sfd);
  exit(EXIT_SUCCESS);
}

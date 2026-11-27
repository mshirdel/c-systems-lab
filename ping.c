#include <bits/time.h>
#include <netinet/in.h>
#include <stdio.h>
#include <stdint.h>
#include <string.h>
#include <sys/types.h>
#include <time.h>
#include <unistd.h>
#include <arpa/inet.h>
#include <sys/socket.h>

struct icmp_echo {
  uint8_t type;
  uint8_t code;
  uint16_t checksum;
  uint16_t id;
  uint16_t seq;
};

#define ECHO_REPLY 0
#define ECHO_REQUEST 8

static uint16_t checksum(void *buf, int len) {
  uint32_t sum = 0;
  uint16_t *p = buf;
  for (; len>1; len -=2) {
    sum += *p++;
  }
  if (len == 1) 
    sum += *(uint8_t *)p;
  sum = (sum >> 16) + (sum & 0xffff);
  sum += sum >> 16;
  return (uint16_t)~sum;
}

static void hexdump(const uint8_t *b, ssize_t n) {
  for (ssize_t i = 0 ; i <n; i++)
    printf("%02x%c", b[i], (i % 16 == 15 || i == n - 1) ? '\n' : ' ');
}

static double now_ms(void) {
  struct timespec ts;
  clock_gettime(CLOCK_MONOTONIC, &ts);
  return ts.tv_sec * 1000.0 + ts.tv_nsec / 1e6;
}

int main(int argc, char **argv) {
  if (argc != 2) {
    fprintf(stderr, "usage: %s <ipv4>\n", argv[0]);
    return 1;
  }

  struct sockaddr_in dst = {.sin_family = AF_INET};
  if (inet_pton(AF_INET, argv[1], &dst.sin_addr) != 1) {
    fprintf(stderr, "bad address\n");
    return 1;
  }

  int fd = socket(AF_INET, SOCK_RAW, IPPROTO_ICMP);
  if (fd < 0) {
    perror("socket");
    return 1;
  }

  uint16_t id =  getpid() & 0xffff;

  struct icmp_echo req;
  memset(&req, 0, sizeof req);
  req.type = ECHO_REQUEST;
  req.id = htons(id);
  req.seq = htons(1);
  req.checksum = checksum(&req, sizeof req);

  double t0 = now_ms();
  if (sendto(fd, &req, sizeof req, 0, (struct sockaddr *)&dst, sizeof dst) < 0) {
    perror("sendto");
    return 1;
  }

  printf("sent %zu bytes to %s, waiting...\n", sizeof req, argv[1]);

  uint8_t buf[1024];
  for (;;) {
    ssize_t n = recvfrom(fd, buf, sizeof buf, 0, NULL, NULL);
    if (n < 0) {
      perror("recvfrom");
      return 1;
    }

    printf("--- received %zd bytes ---\n", n);
    hexdump(buf, n);

    int ihl = (buf[0] & 0x0f) * 4; // IP header length in bytes
    if (n < ihl + (ssize_t)sizeof(struct icmp_echo)) continue;

    uint8_t ttl = buf[8];
    struct icmp_echo *rep = (struct icmp_echo *)(buf + ihl);

    printf("ihl=%d type=%u code=%u id=%u seq=%u ttl=%u\n",
           ihl, rep->type, rep->code,
           ntohs(rep->id), ntohs(rep->seq), ttl);

    if (rep->type == ECHO_REPLY && ntohs(rep->id) == id) {
      double rtt = now_ms() - t0;
      printf("%zd bytes from %s: icmp_seq=%u ttl=%u time=%.3f ms\n",
           n - ihl, argv[1], ntohs(rep->seq), ttl, rtt);

      break;
    }
  }

  close(fd);
  return 0;
}

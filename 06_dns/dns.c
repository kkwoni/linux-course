#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

#define DNS_SERVER_PORT 53
#define DNS_SERVER_IP "114.114.114.114"

struct dns_header
{

    unsigned short id;
    unsigned short flags;

    unsigned short questions;
    unsigned short anwser;

    unsigned short authority;
    unsigned short additional;
};

struct dns_question
{

    int length;
    unsigned short qtype;
    unsigned short qclass;
    unsigned char *name;
};

int dns_create_header(struct dns_header *header)
{

    if (header == NULL)
        return -1;
    memset(header, 0, sizeof(struct dns_header));

    srandom(time(NULL));
    header->id = random();

    header->flags = htons(0x0100);
    header->questions = 1;

    return 0;
}

int dns_create_question(struct dns_question *question, const char *hostname)
{

    if (question == NULL || hostname == NULL)
        return -1;
    memset(question, 0, sizeof(struct dns_question));

    question->name = (char *)malloc(strlen(hostname) + 2);
    if (question->name == NULL)
    {
        return -2;
    }

    question->length = strlen(hostname) + 2;

    question->qtype = htons(1);
    question->qclass = htons(1);

    const char delim[2] = ".";
    char *qname = question->name;

    char *hostname_dup = strdup(hostname);
    char *token = strtok(hostname_dup, delim);

    while (token != NULL)
    {

        size_t len = strlen(token);

        *qname = len;
        qname++;

        strncpy(qname, token, len);
        qname += len;

        token = strtok(NULL, delim);
    }

    *qname = 0;
    qname++;

    free(hostname_dup);
}

int dns_build_request(struct dns_header *header, struct dns_question *question, char *request)
{
}

int dns_client_commit(const char *domain)
{

    int sockfd = socket(AF_INET, SOCK_DGRAM, 0);
    if (sockfd < 0)
        return -1;

    struct sockaddr_in servaddr = {0};
    servaddr.sin_family = AF_INET;
    servaddr.sin_port = htons(DNS_SERVER_PORT);
    servaddr.sin_addr.s_addr = inet_addr(DNS_SERVER_IP);

    struct dns_header header = {0};
    dns_create_header(&header);

    struct dns_question question = {0};
    dns_create_question(&question, domain);

    char request[1024] = {0};
    int length = dns_build_request(&header, &question, request);

    sendto(sockfd, request, length, 0, (struct sockaddr *)&servaddr, sizeof(servaddr));
}
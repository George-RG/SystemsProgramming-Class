#include "clientUtil.hpp"

#include <cstring>

#include <sys/socket.h>
#include <netinet/in.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <netdb.h>

int connectToServer(const char* ip,const int port){
    int sockfd;
    struct sockaddr_in serv_addr;
    struct hostent *server;

    sockfd = socket(AF_INET, SOCK_STREAM, 0);
    if (sockfd < 0){
        Logger::error("Error opening socket");
        Logger::error(strerror(errno));
        return -1;
    }

    server = gethostbyname(ip);
    if (server == NULL) {
        Logger::error("No such host");
        return -1;
    }

    bzero((char *) &serv_addr, sizeof(serv_addr));
    serv_addr.sin_family = AF_INET;
    bcopy((char *)server->h_addr, (char *)&serv_addr.sin_addr.s_addr, server->h_length);
    serv_addr.sin_port = htons(port);

    if (connect(sockfd,(struct sockaddr *) &serv_addr,sizeof(serv_addr)) < 0){
        Logger::error("Error connecting to server");
        Logger::error(strerror(errno));
        return -1;
    }

    return sockfd;
}

void showHelp(void)
{
    printf("Usage: ./jobCommmander [serverName] [portNum] [Command] [CommandOptions]\n");
    printf("serverName\t\tThe hostname of the server\n");
    printf("portNum   \t\tThe port number of the server\n");
    printf("Commands:\n");
    printf("   %-15s\tShows this help message\n","help");
    printf("   %-15s\tStarts a new Job\n","issueJob");
    printf("   %-15s\tChanges the number of possible concurrently executed jobs\n","setConcurrency");
    printf("   %-15s\tStops a running Job or removes a queued job from the queue\n","stop");
    printf("   %-15s\tShows info about the currently running or queued jobs\n","poll");
    printf("   %-15s\tTerminate the jobExecutorServer\n","exit");
    printf("\nUse jobCommander [command] -h for more information on a command and its options\n");
}
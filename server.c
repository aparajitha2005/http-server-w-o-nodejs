#include<stdio.h>
#include<stdlib.h>
#include<sys/socket.h>
#include<netinet/in.h>
#include<unistd.h>
int main(){
printf("hello from server.c\n");

//standard file descriptors
printf("std input: 0\n");
printf("std output: 1\n");
printf("std error : 2\n");

//socket creation
int sckt = socket(AF_INET , SOCK_STREAM , 0);
//socket error handling
if (sckt == -1){
perror("socket failed");
return 1;
}
//print socket
printf("socket fd : %d\n", sckt);


//bind declaration
struct sockaddr_in inaddress = {0};
inaddress.sin_family = AF_INET;
inaddress.sin_port = htons(8080);
inaddress.sin_addr.s_addr = htonl(INADDR_ANY);

//implementing bind
int bind_status = bind(sckt , (struct sockaddr *)&inaddress , sizeof(inaddress));

//bind error handling
if (bind_status == -1){
perror("bind failed");
close(sckt); //We close the socket because we don't need it if binding fails.
return 1;
}

//listen
int listen_status = listen(sckt , 5);

//listen error handling
if (listen_status == -1){
perror("listen failed");
close(sckt);
return 1;
}

printf("server is listening on port 8080\n");

//accept
int client_fd = accept(sckt , NULL, NULL); //null , null - client address , client address length

//accept error handling
if (client_fd == -1){
perror("accept failed");
close(sckt);
return 1;
}

printf("a client has connected. client fd is %d\n" , client_fd);

//buffer declaration
char buffer[4096];
//receive
int received = recv(client_fd , buffer , sizeof(buffer) - 1 , 0);

if (received > 0){
buffer[received] = '\0';
printf("request received: \n%s\n" , buffer);
}

char body[] = "hello from server.c this is a http server without node.js written in C";
char response[1024];
//response
int response_length = snprintf(response, sizeof(response),
"HTTP/1.1 200 OK\r\n"
"Content-Type: text/plain\r\n"
"Content-Length: %d\r\n"
"Connection: close\r\n"
"\r\n"
"%s",
(int
)(sizeof(body) - 1), body);
//send
int sent_bytes = send(client_fd ,  response , sizeof(response) - 1 , 0);
printf("bytes sent : %d\n" , sent_bytes);


return 0;
}


#include <iostream>
#include <sys/socket.h>
#include <netinet/in.h>
#include <unistd.h>
#include <cstring>

int main () {

    int clinetSocket = socket(AF_INET, SOCK_STREAM, 0);
    if(clinetSocket < 0){
        std::cerr <<"failed to create client socket"<<'\n';
        return -1;
    }

    sockaddr_in serverAddr;
    serverAddr.sin_family = AF_INET;
    serverAddr.sin_addr.s_addr = INADDR_ANY;
    serverAddr.sin_port = htons(8080);

    std::cout<<"connecting to server"<<'\n';

    if(connect(clinetSocket, (struct sockaddr*)&serverAddr, sizeof(serverAddr)) < 0){
        std::cerr<<"Failed to connecting server ...."<<'\n';
        close(clinetSocket);
        return -1;

    }

    std::cout<<"Connected to server"<<'\n';
    while(true){
        int x; int y;
        std::cout<<"Input Numbers : ";
        std::cin>>x >> y;
        std::string str;
        str = std::to_string(x)+'_'+ std::to_string(y);



        int byteSend = send(clinetSocket, str.c_str(), str.length(), 0);
        if(byteSend <= 0){
            std::cerr<<"Failed to send messages to server"<<'\n';
            break;
        }

        char buffer[1024] = {0};
        recv(clinetSocket, buffer, sizeof(buffer), 0);

        std::cout<<"Result of addition : "<<buffer<<'\n';
    }
    close(clinetSocket);
    std::cout<<"connection closed"<<'\n';
    return 0;


}
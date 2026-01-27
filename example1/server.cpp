#include <iostream>
#include <sys/socket.h>
#include <netinet/in.h>
#include <unistd.h>
#include <string>

struct Numbers{
    int a;
    int b;
};

Numbers parseStr(char* buffer){
    int i = 0;
    Numbers temp;
    std::string str="";
    while(buffer[i] !='\0' ){
        if(buffer[i] == '_'){
            i++;
            temp.a = stoi(str);
            str.clear();
        }
        str += buffer[i];
        i++;
    }
    temp.b = stoi(str);
    return temp;

}

int add(int a, int b) {
    return a+b;
}

int main() {

    int serversocket =  socket(AF_INET, SOCK_STREAM, 0);
    if(serversocket < 0 ){
        std::cerr<<"Failed to create server socket"<<'\n';
        return -1;
    }

    sockaddr_in serverAddr;
    serverAddr.sin_addr.s_addr = INADDR_ANY;
    serverAddr.sin_family = AF_INET;
    serverAddr.sin_port = htons(8080);
    

    if(bind(serversocket, (struct sockaddr*)&serverAddr, sizeof(serverAddr)) < 0){
        std::cerr<<"Failed to bind server socket"<<'\n';
        close(serversocket);
        return -1;
    }

    if(listen(serversocket, 5) < 0 ){
        std::cerr<<"Failed to listen on socket"<<'\n';
        close(serversocket);
        return -1;
    }

    std::cout<<"server listening on port : "<<ntohs(serverAddr.sin_port)<<'\n';

    int clientSocket = accept(serversocket, nullptr, nullptr);
    if(clientSocket < 0 ){
        std::cerr<<"failed to accept client connection"<<'\n';
        close(serversocket);
        return -1;
    }

    std::cout <<"client connected"<<'\n';
    while(true){

        char buffer[1024] = {0};
        int byteRecieve = recv(clientSocket, buffer, sizeof(buffer), 0);
        if(byteRecieve <= 0){
            std::cerr<<"Client disconnected"<<'\n';
            break;
        }

        std::cout<<"Message recieved : "<<buffer<<'\n';

        std::string str;

        Numbers obj = parseStr(buffer);
        int res = add(obj.a, obj.b);
        std::string resStr = std::to_string(res);

        send(clientSocket, resStr.c_str(), resStr.length(), 0);


    }
    close(serversocket);
    close(clientSocket);
    return 0;
}
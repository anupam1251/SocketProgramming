#include <iostream>
#include <sys/socket.h>
#include <netinet/in.h>
#include <unistd.h>
#include <cstring>

int main() {

    //client socket
    int clientSocket = socket(AF_INET, SOCK_STREAM, 0);
    if (clientSocket < 0) {
        std::cerr << "Failed to create socket" << std::endl;
        return 1;
    }

    //defining server address
    sockaddr_in serverAddress;
    serverAddress.sin_family = AF_INET;
    serverAddress.sin_port = htons(8080);
    serverAddress.sin_addr.s_addr = INADDR_ANY;

    //connect to server
    std::cout << "Connecting to server..." << std::endl;
    if (connect(clientSocket, (struct sockaddr*)&serverAddress, sizeof(serverAddress)) < 0) {
        std::cerr << "Failed to connect to server" << std::endl;
        close(clientSocket);
        return 1;
    }

    std::cout << "Connected to server!" << std::endl;

    //send data to server in a loop
    while (true) {
        std::string message;
        std::cout << "Enter message (or 'quit' to exit): ";
        std::getline(std::cin, message);

        if (message == "quit") {
            break;
        }

        int bytesSent = send(clientSocket, message.c_str(), message.length(), 0);
        if (bytesSent < 0) {
            std::cerr << "Failed to send message" << std::endl;
            break;
        }
    }

    //close client socket
    close(clientSocket);
    std::cout << "Connection closed" << std::endl;

    return 0;
}
#include <iostream>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <string.h>
#include <unistd.h>
#include <string>

using namespace std;

int main() {
    int sock = socket(AF_INET, SOCK_STREAM, 0);
    if (sock < 0) {
        cout << "Failed to create socket" << endl;
        return 1;
    }
    
    struct sockaddr_in serverAddr;
    serverAddr.sin_family = AF_INET;
    serverAddr.sin_port = htons(12345);
    serverAddr.sin_addr.s_addr = inet_addr("127.0.0.1");
    
    if (connect(sock, (struct sockaddr*)&serverAddr, sizeof(serverAddr)) < 0) {
        cout << "Failed to connect to server" << endl;
        close(sock);
        return 1;
    }
    
    cout << "Connected to server" << endl;
    
    // Test insert operation that was causing segfault
    string request = "{\"database\":\"security_db\",\"operation\":\"insert\",\"collection\":\"security_events\",\"data\":[{\"test\":\"initial\"}]}";
    
    cout << "Sending request: " << request << endl;
    send(sock, request.c_str(), request.length(), 0);
    
    char buffer[4096];
    int bytes = recv(sock, buffer, sizeof(buffer)-1, 0);
    if (bytes > 0) {
        buffer[bytes] = '\0';
        cout << "Response: " << buffer << endl;
    }
    
    close(sock);
    cout << "Test completed" << endl;
    return 0;
}
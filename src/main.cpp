#include <iostream> 
#include <string> 
#include <cstdio>       

#include <sys/socket.h> 
#include <netinet/in.h> 
#include <unistd.h> 

using namespace std;

int main(){
    int server_fd, client_fd;
    server_fd = socket(AF_INET, SOCK_STREAM, 0);
    if(server_fd < 0){
        perror("Eroare la socket");
        return 1;
    }
    int opt = 1;
    if(setsockopt(server_fd, SOL_SOCKET, SO_REUSEADDR, &opt, sizeof(opt)) < 0){
        perror("Eroare la setsockopt");
        return 1;
    }
    sockaddr_in addr{};
    addr.sin_family = AF_INET;
    addr.sin_addr.s_addr = INADDR_ANY;
    addr.sin_port = htons(8080);

    if(bind(server_fd, reinterpret_cast<sockaddr*>(&addr), sizeof(addr)) < 0){
        perror("Eroare la bind");
        return 1;
    }

    if(listen(server_fd, SOMAXCONN) < 0){
        perror("Eroare la listen");
        return 1;
    }
    cout << "Server pornit pe portul 8080...\n";

    while(true){
        client_fd = accept(server_fd, nullptr, nullptr);
        if(client_fd < 0){
            perror("Eroare la accept");
            continue;
        }
        char buffer[4096];
        ssize_t bytes_read = recv(client_fd, buffer, sizeof(buffer) - 1, 0);

        if(bytes_read > 0){
            buffer[bytes_read] = '\0';
            cout<<buffer;
            string response =
            "HTTP/1.1 200 OK\r\n"
            "Content-Type: text/plain\r\n"
            "Content-Length: 13\r\n"
            "\r\n"
            "Hello, World!";
            ssize_t bytes_send = send(client_fd, response.c_str(), response.size(), 0);
            if(bytes_send < 0){
                perror("Eroare la send");
            }
        }
        close(client_fd);
    }
    close(server_fd);
    return 0;
}
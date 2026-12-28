#include <iostream> 
#include <string> 
#include <cstdio>       

#include <sys/socket.h> 
#include <netinet/in.h> 
#include <unistd.h> 
#include "Http.hpp"
#include "Router.hpp"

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
    Router router;

    while(true){
        client_fd = accept(server_fd, nullptr, nullptr);
        if(client_fd < 0){
            perror("Eroare la accept");
            continue;
        }
        auto raw = readHttpRequest(client_fd);
        if(raw){
            auto req = parseHttpRequest(*raw);
            HttpResponse res;

            if(req){
                cout<< req->method << " " << req->path << "\n";
                res = router.handle(*req);
            }
            else{
                res.status_code = 400;
                res.status_text = "Bad Request";
                res.headers["Content-Type"] = "application/json";
                res.body = "{\"error\":\"Cerere invalida\"}";
            }
            sendAll(client_fd, res.build_string());
        }
        else{
            HttpResponse res;
            res.status_code = 400;
            res.status_text = "Bad Request";
            res.headers["Content-Type"] = "application/json";
            res.body = "{\"error\":\"Cerere invalida\"}";
            sendAll(client_fd, res.build_string());
        }
        close(client_fd);
    }
    close(server_fd);
    return 0;
}
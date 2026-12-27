#pragma once

#include <optional>
#include <string>  
#include <unordered_map> 

struct HttpRequest{
    std::string method;
    std::string path;
    std::string version;
    std::unordered_map<std::string, std::string> headers;
    std::string body;
};

struct HttpResponse{
    int status_code;
    std::string status_text;
    std::unordered_map<std::string, std::string> headers;
    std::string body;

    std::string build_string() const;
};

optional<string> readHttpRequest(int client_fd);
optional<HttpRequest> parseHttpRequest(const string& raw);
bool sendAll(int client_fd, const string& data);
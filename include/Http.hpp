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

std::optional<std::string> readHttpRequest(int client_fd);
std::optional<HttpRequest> parseHttpRequest(const std::string& raw);
bool sendAll(int client_fd, const std::string& data);
#include "Http.hpp"

#include <sys/socket.h> 
#include <sstream>    
#include <algorithm>    
#include <cctype>    

using namespace std;

string HttpResponse::build_string() const{
    ostringstream oss;

    oss<<"HTTP/1.1 " << status_code << " " << status_text << "\r\n";

    for(const auto& [key, value] : headers){
        oss << key << ": " << value << "\r\n";
    }

    if(headers.find("Content-Length") == headers.end()){
        oss << "Content-Length: "<<body.size() << "\r\n";
    }

    oss << "\r\n" << body;

    return oss.str();
}

bool sendAll(int client_fd, const string& data){
    size_t total_bytes = 0;
    while(total_bytes < data.size()){
        ssize_t bytes_sent = send(client_fd, data.c_str() + total_bytes, data.size() - total_bytes, MSG_NOSIGNAL);
        if(bytes_sent <= 0){
            return false;
        }
        total_bytes += static_cast<size_t>(bytes_sent);
    }
    return true;
}

optional<HttpRequest> parseHttpRequest(const string& raw){
    HttpRequest req;
    size_t header_end = raw.find("\r\n\r\n");
    if(header_end == string::npos){
        return nullopt;
    }

    string header_part = raw.substr(0, header_end);
    string body_part = raw.substr(header_end + 4);
    req.body = body_part;
    size_t first_line_end = header_part.find("\r\n");
    string first_line;
    if(first_line_end == string::npos){
        first_line = header_part;
    }
    else{
        first_line = header_part.substr(0, first_line_end);
    }
    istringstream iss(first_line);
    if(!(iss >> req.method >> req.path >> req.version)){
        return nullopt;
    }

    if(first_line_end != string::npos){
        size_t pos = first_line_end + 2;
        while(pos < header_part.size()){
            size_t line_end = header_part.find("\r\n", pos);
            string line;
            if(line_end == string::npos){
                line = header_part.substr(pos);
                pos = header_part.size();
            }
            else{
                line = header_part.substr(pos, line_end - pos);
                if(line.empty()){
                    pos = line_end + 2;
                    continue;
                }
                pos = line_end + 2;
            }
            size_t sep = line.find(":");
            if(sep == string::npos){
                return nullopt;
            }
            
            string key = line.substr(0, sep);
            string value = line.substr(sep + 1);

            size_t start = value.find_first_not_of(" \t");
            if (start == string::npos) {
                value = "";
            } else {
                size_t end = value.find_last_not_of(" \t");
                value = value.substr(start, end - start + 1);
            }

            req.headers[key] = value;
            
        }
    }
    return req;
}

int main(){

}
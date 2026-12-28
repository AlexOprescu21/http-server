#pragma once

#include "Http.hpp"

class Router{
public:
    HttpResponse handle(const HttpRequest& req);

private:
    HttpResponse home();
    HttpResponse listTasks();
    HttpResponse createTask(const HttpRequest& req);
    HttpResponse getTask(int id);
    HttpResponse updateTask(int id, const HttpRequest& req);
    HttpResponse deleteTask(int id);
    HttpResponse makeResponse(int code, const std::string& text, const std::string& body);
    HttpResponse makeError(int code, const std::string& text, const std::string& message);
    std::optional<std::string> readTitle(const std::string& body);
};


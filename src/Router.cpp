#include "Router.hpp"
#include <nlohmann/json.hpp>

using namespace std;

using json = nlohmann::json;

HttpResponse Router::makeResponse(int code, const string& text, const string& body){
    HttpResponse res;
    res.status_code = code;
    res.status_text = text;
    res.headers["Content-Type"] = "application/json";
    res.body = body;
    return res;
}

HttpResponse Router::home(){
    json body = {{"message", "Hello world"}};
    return makeResponse(200, "Ok", body.dump());
}

HttpResponse Router::listTasks(){
    json body = json::array();
    return makeResponse(200, "Ok", body.dump());
}

HttpResponse Router :: getTask(int id){
    json body = {{"id", id}, {"title", "Task de proba"}};
    return makeResponse(200, "Ok", body.dump());
}

HttpResponse Router::createTask(const HttpRequest& req){
    auto title = readTitle(req.body);

    if(!title){
        return makeError(400, "Bad Request", "JSON invalid sau lipseste title");
    }
    json body = {{"id", 1}, {"title", *title}};

    return makeResponse(201, "Created", body.dump());
}

HttpResponse Router::updateTask(int id, const HttpRequest& req){
    auto title = readTitle(req.body);

    if(!title){
        return makeError(400, "Bad Request", "JSON invalid sau lipseste title");
    }
    json body = {{"id", id}, {"title", *title}};

    return makeResponse(200, "Ok", body.dump());
}

HttpResponse Router::deleteTask(int id){
    json body = {{"message", "Task sters"}, {"id", id}};
    return makeResponse(200, "Ok", body.dump());
}

HttpResponse Router::handle(const HttpRequest& req){
    if(req.path == "/"){
        if(req.method == "GET") 
            return home();
        return makeError(405, "Method not allowed", "Metoda nepermisa");
    }

    if(req.path == "/tasks"){
        if(req.method == "GET")
            return listTasks();
        if(req.method == "POST")
            return createTask(req);
        return makeError(405, "Method not allowed", "Metoda nepermisa");
    }

    if(req.path.rfind("/tasks/", 0) == 0){
        std::string idText = req.path.substr(7);
        if(idText.empty() || idText.size() > 9 ||
        idText.find_first_not_of("0123456789") != std::string::npos)
            return makeError(400, "Bad Request", "ID invalid");

        int id = std::stoi(idText);
        if(req.method == "GET")
            return getTask(id);
        if(req.method == "DELETE")
            return deleteTask(id);
        if(req.method == "PUT")
            return updateTask(id, req);

        return makeError(405, "Method not allowed", "Metoda nepermisa");
    }

    return makeError(404, "Not Found", "Ruta inexistenta");
}

HttpResponse Router::makeError(int code, const string& text, const string& message){
    json body = {{"error", message}};
    return makeResponse(code, text, body.dump());
}

optional<string> Router::readTitle(const string& body){
    json data = json::parse(body, nullptr, false);

    if(data.is_discarded() || !data.is_object())
        return nullopt;

    if(!data.contains("title") || !data["title"].is_string())
        return nullopt;

    string title = data["title"];
    if(title.empty())
        return nullopt;

    return title;
}
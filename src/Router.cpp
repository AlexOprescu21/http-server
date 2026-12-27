#include "Router.hpp"

using namespace std;

HttpResponse Router::makeResponse(int code, const string& text, const string& body){
    HttpResponse res;
    res.status_code = code;
    res.status_text = text;
    res.headers["Content-Type"] = "text/plain";
    res.body = body;
    return res;
}

HttpResponse Router::home(){
    return makeResponse(200, "Ok", "Hello world");
}

HttpResponse Router::listTasks(){
    return makeResponse(200, "Ok", "Afisare task-uri");
}

HttpResponse Router :: getTask(int id){
    string s = to_string(id);
    string text = "Task ul cu id-ul " + s;
    return makeResponse(200, "Ok", text);
}

HttpResponse Router::createTask(const HttpRequest& req){
    if(req.body.empty()){
        return makeResponse(400, "Bad Request", "Lipseste body");
    }
    return makeResponse(201, "Created", "Adaugare task");
}

HttpResponse Router::updateTask(int id, const HttpRequest& req){
    if(req.body.empty()){
        return makeResponse(400, "Bad Request", "Lipseste body");
    }
    string s = to_string(id);
    string text = "Modificare task cu id " + s;
    return makeResponse(200, "Ok", text);
}

HttpResponse Router::deleteTask(int id){
    string s = to_string(id);
    string text = "Stergere task cu id " + s;
    return makeResponse(200, "Ok", text);
}

HttpResponse Router::handle(const HttpRequest& req){
    if(req.path == "/"){
        if(req.method == "GET") 
            return home();
        return makeResponse(405, "Method not allowed", "Metoda nepermisa");
    }

    if(req.path == "/tasks"){
        if(req.method == "GET")
            return listTasks();
        if(req.method == "POST")
            return createTask(req);
        return makeResponse(405, "Method not allowed", "Metoda nepermisa");
    }

    if(req.path.rfind("/tasks/", 0) == 0){
        std::string idText = req.path.substr(7);
        if(idText.empty() || idText.size() > 9 ||
        idText.find_first_not_of("0123456789") != std::string::npos)
            return makeResponse(400, "Bad Request", "ID invalid");

        int id = std::stoi(idText);
        if(req.method == "GET")
            return getTask(id);
        if(req.method == "DELETE")
            return deleteTask(id);
        if(req.method == "PUT")
            return updateTask(id, req);

        return makeResponse(405, "Method not allowed", "Metoda nepermisa");
    }

    return makeResponse(404, "Not Found", "Ruta inexistenta");
}
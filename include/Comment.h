#pragma once
#include <string>
#include <ctime>

using namespace std;

class User;  
class Page;  

class Comment {
public:
    Comment(const std::string& text, User* author);
    Comment(const std::string& text, Page* author);
    ~Comment();
    
    const std::string& getText() const { return text; }
    std::string getAuthorName() const;
    std::time_t getTimestamp() const { return timestamp; }
    void display() const;

    User* getAuthor() const { return authorUser; }

private:
    std::string text;
    std::time_t timestamp;
    User* authorUser;  
    Page* authorPage;  
};
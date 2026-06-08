#pragma once
#include <string>
#include <vector>
#include "Post.h"

class User;  

class Page {
public:
    Page(const std::string& id, const std::string& name, User* owner);
    ~Page();

    void addPost(Post* post);
    Post* getPost(int index) const;
    int getPostCount() const { return posts.size(); }
    
    const std::string& getName() const { return name; }
    const std::string& getId() const { return id; }
    User* getOwner() const { return owner; }

private:
    std::string id;
    std::string name;
    User* owner;
    std::vector<Post*> posts;
};
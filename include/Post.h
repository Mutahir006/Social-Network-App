#pragma once
#include <string>
#include <vector>
#include <ctime>
#include "Comment.h"
using namespace std;

class User;  
class Page;  

class Post {
private:
    std::vector<Comment*> comments;
    int commentCount = 0;

protected:
    std::string id;
    std::string text;
    time_t sharedDate;
    int likesCount;
    User** likedBy;       
    int likedByCapacity;
    int likedByCount;

public:
    Post(const std::string& id, const std::string& text, time_t sharedDate);
    virtual ~Post();
    
    void addLike(User* user);
    virtual void display() const; 

    const std::string& getId() const { return id; }
    time_t getSharedDate() const { return sharedDate; }
    const std::string& getText() const { return text; }
    void addComment(Comment* comment);
    Comment* getComment(int index) const;
    int getCommentCount() const { return comments.size(); }
    int getLikesCount() const { return likesCount; }
    const std::vector<Comment*>& getComments() const { return comments; }
    User* getLike(int index) const;

protected:
    void expandLikedBy();
};
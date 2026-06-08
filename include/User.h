#pragma once
#include <string>
#include <vector>
#include "Post.h"
#include "Page.h"

class User {
public:
    User(const std::string& id, const std::string& name);
    ~User();

    void addPost(Post* post);
    void addFriend(User* friend_user);
    void likePage(Page* page);
    
    const std::string& getName() const { return name; }
    const std::string& getId() const { return id; }
    
    Post* getPost(int index) const;
    User* getFriend(int index) const;
    Page* getLikedPage(int index) const;
    
    int getPostCount() const { return posts.size(); }
    int getFriendCount() const { return friends.size(); }
    int getLikedPagesCount() const { return likedPages.size(); }

    const std::vector<Page*>& getLikedPages() const { return likedPages; }
    const std::vector<User*>& getFriends() const { return friends; }

private:
    std::string id;
    std::string name;
    std::vector<Post*> posts;
    std::vector<User*> friends;
    std::vector<Page*> likedPages;
};
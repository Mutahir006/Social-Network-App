#include "../include/User.h"
#include <iostream>

User::User(const std::string& id, const std::string& name)
    : id(id), name(name) {}

User::~User() {
    for (auto post : posts) {
        delete post;
    }
}

void User::addPost(Post* post) {
    if (post) {
        posts.push_back(post);
    }
}

void User::addFriend(User* friend_user) {
    if (friend_user) {
        friends.push_back(friend_user);
    }
}

void User::likePage(Page* page) {
    if (page) {
        likedPages.push_back(page);
}
}

Post* User::getPost(int index) const {
    if (index >= 0 && index < posts.size()) {
        return posts[index];
    }
    return nullptr;
}

User* User::getFriend(int index) const {
    if (index >= 0 && index < friends.size()) {
        return friends[index];
    }
    return nullptr;
}

Page* User::getLikedPage(int index) const {
    if (index >= 0 && index < likedPages.size()) {
        return likedPages[index];
}
    return nullptr;
}
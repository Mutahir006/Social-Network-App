#include "../include/Page.h"

Page::Page(const std::string& id, const std::string& name, User* owner)
    : id(id), name(name), owner(owner) {}

Page::~Page() {
    for (auto post : posts) {
        delete post;
    }
}

void Page::addPost(Post* post) {
    if (post) {
        posts.push_back(post);
    }
}

Post* Page::getPost(int index) const {
    if (index >= 0 && index < posts.size()) {
        return posts[index];
    }
    return nullptr;
}
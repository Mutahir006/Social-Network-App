#include "../include/Comment.h"
#include "../include/User.h"
#include "../include/Page.h"
#include <iostream>
#include <ctime>

Comment::Comment(const std::string& text, User* author)
    : text(text), authorUser(author), authorPage(nullptr) {
    timestamp = std::time(nullptr);
}

Comment::Comment(const std::string& text, Page* author)
    : text(text), authorUser(nullptr), authorPage(author) {
    timestamp = std::time(nullptr);
}

Comment::~Comment() {}

std::string Comment::getAuthorName() const {
    if (authorUser) {
        return authorUser->getName();
    } else if (authorPage) {
        return authorPage->getName();
    }
    return "Unknown Author";
}

void Comment::display() const {
    std::cout << "--- " << getAuthorName() << " commented (" 
              << std::ctime(&timestamp) << "): \"" << text << "\"\n";
}
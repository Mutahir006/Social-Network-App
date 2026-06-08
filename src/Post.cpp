#include "../include/Post.h"
#include <iostream>
#include <ctime>

Post::Post(const std::string& id, const std::string& text, std::time_t sharedDate)
    : id(id), text(text.empty() ? "No content" : text), sharedDate(sharedDate), likesCount(0), 
      likedBy(nullptr), likedByCapacity(5), likedByCount(0) {
    likedBy = new User*[likedByCapacity]();
}

Post::~Post() {
    for (auto comment : comments) {
        delete comment;
    }
    delete[] likedBy;
}

void Post::addComment(Comment* comment) {
    if (comment) {
        comments.push_back(comment);
    }
}

Comment* Post::getComment(int index) const {
    if (index >= 0 && index < comments.size()) {
        return comments[index];
    }
    return nullptr;
}

void Post::addLike(User* user) {
    if (!user || likesCount >= 10) return;

    for (int i = 0; i < likedByCount; ++i) {
        if (likedBy[i] == user) return;
    }
    if (likedByCount >= likedByCapacity) {
        expandLikedBy();
    }
    likedBy[likedByCount++] = user;
    likesCount++;
}

void Post::expandLikedBy() {
    likedByCapacity *= 2;
    User** newLikedBy = new User*[likedByCapacity]();
    std::copy(likedBy, likedBy + likedByCount, newLikedBy);
    delete[] likedBy;
    likedBy = newLikedBy;
}

void Post::display() const {
    std::cout << "--- " << getText() << "\n";
    std::time_t date = getSharedDate();
    std::cout << "Posted on: " << std::ctime(&date);
    std::cout << "Likes: " << getLikesCount() << "\n";
    std::cout << "Comments: " << getComments().size() << "\n";
    for (const auto& comment : getComments()) {
        comment->display();
    }
}

User* Post::getLike(int index) const {
    if (index >= 0 && index < likedByCount) return likedBy[index];
    return nullptr;
} 
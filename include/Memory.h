#pragma once
#include "Post.h"
#include <string>

using namespace std;

class Memory : public Post {
public:
    Memory(const string& id, const string& text, time_t date, Post* originalPost, time_t originalDate)
        : Post(id, text, date), originalPost(originalPost), originalDate(originalDate) {}

    void display() const override;
    Post* getOriginalPost() const { return originalPost; }
    time_t getOriginalDate() const { return originalDate; }

private:
    Post* originalPost;
    time_t originalDate;
};
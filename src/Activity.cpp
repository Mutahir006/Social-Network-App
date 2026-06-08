#include "../include/Activity.h"
#include <iostream>

Activity::Activity(const std::string& id, const std::string& text, std::time_t sharedDate, 
                  int type, const std::string& value)
    : Post(id, text, sharedDate), type(type), value(value.empty() ? "-" : value) {}

Activity::~Activity() {}

void Activity::display() const {
    std::cout << "--- Activity: ";
    switch (type) {
        case 1:  
            std::cout << "Status Update - ";
            break;
        case 2:  
            std::cout << "Check-in at " << value << " - ";
            break;
        case 3:  
            std::cout << "Feeling " << value << " - ";
            break;
        case 4:  
            std::cout << "Making " << value << " - ";
            break;
        default:
            std::cout << "Status Update - ";
            break;
    }
    std::cout << getText() << "\n";
    std::time_t date = getSharedDate();
    std::cout << "Posted on: " << std::ctime(&date);
    std::cout << "Likes: " << getLikesCount() << "\n";
    std::cout << "Comments: " << getComments().size() << "\n";
    for (const auto& comment : getComments()) {
        comment->display();
    }
} 
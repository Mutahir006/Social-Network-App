#pragma once
#include "Post.h"
#include <string>

using namespace std;

class Activity : public Post {
public:
    Activity(const string& id, const string& text, time_t sharedDate, 
             int type, const string& value);
    virtual ~Activity();

    void display() const override;
    
    int getType() const { return type; }
    const string& getValue() const { return value; }

private:
    int type;  
    string value;
};
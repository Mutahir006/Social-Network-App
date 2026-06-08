#include "/Users/mutahirshahzad/social/include/Memory.h"
#include <iostream>
#include <ctime>

using namespace std;


void Memory::display() const {

    cout << "--- " << "Shared a memory --- (" << ctime(&sharedDate) << ")\n";
    cout << "\"" << text << "\"\n";
    

    if (originalPost) {
        time_t originalTime = originalPost->getSharedDate();
        cout << "(Originally posted " << ctime(&originalTime) << ")\n";
        cout << "Original content: \"" << originalPost->getText() << "\"\n";  
    }
}

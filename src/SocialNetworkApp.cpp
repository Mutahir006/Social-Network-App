#include "../include/SocialNetworkApp.h"
#include <SFML/Graphics.hpp>
#include <SFML/Window.hpp>
#include <iostream>
#include <filesystem>
#include <ctime>
#include <fstream>
#include <sstream>
#include <string>
#include <vector>
#include "../include/User.h"
#include "../include/Page.h"
#include "../include/Post.h"
#include "../include/Activity.h"
#include "../include/Comment.h"
#include "../include/Memory.h"
#include <tuple>
#include <set>

std::vector<std::tuple<sf::FloatRect, std::string, std::string>> homeFeedButtons;



SocialNetworkApp::SocialNetworkApp() : 
    window(sf::VideoMode(sf::Vector2u(800, 600)), "Social Network App"),
    currentUser(nullptr),
    isLoggedIn(false),
    currentView(View::Login),
    titleText(font, "", 40),
    loginText(font, "", 24),
    signupText(font, "", 24),
    inputText(font, "", 24),
    loginButton(sf::Vector2f(200, 50)),
    signupButton(sf::Vector2f(200, 50)),
    inputBox(sf::Vector2f(200, 50)),
    backArrow(sf::Vector2f(40, 40)),
    commentPostIdActive(false),
    commentTextActive(false),
    viewPostIdActive(false),
    homeScrollOffset(0.0f),
    showMemories(false),
    memoryShareText(""),
    shareMemoryInputActive(false),
    shareMemoryPostIdInput(""),
    postsFilePath("build/posts.txt"),
    commentsFilePath("build/comments.txt"),
    likesFilePath("build/likes.txt"),
    commentsFilePath2("build/comments.txt") {
    

    if (!font.openFromFile("assets/fonts/arial.ttf")) {
        std::cerr << "Failed to load font" << std::endl;
        return;
    }


    titleText.setFont(font);
    loginText.setFont(font);
    signupText.setFont(font);
    inputText.setFont(font);


    loadUsers();
    loadPages();
    loadAllPosts();

    globalPostCounter = 1;
    std::ifstream postFile("build/posts.txt");
    if (postFile.is_open()) {
        std::string line;
        while (std::getline(postFile, line)) {
            std::istringstream iss(line);
            std::string postId;
            if (std::getline(iss, postId, '|')) {
                if (postId.rfind("post", 0) == 0) {
                    int num = std::stoi(postId.substr(4));
                    if (num >= globalPostCounter) globalPostCounter = num + 1;
                }
            }
        }
        postFile.close();
    }
    loadLikesAndCommentsFromFiles();

    setupUI();

    backArrow.setSize(sf::Vector2f(40, 40));
    backArrow.setFillColor(sf::Color::Transparent);
    backArrow.setOutlineColor(sf::Color::Black);
    backArrow.setOutlineThickness(2);
    backArrow.setPosition(sf::Vector2f(20, 20));

    shareMemoryInputActive = false;
    shareMemoryPostIdInput = "";

    homeUserIdInput = "";
    homeUserIdInputActive = false;
    homePageIdInput = "";
    homePageIdInputActive = false;
    selectedContentType = 1; 
    profileScrollOffset = 0.0f;
}

void SocialNetworkApp::loadPages() {
    std::ifstream file("build/pages.txt");
    if (file.is_open()) {
        std::string line;
        while (std::getline(file, line)) {
            std::istringstream iss(line);
            std::string id, name;
            if (std::getline(iss, id, ',') && std::getline(iss, name)) {
                Page* page = new Page(id, name, nullptr); 
                pages.push_back(page);
            }
        }
    }
    file.close();
}

void SocialNetworkApp::savePage(const std::string& name) {

    for (auto page : pages) {
        if (page->getName() == name) return;
    }

    int maxId = 0;
    std::ifstream infile("build/pages.txt");
    if (infile.is_open()) {
        std::string line;
        while (std::getline(infile, line)) {
            std::istringstream iss(line);
            std::string id, pname;
            if (std::getline(iss, id, ',') && std::getline(iss, pname)) {
                if (id.rfind("P", 0) == 0) {
                    int num = 0;
                    try { num = std::stoi(id.substr(1)); } catch (...) { num = 0; }
                    if (num > maxId) maxId = num;
                }
            }
        }
        infile.close();
    }
    std::string id = "P" + std::to_string(maxId + 1);
    std::ofstream file("build/pages.txt", std::ios::app);
    if (file.is_open()) {
        file << id << "," << name << std::endl;
        file.close();
    }

    pages.clear();
    loadPages();
}

SocialNetworkApp::~SocialNetworkApp() {

    for (auto user : users) {
        delete user;
    }
    for (auto page : pages) {
        delete page;
    }
}

void SocialNetworkApp::setupNavigationBar() {
    float windowWidth = window.getSize().x;
    float navBarHeight = 50.0f;
    float spacing = 20.0f;
    
    navigationButtons.clear();
    navigationTexts.clear();


    sf::RectangleShape navBarBg(sf::Vector2f(windowWidth, navBarHeight));
    navBarBg.setFillColor(sf::Color::Blue);
    navBarBg.setPosition(sf::Vector2f(0, 0));
    navigationButtons.push_back(navBarBg);


    std::vector<std::string> navItems;
    bool isPage = std::find(pages.begin(), pages.end(), reinterpret_cast<Page*>(currentUser)) != pages.end();
    if (isPage) {
        navItems = {"Profile", "Logout"};
    } else {
        navItems = {"Home", "Profile", "Friends", "Pages", "Logout"};
    }

    float itemWidth = windowWidth / navItems.size();
    for (size_t i = 0; i < navItems.size(); ++i) {
        float xPos = i * itemWidth + (itemWidth - 100) / 2;
        sf::Text text(font, navItems[i], 20);
        text.setFillColor(sf::Color::White);
        text.setPosition(sf::Vector2f(xPos, navBarHeight / 2 - 10));
        navigationTexts.push_back(text);
    }
}

void SocialNetworkApp::handleNavigationClick(const sf::Vector2f& mousePos) {
    if (!isLoggedIn) return;
    for (size_t i = 0; i < navigationTexts.size(); ++i) {
        if (navigationTexts[i].getGlobalBounds().contains(mousePos)) {
            std::string navItem = navigationTexts[i].getString();
            if (navItem == "Logout") {
                isLoggedIn = false;
                currentUser = nullptr;
                viewPage = nullptr;  
                currentView = View::Login;
                setupUI();
                std::cout << "Logged out successfully" << std::endl;
            } else {
                std::cout << "Navigating to: " << navItem << std::endl;
                viewPage = nullptr;  
                if (navItem == "Home") currentView = View::Home;
                else if (navItem == "Profile") currentView = View::Profile;
                else if (navItem == "Friends") currentView = View::Friends;
                else if (navItem == "Pages") currentView = View::Pages;
            }
            break;
        }
    }
}

void SocialNetworkApp::renderPost(Post* post, float yPos) {
    if (!post) return;

    sf::RectangleShape postContainer(sf::Vector2f(window.getSize().x - 40, 100));
    postContainer.setFillColor(sf::Color(240, 240, 240));
    postContainer.setOutlineColor(sf::Color::Black);
    postContainer.setOutlineThickness(1);
    postContainer.setPosition(sf::Vector2f(20, yPos));
    window.draw(postContainer);

    sf::Text postText(font, post->getText(), 18);
    postText.setFillColor(sf::Color::Black);
    postText.setPosition(sf::Vector2f(30, yPos + 10));
    window.draw(postText);

    std::string timeText = "Posted " + getTimeAgo(post->getSharedDate());
    sf::Text postTime(font, timeText, 14);
    postTime.setFillColor(sf::Color(100, 100, 100));
    postTime.setPosition(sf::Vector2f(window.getSize().x - 200, yPos + 60));
    window.draw(postTime);
}

void SocialNetworkApp::renderHome() {

    if (!currentUser) return;
    float yPos = 70.0f + homeScrollOffset;  
    float postSpacing = 20.0f;


    sf::Text welcomeText(font, "Welcome, " + currentUser->getName(), 24);
    welcomeText.setFillColor(sf::Color::Black);
    welcomeText.setStyle(sf::Text::Bold);
    welcomeText.setPosition(sf::Vector2f(20, yPos));
    window.draw(welcomeText);
    yPos += 50;

    sf::RectangleShape userIdBox(sf::Vector2f(200, 40));
    userIdBox.setPosition(sf::Vector2f(20, yPos));
    userIdBox.setFillColor(homeUserIdInputActive ? sf::Color(220, 235, 255) : sf::Color::White);
    userIdBox.setOutlineColor(sf::Color::Black);
    userIdBox.setOutlineThickness(2);
    window.draw(userIdBox);
    sf::Text userIdText(font, homeUserIdInput.empty() ? "Enter User ID (u1...)" : homeUserIdInput, 18);
    userIdText.setFillColor(sf::Color(120, 120, 120));
    userIdText.setPosition(sf::Vector2f(30, yPos + 8));
    window.draw(userIdText);
    yPos += 50;


    sf::RectangleShape pageIdBox(sf::Vector2f(200, 40));
    pageIdBox.setPosition(sf::Vector2f(20, yPos));
    pageIdBox.setFillColor(homePageIdInputActive ? sf::Color(220, 235, 255) : sf::Color::White);
    pageIdBox.setOutlineColor(sf::Color::Black);
    pageIdBox.setOutlineThickness(2);
    window.draw(pageIdBox);
    sf::Text pageIdText(font, homePageIdInput.empty() ? "Enter Page ID (p1...)" : homePageIdInput, 18);
    pageIdText.setFillColor(sf::Color(120, 120, 120));
    pageIdText.setPosition(sf::Vector2f(30, yPos + 8));
    window.draw(pageIdText);
    yPos += 60; 


    sf::RectangleShape likePostInputBox(sf::Vector2f(200, 40));
    likePostInputBox.setPosition(sf::Vector2f(20, yPos));
    likePostInputBox.setFillColor(sf::Color::White);
    likePostInputBox.setOutlineColor(sf::Color::Black);
    likePostInputBox.setOutlineThickness(2);
    window.draw(likePostInputBox);

    sf::Text likePostInputText(font, likePostIdInput.empty() ? "Enter Post ID" : likePostIdInput, 18);
    likePostInputText.setFillColor(sf::Color(120, 120, 120));
    likePostInputText.setPosition(sf::Vector2f(30, yPos + 8));
    window.draw(likePostInputText);

    sf::RectangleShape likePostButton(sf::Vector2f(120, 40));
    likePostButton.setPosition(sf::Vector2f(230, yPos));
    likePostButton.setFillColor(sf::Color(46, 139, 87));
    likePostButton.setOutlineColor(sf::Color::White);
    likePostButton.setOutlineThickness(2);
    window.draw(likePostButton);

    sf::Text likePostButtonText(font, "Like Post", 18);
    likePostButtonText.setFillColor(sf::Color::White);
    likePostButtonText.setStyle(sf::Text::Bold);
    centerText(likePostButtonText, sf::FloatRect(likePostButton.getPosition(), likePostButton.getSize()));
    window.draw(likePostButtonText);

    homeFeedButtons.push_back({likePostButton.getGlobalBounds(), "like_input", ""});


    yPos += 60;
    sf::RectangleShape commentPostIdBox(sf::Vector2f(200, 40));
    commentPostIdBox.setPosition(sf::Vector2f(20, yPos));
    commentPostIdBox.setFillColor(sf::Color::White);
    commentPostIdBox.setOutlineColor(sf::Color::Black);
    commentPostIdBox.setOutlineThickness(2);
    window.draw(commentPostIdBox);

    sf::Text commentPostIdText(font, commentPostIdInput.empty() ? "Enter Post ID" : commentPostIdInput, 18);
    commentPostIdText.setFillColor(sf::Color(120, 120, 120));
    commentPostIdText.setPosition(sf::Vector2f(30, yPos + 8));
    window.draw(commentPostIdText);

    sf::RectangleShape commentTextBox(sf::Vector2f(300, 40));
    commentTextBox.setPosition(sf::Vector2f(230, yPos));
    commentTextBox.setFillColor(sf::Color::White);
    commentTextBox.setOutlineColor(sf::Color::Black);
    commentTextBox.setOutlineThickness(2);
    window.draw(commentTextBox);

    sf::Text commentTextInput(font, commentText.empty() ? "Enter Comment" : commentText, 18);
    commentTextInput.setFillColor(sf::Color(120, 120, 120));
    commentTextInput.setPosition(sf::Vector2f(240, yPos + 8));
    window.draw(commentTextInput);

    sf::RectangleShape commentButton(sf::Vector2f(120, 40));
    commentButton.setPosition(sf::Vector2f(540, yPos));
    commentButton.setFillColor(sf::Color(65, 105, 225));
    commentButton.setOutlineColor(sf::Color::White);
    commentButton.setOutlineThickness(2);
    window.draw(commentButton);

    sf::Text commentButtonText(font, "Comment", 18);
    commentButtonText.setFillColor(sf::Color::White);
    commentButtonText.setStyle(sf::Text::Bold);
    centerText(commentButtonText, sf::FloatRect(commentButton.getPosition(), commentButton.getSize()));
    window.draw(commentButtonText);

    homeFeedButtons.push_back({commentButton.getGlobalBounds(), "comment_input", ""});


    yPos += 60;
    sf::RectangleShape viewPostIdBox(sf::Vector2f(200, 40));
    viewPostIdBox.setPosition(sf::Vector2f(20, yPos));
    viewPostIdBox.setFillColor(sf::Color::White);
    viewPostIdBox.setOutlineColor(sf::Color::Black);
    viewPostIdBox.setOutlineThickness(2);
    window.draw(viewPostIdBox);

    sf::Text viewPostIdText(font, viewPostIdInput.empty() ? "Enter Post ID" : viewPostIdInput, 18);
    viewPostIdText.setFillColor(sf::Color(120, 120, 120));
    viewPostIdText.setPosition(sf::Vector2f(30, yPos + 8));
    window.draw(viewPostIdText);

    sf::RectangleShape viewPostButton(sf::Vector2f(120, 40));
    viewPostButton.setPosition(sf::Vector2f(230, yPos));
    viewPostButton.setFillColor(sf::Color(65, 105, 225));
    viewPostButton.setOutlineColor(sf::Color::White);
    viewPostButton.setOutlineThickness(2);
    window.draw(viewPostButton);

    sf::Text viewPostButtonText(font, "View Post", 18);
    viewPostButtonText.setFillColor(sf::Color::White);
    viewPostButtonText.setStyle(sf::Text::Bold);
    centerText(viewPostButtonText, sf::FloatRect(viewPostButton.getPosition(), viewPostButton.getSize()));
    window.draw(viewPostButtonText);
 
    homeFeedButtons.push_back({viewPostButton.getGlobalBounds(), "view_input", ""});

    yPos += 60;


    sf::Text feedTitle(font, "Your Feed", 20);
    feedTitle.setFillColor(sf::Color(65, 105, 225));  
    feedTitle.setStyle(sf::Text::Bold);
    feedTitle.setPosition(sf::Vector2f(20, yPos));
    window.draw(feedTitle);
    yPos += 40;


    struct FeedItem {
        std::string type; 
        std::string userOrPageName;
        std::string title;
        std::string text;
        std::time_t date;
        Post* post;
    };
    std::vector<FeedItem> feedItems;

    for (int i = 0; i < currentUser->getFriendCount(); ++i) {
        User* friend_ = currentUser->getFriend(i);
        for (int j = 0; j < friend_->getPostCount(); ++j) {
            Post* post = friend_->getPost(j);
            if (!post) continue;
            feedItems.push_back({"simple", friend_->getName(), "", post->getText(), post->getSharedDate(), post});
        }
    }
    for (int i = 0; i < currentUser->getLikedPagesCount(); ++i) {
        Page* page = currentUser->getLikedPage(i);
        for (int j = 0; j < page->getPostCount(); ++j) {
            Post* post = page->getPost(j);
            if (!post) continue;
            feedItems.push_back({"page", page->getName(), "", post->getText(), post->getSharedDate(), post});
        }
    }

    std::sort(feedItems.begin(), feedItems.end(), [](const FeedItem& a, const FeedItem& b) {
        return a.date > b.date;
    });


    for (const auto& item : feedItems) {
        sf::RectangleShape postContainer(sf::Vector2f(window.getSize().x - 40, 170));
        postContainer.setFillColor(sf::Color(245, 245, 245));
        postContainer.setOutlineColor(sf::Color(200, 200, 200));
        postContainer.setOutlineThickness(1);
        postContainer.setPosition(sf::Vector2f(20, yPos));
        window.draw(postContainer);

        std::string header;
        if (item.type == "activity") {
            header = "--- " + item.userOrPageName + " is " + item.title + " ... (" + getTimeAgo(item.date) + ")";
        } else if (item.type == "simple") {
            header = "--- " + item.userOrPageName + " shared \"" + item.title + "\" ... (" + getTimeAgo(item.date) + ")";
        } else if (item.type == "page") {
            header = "--- " + item.userOrPageName + " is making " + item.title + ". ... (" + getTimeAgo(item.date) + ")";
        }
        if (header.empty()) header = "--- " + item.userOrPageName + " ... (" + getTimeAgo(item.date) + ")";
        sf::Text headerText(font, header, 16);
        headerText.setFillColor(sf::Color::Black);
        headerText.setStyle(sf::Text::Bold);
        headerText.setPosition(sf::Vector2f(30, yPos + 10));
        window.draw(headerText);

        sf::Text postIdText(font, "Post ID: " + item.post->getId(), 12);
        postIdText.setFillColor(sf::Color(150, 150, 150));
        postIdText.setPosition(sf::Vector2f(window.getSize().x - 200, yPos + 10));
        window.draw(postIdText);

        sf::Text postText(font, '"' + item.text + '"', 16);
        postText.setFillColor(sf::Color::Black);
        postText.setPosition(sf::Vector2f(30, yPos + 40));
        window.draw(postText);

        std::string likesStr = "Liked by: ";
        for (int l = 0; l < item.post->getLikesCount(); ++l) {
            User* liker = item.post->getLike(l);
            if (liker) {
                likesStr += liker->getName();
                if (l < item.post->getLikesCount() - 1) likesStr += ", ";
            }
        }
        if (item.post->getLikesCount() == 0) likesStr += "No one yet";
        sf::Text likesText(font, likesStr, 14);
        likesText.setFillColor(sf::Color(100, 100, 200));
        likesText.setPosition(sf::Vector2f(30, yPos + 70));
        window.draw(likesText);

        float commentY = yPos + 100;
        for (int c = 0; c < item.post->getCommentCount(); ++c) {
            Comment* comment = item.post->getComment(c);
            if (!comment) continue;
            sf::Text commentText(font, comment->getAuthor()->getName() + " wrote: \"" + comment->getText() + "\"", 14);
            commentText.setFillColor(sf::Color(120, 120, 120));
            commentText.setPosition(sf::Vector2f(40, commentY));
            window.draw(commentText);
            commentY += 20;
        }
        yPos += 190;

        float buttonY = yPos - 60; 
        float buttonX = 30;
        float buttonWidth = 100;
        float buttonHeight = 32;

        sf::RectangleShape likeBtn(sf::Vector2f(buttonWidth, buttonHeight));
        likeBtn.setPosition(sf::Vector2f(buttonX, buttonY));
        likeBtn.setFillColor(sf::Color(65, 105, 225));
        window.draw(likeBtn);
         sf::Text likeText(font, "Like", 16);
        likeText.setFillColor(sf::Color::White);
        likeText.setPosition(sf::Vector2f(buttonX + 25, buttonY + 5));
        window.draw(likeText);
        homeFeedButtons.push_back({likeBtn.getGlobalBounds(), "like", item.post->getId()});

        buttonX += buttonWidth + 20;
        sf::RectangleShape commentBtn(sf::Vector2f(buttonWidth, buttonHeight));
        commentBtn.setPosition(sf::Vector2f(buttonX, buttonY));
        commentBtn.setFillColor(sf::Color(46, 139, 87));
        window.draw(commentBtn);
        sf::Text commentText(font, "Comment", 16);
        commentText.setFillColor(sf::Color::White);
        commentText.setPosition(sf::Vector2f(buttonX + 10, buttonY + 5));
        window.draw(commentText);
        homeFeedButtons.push_back({commentBtn.getGlobalBounds(), "comment", item.post->getId()});

        buttonX += buttonWidth + 20;
        sf::RectangleShape viewBtn(sf::Vector2f(buttonWidth, buttonHeight));
        viewBtn.setPosition(sf::Vector2f(buttonX, buttonY));
        viewBtn.setFillColor(sf::Color(100, 100, 200));
        window.draw(viewBtn);
        sf::Text viewText(font, "View Post", 16);
        viewText.setFillColor(sf::Color::White);
        viewText.setPosition(sf::Vector2f(buttonX + 10, buttonY + 5));
        window.draw(viewText);
        homeFeedButtons.push_back({viewBtn.getGlobalBounds(), "view", item.post->getId()});
    }

    User* foundUser = nullptr;
    for (auto user : users) {
        if (!homeUserIdInput.empty() && user && user->getId() == homeUserIdInput) {
            foundUser = user;
            break;
        }
    }
    if (foundUser) {
        float friendY = yPos;
        sf::Text friendTitle(font, "Friend List for " + foundUser->getName(), 18);
        friendTitle.setFillColor(sf::Color::Black);
        friendTitle.setPosition(sf::Vector2f(20, friendY));
        window.draw(friendTitle);
        friendY += 30;
        for (int i = 0; i < foundUser->getFriendCount(); ++i) {
            User* friend_ = foundUser->getFriend(i);
            if (!friend_) continue;
            sf::Text friendText(font, friend_->getName() + " (" + friend_->getId() + ")", 16);
            friendText.setFillColor(sf::Color::Black);
            friendText.setPosition(sf::Vector2f(40, friendY));
            window.draw(friendText);
            friendY += 20;
        }
        friendY += 20;
        sf::Text postsTitle(font, "Posts for " + foundUser->getName(), 18);
        postsTitle.setFillColor(sf::Color::Black);
        postsTitle.setPosition(sf::Vector2f(20, friendY));
        window.draw(postsTitle);
        friendY += 30;
        for (int i = foundUser->getPostCount() - 1; i >= 0; --i) {
            Post* post = foundUser->getPost(i);
            if (!post) continue;
          
            if ((uintptr_t)post < 0x1000) continue;
            try {
                const std::string& text = post->getText();
                const std::string& id = post->getId();
                if (text.data() == nullptr || id.data() == nullptr) continue;
                
                if (text.find('\0') != std::string::npos || id.find('\0') != std::string::npos) continue;
                if (text.size() > 1024 || id.size() > 128) continue;
                std::string postTextStr = (text.empty() ? "[No Text]" : text);
                std::string postIdStr = (id.empty() ? "[No ID]" : id);
                sf::Text postText(font, postTextStr + " (Post ID: " + postIdStr + ")", 16);
                postText.setFillColor(sf::Color::Black);
                postText.setPosition(sf::Vector2f(40, friendY));
                window.draw(postText);
                friendY += 24;
            } catch (const std::length_error& e) {
                std::cerr << "Length error rendering user post: " << e.what() << std::endl;
                continue;
            } catch (const std::exception& e) {
                std::cerr << "Exception rendering user post: " << e.what() << std::endl;
                continue;
            }
        }
    }
    
    Page* foundPage = nullptr;
    for (auto page : pages) {
        if (!homePageIdInput.empty() && page && page->getId() == homePageIdInput) {
            foundPage = page;
            break;
        }
    }
    if (foundPage) {
        float pageY = yPos;
        sf::Text pageTitle(font, "Posts for Page: " + foundPage->getName(), 18);
        pageTitle.setFillColor(sf::Color::Black);
        pageTitle.setPosition(sf::Vector2f(20, pageY));
        window.draw(pageTitle);
        pageY += 30;
        for (int i = foundPage->getPostCount() - 1; i >= 0; --i) {
            Post* post = foundPage->getPost(i);
            if (!post) continue;
            
            if ((uintptr_t)post < 0x1000) continue;
            try {
                const std::string& text = post->getText();
                const std::string& id = post->getId();
                if (text.data() == nullptr || id.data() == nullptr) continue;
                
                if (text.find('\0') != std::string::npos || id.find('\0') != std::string::npos) continue;
                if (text.size() > 1024 || id.size() > 128) continue;
                std::string postTextStr = (text.empty() ? "[No Text]" : text);
                std::string postIdStr = (id.empty() ? "[No ID]" : id);
                sf::Text postText(font, postTextStr + " (Post ID: " + postIdStr + ")", 16);
                postText.setFillColor(sf::Color::Black);
                postText.setPosition(sf::Vector2f(40, pageY));
                window.draw(postText);
                pageY += 24;
            } catch (const std::length_error& e) {
                std::cerr << "Length error rendering page post: " << e.what() << std::endl;
                continue;
            } catch (const std::exception& e) {
                std::cerr << "Exception rendering page post: " << e.what() << std::endl;
                continue;
            }
        }
    }
}

bool SocialNetworkApp::isPostRecent(Post* post) {
    if (!post) return false;
    
    std::time_t now = std::time(nullptr);
    
    double diff = std::difftime(now, post->getSharedDate());
    
    return diff < (24 * 60 * 60);
}

void SocialNetworkApp::renderProfile() {
    if (!currentUser) return;
    bool isPage = std::find(pages.begin(), pages.end(), reinterpret_cast<Page*>(currentUser)) != pages.end();
    bool isViewingPage = (viewPage != nullptr);
    float yPos = 70.0f + profileScrollOffset;

    std::string profileName = isViewingPage ? viewPage->getName() : currentUser->getName();
    sf::Text profileTitle(font, profileName + " \u25A1\u25A1\u25A1 Time Line", 24);
    profileTitle.setFillColor(sf::Color::Black);
    profileTitle.setStyle(sf::Text::Bold);
    profileTitle.setPosition(sf::Vector2f(20, yPos));
    window.draw(profileTitle);
    yPos += 36;

    if (!isViewingPage) {

        sf::Text activityLabel(font, "Select Activity Type:", 16);
        activityLabel.setFillColor(sf::Color::Black);
        activityLabel.setPosition(sf::Vector2f(20, yPos));
        window.draw(activityLabel);
        sf::RectangleShape activityTypeBox(sf::Vector2f(180, 32));
        activityTypeBox.setPosition(sf::Vector2f(180, yPos - 2));
        activityTypeBox.setFillColor(sf::Color::White);
        activityTypeBox.setOutlineColor(sf::Color::Black);
        activityTypeBox.setOutlineThickness(2);
        window.draw(activityTypeBox);
        std::string activityTypeText;
        switch (selectedActivityType) {
            case 1: activityTypeText = "Feeling"; break;
            case 2: activityTypeText = "Thinking About"; break;
            case 3: activityTypeText = "Making"; break;
            case 4: activityTypeText = "Celebrating"; break;
            default: activityTypeText = "Feeling"; break;
        }
        sf::Text activityTypeDisplay(font, activityTypeText, 16);
        activityTypeDisplay.setFillColor(sf::Color::Black);
        activityTypeDisplay.setPosition(sf::Vector2f(190, yPos + 2));
        window.draw(activityTypeDisplay);
        yPos += 60; 

        sf::RectangleShape activityInputBox(sf::Vector2f(340, 32));
        activityInputBox.setPosition(sf::Vector2f(20, yPos));
        activityInputBox.setFillColor(activityValueActive ? sf::Color(220, 235, 255) : sf::Color::White);
        activityInputBox.setOutlineColor(sf::Color::Black);
        activityInputBox.setOutlineThickness(2);
        window.draw(activityInputBox);
        sf::Text activityInputText(font, activityValue.empty() ? "Activity (e.g. happy, working)" : activityValue, 16);
        activityInputText.setFillColor(sf::Color(120, 120, 120));
        activityInputText.setPosition(sf::Vector2f(28, yPos + 6));
        window.draw(activityInputText);
        yPos += 60; 

        sf::RectangleShape postInputBox(sf::Vector2f(340, 32));
        postInputBox.setPosition(sf::Vector2f(20, yPos));
        postInputBox.setFillColor(profileInputActive ? sf::Color(220, 235, 255) : sf::Color::White);
        postInputBox.setOutlineColor(sf::Color::Black);
        postInputBox.setOutlineThickness(2);
        window.draw(postInputBox);
        sf::Text postInputText(font, profilePostInput.empty() ? "What are you thinking about? (e.g. life)" : profilePostInput, 16);
        postInputText.setFillColor(sf::Color(120, 120, 120));
        postInputText.setPosition(sf::Vector2f(28, yPos + 6));
        window.draw(postInputText);
        yPos += 60; 

        sf::RectangleShape dateInputBox(sf::Vector2f(180, 32));
        dateInputBox.setPosition(sf::Vector2f(20, yPos));
        dateInputBox.setFillColor(dateInputActive ? sf::Color(220, 235, 255) : sf::Color::White);
        dateInputBox.setOutlineColor(sf::Color::Black);
        dateInputBox.setOutlineThickness(2);
        window.draw(dateInputBox);
        sf::Text dateInputText(font, dateInput.empty() ? "DD/MM/YYYY" : dateInput, 16);
        dateInputText.setFillColor(sf::Color(120, 120, 120));
        dateInputText.setPosition(sf::Vector2f(28, yPos + 6));
        window.draw(dateInputText);
        yPos += 52; 

        bool canAdd = !profilePostInput.empty() && !dateInput.empty();
        sf::RectangleShape addPostButton(sf::Vector2f(180, 40));
        addPostButton.setPosition(sf::Vector2f(20, yPos));
        addPostButton.setFillColor(canAdd ? sf::Color(46, 139, 87) : sf::Color(180, 180, 180));
        addPostButton.setOutlineColor(sf::Color::White);
        addPostButton.setOutlineThickness(2);
        window.draw(addPostButton);
        sf::Text addPostText(font, "Add Post", 18);
        addPostText.setFillColor(sf::Color::White);
        addPostText.setStyle(sf::Text::Bold);
        centerText(addPostText, sf::FloatRect(addPostButton.getPosition(), addPostButton.getSize()));
        window.draw(addPostText);
        yPos += 60; 

        sf::RectangleShape seeMemoriesButton(sf::Vector2f(200, 40));
        seeMemoriesButton.setPosition(sf::Vector2f(20, yPos));
        seeMemoriesButton.setFillColor(sf::Color(65, 105, 225));
        window.draw(seeMemoriesButton);
        sf::Text seeMemoriesText(font, "See Your Memories", 18);
        seeMemoriesText.setFillColor(sf::Color::White);
        seeMemoriesText.setStyle(sf::Text::Bold);
        centerText(seeMemoriesText, sf::FloatRect(seeMemoriesButton.getPosition(), seeMemoriesButton.getSize()));
        window.draw(seeMemoriesText);
        sf::RectangleShape shareMemoriesButton(sf::Vector2f(200, 40));
        shareMemoriesButton.setPosition(sf::Vector2f(230, yPos));
        shareMemoriesButton.setFillColor(sf::Color(46, 139, 87));
        window.draw(shareMemoriesButton);
        sf::Text shareMemoriesText(font, "Share Your Memories", 18);
        shareMemoriesText.setFillColor(sf::Color::White);
        shareMemoriesText.setStyle(sf::Text::Bold);
        centerText(shareMemoriesText, sf::FloatRect(shareMemoriesButton.getPosition(), shareMemoriesButton.getSize()));
        window.draw(shareMemoriesText);
        yPos += 52;
    }

    float postsY = yPos + 20;
    User* profileUser = isViewingPage ? nullptr : currentUser;
    Page* profilePage = nullptr;
    if (isViewingPage) {
        profilePage = viewPage;
    } else if (currentUser) {
        for (auto p : pages) {
            if (p && currentUser && p->getId() == currentUser->getId() && reinterpret_cast<Page*>(currentUser) == p) {
                profilePage = p;
                break;
            }
        }
    }
    if (profileUser) {
        sf::Text postsTitle(font, "Posts:", 18);
        postsTitle.setFillColor(sf::Color::Black);
        postsTitle.setPosition(sf::Vector2f(20, postsY));
        window.draw(postsTitle);
        postsY += 30;
        for (int i = profileUser->getPostCount() - 1; i >= 0; --i) {
            Post* post = profileUser->getPost(i);
            if (!post) continue;
            std::string postTextStr = (post->getText().empty() ? "[No Text]" : post->getText());
            std::string postIdStr = (post->getId().empty() ? "[No ID]" : post->getId());
            sf::Text postText(font, postTextStr + " (Post ID: " + postIdStr + ")", 16);
            postText.setFillColor(sf::Color::Black);
            postText.setPosition(sf::Vector2f(40, postsY));
            window.draw(postText);
            postsY += 24;
        }
    } else if (profilePage) {
        sf::Text postsTitle(font, "Posts:", 18);
        postsTitle.setFillColor(sf::Color::Black);
        postsTitle.setPosition(sf::Vector2f(20, postsY));
        window.draw(postsTitle);
        postsY += 30;
        for (int i = profilePage->getPostCount() - 1; i >= 0; --i) {
            Post* post = profilePage->getPost(i);
            if (!post) continue;
            std::string postTextStr = (post->getText().empty() ? "[No Text]" : post->getText());
            std::string postIdStr = (post->getId().empty() ? "[No ID]" : post->getId());
            sf::Text postText(font, postTextStr + " (Post ID: " + postIdStr + ")", 16);
            postText.setFillColor(sf::Color::Black);
            postText.setPosition(sf::Vector2f(40, postsY));
            window.draw(postText);
            postsY += 24;
        }
    }
}

void SocialNetworkApp::renderFriends() {
    if (!currentUser) return;
    bool isPage = std::find(pages.begin(), pages.end(), reinterpret_cast<Page*>(currentUser)) != pages.end();
    if (isPage) return;
    float yPos = 70.0f;
    float buttonWidth = 120.0f;
    float buttonHeight = 35.0f;
    sf::Text titleText(font, "All Users (IDs)", 24);
    titleText.setFillColor(sf::Color::Black);
    titleText.setStyle(sf::Text::Bold);
    titleText.setPosition(sf::Vector2f(20, yPos));
    window.draw(titleText);
    yPos += 50;
    for (auto user : users) {
        if (user == currentUser) continue;
        std::string uname = user->getName();
        if (uname.rfind("Owner_", 0) == 0) continue;
        if (std::find(pages.begin(), pages.end(), reinterpret_cast<Page*>(user)) != pages.end()) continue;
        sf::RectangleShape userContainer(sf::Vector2f(window.getSize().x - 40, 60));
        userContainer.setFillColor(sf::Color(245, 245, 245));
        userContainer.setOutlineColor(sf::Color(200, 200, 200));
        userContainer.setOutlineThickness(1);
        userContainer.setPosition(sf::Vector2f(20, yPos));
        window.draw(userContainer);
        sf::Text userName(font, user->getName(), 18);
        userName.setFillColor(sf::Color::Black);
        userName.setStyle(sf::Text::Bold);
        userName.setPosition(sf::Vector2f(30, yPos + 10));
        window.draw(userName);

        yPos += 70;
    }
    yPos += 20;
    sf::Text friendsTitle(font, "Friend List", 20);
    friendsTitle.setFillColor(sf::Color(65, 105, 225));
    friendsTitle.setStyle(sf::Text::Bold);
    friendsTitle.setPosition(sf::Vector2f(20, yPos));
    window.draw(friendsTitle);
    yPos += 30;
    for (int i = 0; i < currentUser->getFriendCount(); ++i) {
        User* friend_ = currentUser->getFriend(i);
        if (!friend_ || std::find(pages.begin(), pages.end(), reinterpret_cast<Page*>(friend_)) != pages.end()) continue;
        sf::Text friendText(font, friend_->getName(), 16);
        friendText.setFillColor(sf::Color::Black);
        friendText.setPosition(sf::Vector2f(40, yPos));
        window.draw(friendText);
        yPos += 25;
    }
}

void SocialNetworkApp::renderPages() {
    if (!currentUser) return;
    
    float yPos = 70.0f;  
    float spacing = 20.0f;
    float buttonWidth = 120.0f;
    float buttonHeight = 35.0f;


    sf::Text titleText(font, "Pages", 24);
    titleText.setFillColor(sf::Color::Black);
    titleText.setStyle(sf::Text::Bold);
    titleText.setPosition(sf::Vector2f(20, yPos));
    window.draw(titleText);
    yPos += 50;


    sf::Text allPagesTitle(font, "All Pages", 20);
    allPagesTitle.setFillColor(sf::Color(65, 105, 225));  
    allPagesTitle.setStyle(sf::Text::Bold);
    allPagesTitle.setPosition(sf::Vector2f(20, yPos));
    window.draw(allPagesTitle);
    yPos += 40;

    for (auto page : pages) {
        if (!page) continue;

        sf::RectangleShape pageContainer(sf::Vector2f(window.getSize().x - 40, 60));
        pageContainer.setFillColor(sf::Color(245, 245, 245));  
        pageContainer.setOutlineColor(sf::Color(200, 200, 200));
        pageContainer.setOutlineThickness(1);
        pageContainer.setPosition(sf::Vector2f(20, yPos));
        window.draw(pageContainer);


        sf::Text pageName(font, page->getName(), 18);
        pageName.setFillColor(sf::Color::Black);
        pageName.setStyle(sf::Text::Bold);
        pageName.setPosition(sf::Vector2f(30, yPos + 10));
        window.draw(pageName);


        bool alreadyLiked = false;
        for (int i = 0; i < currentUser->getLikedPagesCount(); ++i) {
            if (currentUser->getLikedPage(i) == page) {
                alreadyLiked = true;
                break;
            }
        }
        if (!alreadyLiked) {
            sf::RectangleShape likeButton(sf::Vector2f(buttonWidth, buttonHeight));
            likeButton.setPosition(sf::Vector2f(window.getSize().x - buttonWidth - 40, yPos + 12));
            likeButton.setFillColor(sf::Color(65, 105, 225));
            likeButton.setOutlineColor(sf::Color::White);
            likeButton.setOutlineThickness(2);
            window.draw(likeButton);

            sf::Text likeText(font, "Like Page", 16);
            likeText.setFillColor(sf::Color::White);
            likeText.setStyle(sf::Text::Bold);
            centerText(likeText, sf::FloatRect(likeButton.getPosition(), likeButton.getSize()));
            window.draw(likeText);
        }

        sf::RectangleShape enterButton(sf::Vector2f(buttonWidth, buttonHeight));
        enterButton.setPosition(sf::Vector2f(window.getSize().x - buttonWidth * 2 - 60, yPos + 12));
        enterButton.setFillColor(sf::Color(46, 139, 87));
        enterButton.setOutlineColor(sf::Color::White);
        enterButton.setOutlineThickness(2);
        window.draw(enterButton);

        sf::Text enterText(font, "Enter", 16);
        enterText.setFillColor(sf::Color::White);
        enterText.setStyle(sf::Text::Bold);
        centerText(enterText, sf::FloatRect(enterButton.getPosition(), enterButton.getSize()));
        window.draw(enterText);

        yPos += 70;
    }


    sf::Text likedPagesTitle(font, "Liked Pages", 20);
    likedPagesTitle.setFillColor(sf::Color(65, 105, 225));  
    likedPagesTitle.setStyle(sf::Text::Bold);
    likedPagesTitle.setPosition(sf::Vector2f(20, yPos));
    window.draw(likedPagesTitle);
    yPos += 40;


    bool isPage = std::find(pages.begin(), pages.end(), reinterpret_cast<Page*>(currentUser)) != pages.end();
    if (!isPage) {
        for (int i = 0; i < currentUser->getLikedPagesCount(); ++i) {
            Page* page = currentUser->getLikedPage(i);
            if (!page) continue;

            sf::RectangleShape pageContainer(sf::Vector2f(window.getSize().x - 40, 60));
            pageContainer.setFillColor(sf::Color(245, 245, 245));  
            pageContainer.setOutlineColor(sf::Color(200, 200, 200));
            pageContainer.setOutlineThickness(1);
            pageContainer.setPosition(sf::Vector2f(20, yPos));
            window.draw(pageContainer);


            sf::Text pageName(font, page->getName(), 18);
            pageName.setFillColor(sf::Color::Black);
            pageName.setStyle(sf::Text::Bold);
            pageName.setPosition(sf::Vector2f(30, yPos + 10));
            window.draw(pageName);

            yPos += 70;
        }
    }
}

void SocialNetworkApp::centerText(sf::Text& text, const sf::FloatRect& bounds) {
    sf::FloatRect textBounds = text.getLocalBounds();
    text.setOrigin(sf::Vector2f(textBounds.size.x / 2, textBounds.size.y / 2));
    text.setPosition(sf::Vector2f(bounds.position.x + bounds.size.x / 2, bounds.position.y + bounds.size.y / 2));
}

void SocialNetworkApp::saveUser(const std::string& username) {

    for (auto user : users) {
        if (user->getName() == username) return;
    }

    int maxId = 0;
    std::ifstream infile("build/users.txt");
    if (infile.is_open()) {
        std::string line;
        while (std::getline(infile, line)) {
            std::istringstream iss(line);
            std::string id, name;
            if (std::getline(iss, id, ',') && std::getline(iss, name)) {
                if (id.rfind("u", 0) == 0) {
                    int num = 0;
                    try { num = std::stoi(id.substr(1)); } catch (...) { num = 0; }
                    if (num > maxId) maxId = num;
                }
            }
        }
        infile.close();
    }
    std::string id = "u" + std::to_string(maxId + 1);
    std::ofstream file("build/users.txt", std::ios::app);
    if (file.is_open()) {
        file << id << "," << username << std::endl;
        file.close();
    }

    users.clear();
    loadUsers();
}

void SocialNetworkApp::loadUsers() {
    std::ifstream file("build/users.txt");
    if (file.is_open()) {
        std::string line;
        std::set<std::string> seenIds;
        std::set<std::string> seenNames;
        while (std::getline(file, line)) {
            std::istringstream iss(line);
            std::string id, username;
            if (std::getline(iss, id, ',') && std::getline(iss, username)) {
                if (seenIds.count(id) || seenNames.count(username)) continue;
                User* user = new User(id, username);
                users.push_back(user);
                seenIds.insert(id);
                seenNames.insert(username);
            }
        }

        for (auto u1 : users) {
            for (auto u2 : users) {
                if (u1 != u2) u1->addFriend(u2);
            }
        }
    }
    file.close();
}

void SocialNetworkApp::handlePostLike(const sf::Vector2f& mousePos) {
    if (currentView == View::Home) return;
    if (!currentUser) return;
    float yPos = 70.0f + 50 + 40;
    float postSpacing = 170.0f;
    std::vector<std::pair<Post*, std::string>> allPosts;
    for (int i = 0; i < currentUser->getFriendCount(); ++i) {
        User* friend_ = currentUser->getFriend(i);
        for (int j = 0; j < friend_->getPostCount(); ++j) {
            Post* post = friend_->getPost(j);
            if (post) {
                allPosts.push_back({post, friend_->getName()});
            }
        }
    }
    for (int i = 0; i < currentUser->getLikedPagesCount(); ++i) {
        Page* page = currentUser->getLikedPage(i);
        for (int j = 0; j < page->getPostCount(); ++j) {
            Post* post = page->getPost(j);
            if (post) {
                allPosts.push_back({post, page->getName()});
            }
        }
    }

    sf::FloatRect likePostButton(sf::Vector2f(230, 120), sf::Vector2f(120, 40));
    if (likePostButton.contains(sf::Vector2f(0,0)) && !likePostIdInput.empty()) {
        for (auto& [post, owner] : allPosts) {
            if (post->getId() == likePostIdInput) {
                post->addLike(currentUser);
                saveLikeToFile(post->getId(), currentUser->getName());
                break;
            }
        }
    }

}

void SocialNetworkApp::handlePageLike(const sf::Vector2f& mousePos) {
    float yPos = 70.0f + 50 + 40;  
    float buttonWidth = 120.0f;
    float buttonHeight = 35.0f;

    for (auto page : pages) {
        if (!page) continue;

        bool alreadyLiked = false;
        for (int i = 0; i < currentUser->getLikedPagesCount(); ++i) {
            if (currentUser->getLikedPage(i) == page) {
                alreadyLiked = true;
                break;
            }
        }
        if (!alreadyLiked) {
            sf::FloatRect likeButtonBounds(
                sf::Vector2f(window.getSize().x - buttonWidth - 40, yPos + 12),
                sf::Vector2f(buttonWidth, buttonHeight)
            );
            if (likeButtonBounds.contains(mousePos)) {
                currentUser->likePage(page);
                std::cout << "Liked page: " << page->getName() << std::endl;
                break;
            }
        }

        sf::FloatRect enterButtonBounds(
            sf::Vector2f(window.getSize().x - buttonWidth * 2 - 60, yPos + 12),
            sf::Vector2f(buttonWidth, buttonHeight)
        );
        if (enterButtonBounds.contains(mousePos)) {

            if (reinterpret_cast<Page*>(currentUser) != page) {
                viewPage = page;
                currentView = View::Profile;
                setupNavigationBar();
                std::cout << "Viewing page: " << page->getName() << std::endl;
            }
            break;
        }
        yPos += 70;
    }
}

void SocialNetworkApp::handleFriendRequest(const sf::Vector2f& mousePos) {
    float yPos = 70.0f;  
    float buttonWidth = 120.0f;
    float buttonHeight = 35.0f;
    for (auto user : users) {
        if (user == currentUser) continue;
        if (std::find(pages.begin(), pages.end(), reinterpret_cast<Page*>(user)) != pages.end()) continue;

        bool alreadyFriend = false;
        for (int i = 0; i < currentUser->getFriendCount(); ++i) {
            if (currentUser->getFriend(i) == user) {
                alreadyFriend = true;
                break;
            }
        }
        if (!alreadyFriend) {
            sf::FloatRect addButtonBounds(
                sf::Vector2f(window.getSize().x - buttonWidth - 40, yPos + 12),
                sf::Vector2f(buttonWidth, buttonHeight)
            );
            if (addButtonBounds.contains(mousePos)) {
                if (user && currentUser) {
                    currentUser->addFriend(user);
                    user->addFriend(currentUser); 
                    std::cout << "Added friend: " << user->getName() << std::endl;
                } else {
                    std::cout << "Error: Null pointer when adding friend." << std::endl;
                }
                break;
            }
        }
        yPos += 70;
    }
}

void SocialNetworkApp::handleEvents() {
    std::optional<sf::Event> eventOpt;
    while ((eventOpt = window.pollEvent())) {
        const sf::Event& event = *eventOpt;
        event.visit([&](const auto& e) {
            using T = std::decay_t<decltype(e)>;
            if constexpr (std::is_same_v<T, sf::Event::Closed>) {
                window.close();
            } else if constexpr (std::is_same_v<T, sf::Event::MouseButtonPressed>) {
                if (e.button == sf::Mouse::Button::Left) {
                    handleMouseClick(sf::Vector2f(static_cast<float>(e.position.x), static_cast<float>(e.position.y)));
                }
            } else if constexpr (std::is_same_v<T, sf::Event::TextEntered>) {
                handleTextInput(e.unicode);
            } else if constexpr (std::is_same_v<T, sf::Event::MouseWheelScrolled>) {
                if (currentView == View::Home) {
                    homeScrollOffset += e.delta * 40.0f;
                    if (homeScrollOffset > 0) homeScrollOffset = 0;

                }
                if (currentView == View::Profile) {
                    profileScrollOffset += e.delta * 40.0f;
                    if (profileScrollOffset > 0) profileScrollOffset = 0;
                }
            }
        });
    }
}

void SocialNetworkApp::handleMouseClick(const sf::Vector2f& mousePos) {
    if (!isLoggedIn) {
        handleLoginScreenClick(mousePos);
    } else {
        if (currentView == View::Home) {

            sf::FloatRect userIdBox(sf::Vector2f(20, 120), sf::Vector2f(200, 40));
            if (userIdBox.contains(mousePos)) {
                homeUserIdInputActive = true;
                homePageIdInputActive = false;
                likePostInputActive = false;
                commentPostIdActive = false;
                commentTextActive = false;
                viewPostIdActive = false;
                return;
            }

            sf::FloatRect pageIdBox(sf::Vector2f(20, 170), sf::Vector2f(200, 40));
            if (pageIdBox.contains(mousePos)) {
                homePageIdInputActive = true;
                homeUserIdInputActive = false;
                likePostInputActive = false;
                commentPostIdActive = false;
                commentTextActive = false;
                viewPostIdActive = false;
                return;
            }

            sf::FloatRect likePostInputBox(sf::Vector2f(20, 230), sf::Vector2f(200, 40));
            if (likePostInputBox.contains(mousePos)) {
                likePostInputActive = true;
                homeUserIdInputActive = false;
                homePageIdInputActive = false;
                commentPostIdActive = false;
                commentTextActive = false;
                viewPostIdActive = false;
                return;
            }

            sf::FloatRect commentPostIdBox(sf::Vector2f(20, 290), sf::Vector2f(200, 40));
            if (commentPostIdBox.contains(mousePos)) {
                commentPostIdActive = true;
                likePostInputActive = false;
                homeUserIdInputActive = false;
                homePageIdInputActive = false;
                commentTextActive = false;
                viewPostIdActive = false;
                return;
            }

            sf::FloatRect commentTextBox(sf::Vector2f(230, 290), sf::Vector2f(300, 40));
            if (commentTextBox.contains(mousePos)) {
                commentTextActive = true;
                likePostInputActive = false;
                homeUserIdInputActive = false;
                homePageIdInputActive = false;
                commentPostIdActive = false;
                viewPostIdActive = false;
                return;
            }

            sf::FloatRect viewPostIdBox(sf::Vector2f(20, 350), sf::Vector2f(200, 40));
            if (viewPostIdBox.contains(mousePos)) {
                viewPostIdActive = true;
                likePostInputActive = false;
                homeUserIdInputActive = false;
                homePageIdInputActive = false;
                commentPostIdActive = false;
                commentTextActive = false;
                return;
            }

            for (const auto& [rect, action, postId] : homeFeedButtons) {
                if (rect.contains(mousePos)) {
                    if (action == "like_input") {
                        if (!likePostIdInput.empty()) {
                            handlePostLikeById(likePostIdInput);
                        }
                        return;
                    } else if (action == "comment_input") {
                        if (!commentPostIdInput.empty() && !commentText.empty()) {
                            handleCommentOnPost(commentPostIdInput, commentText);
                            commentText.clear();
                        }
                        return;
                    } else if (action == "view_input") {
                        if (!viewPostIdInput.empty()) {
                            handleViewPost(viewPostIdInput);
                        }
                        return;
                    } else if (action == "like") {
                        handlePostLikeById(postId);
                        return;
                    } else if (action == "comment") {
                        handleCommentOnPost(postId, commentText);
                        return;
                    } else if (action == "view") {
                        handleViewPost(postId);
                        return;
                    }
                }
            }
        }
        handleLoggedInClick(mousePos);
    }
}

void SocialNetworkApp::handleLoginScreenClick(const sf::Vector2f& mousePos) {
    if (currentView == View::Login) {
        if (loginButton.getGlobalBounds().contains(mousePos)) {
            currentView = View::LoginID;
            setupUI();
        } else if (signupButton.getGlobalBounds().contains(mousePos)) {
            currentView = View::LoginPage;
            setupUI();
        }
    } else if (currentView == View::LoginID || currentView == View::LoginPage) {
        if (backArrow.getGlobalBounds().contains(mousePos)) {
            currentView = View::Login;
            setupUI();
            return;
        }
        
        std::string inputName = inputText.getString();
        if (!inputName.empty()) {
            if (loginButton.getGlobalBounds().contains(mousePos)) {
                handleLogin(inputName);
            } else if (signupButton.getGlobalBounds().contains(mousePos)) {
                handleSignup(inputName);
            }
        }
    }
}

void SocialNetworkApp::handleLoggedInClick(const sf::Vector2f& mousePos) {
    handleNavigationClick(mousePos);
    
    switch (currentView) {
        case View::Home:
            handlePostLike(mousePos);
            break;
        case View::Pages:
            handlePageLike(mousePos);
            break;
        case View::Friends:
            handleFriendRequest(mousePos);
            break;
        case View::Profile:
            handleProfileClick(mousePos);
            break;
        default:
            break;
    }
}

void SocialNetworkApp::handleTextInput(uint32_t unicode) {
    if (memoryShareInputActive) {
        if (unicode == '\b') {
            if (!memoryShareText.empty()) memoryShareText.pop_back();
        } else if (unicode == '\r' || unicode == '\n') {
            if (selectedMemoryPost && !memoryShareText.empty()) {
                ShareMemory(selectedMemoryPost, memoryShareText);
                memoryShareText.clear();
                memoryShareInputActive = false;
                selectedMemoryPost = nullptr;
            }
        } else if (unicode != '\r' && unicode != '\n') {
            memoryShareText += static_cast<char>(unicode);
        }
        return;
    }

    if (shareMemoryInputActive) {
        if (unicode == '\b') {
            if (!shareMemoryPostIdInput.empty()) shareMemoryPostIdInput.pop_back();
        } else if (unicode != '\r' && unicode != '\n') {
            shareMemoryPostIdInput += static_cast<char>(unicode);
        }
        return;
    }

    if (unicode < 128) {
        if (!isLoggedIn && (currentView == View::LoginID || currentView == View::LoginPage)) {
            handleLoginTextInput(unicode);
        } else if (isLoggedIn && currentView == View::Profile) {
            handleProfileTextInput(unicode);
        } else if (isLoggedIn && currentView == View::Home) {
            if (homeUserIdInputActive) {
                if (unicode == '\b') {
                    if (!homeUserIdInput.empty()) homeUserIdInput.pop_back();
                } else if (unicode < 128 && unicode != '\r' && unicode != '\n') {
                    homeUserIdInput += static_cast<char>(unicode);
                }
                return;
            }
            if (homePageIdInputActive) {
                if (unicode == '\b') {
                    if (!homePageIdInput.empty()) homePageIdInput.pop_back();
                } else if (unicode < 128 && unicode != '\r' && unicode != '\n') {
                    homePageIdInput += static_cast<char>(unicode);
                }
                return;
            }
            if (likePostInputActive) {
                if (unicode == '\b') {
                    if (!likePostIdInput.empty()) {
                        likePostIdInput.pop_back();
                    }
                } else if (unicode != '\r' && unicode != '\n') {
                    likePostIdInput += static_cast<char>(unicode);
                }
            } else if (commentPostIdActive) {
                if (unicode == '\b') {
                    if (!commentPostIdInput.empty()) {
                        commentPostIdInput.pop_back();
                    }
                } else if (unicode != '\r' && unicode != '\n') {
                    commentPostIdInput += static_cast<char>(unicode);
                }
            } else if (commentTextActive) {
                if (unicode == '\b') {
                    if (!commentText.empty()) {
                        commentText.pop_back();
                    }
                } else if (unicode != '\r' && unicode != '\n') {
                    commentText += static_cast<char>(unicode);
                }
            } else if (viewPostIdActive) {
                if (unicode == '\b') {
                    if (!viewPostIdInput.empty()) {
                        viewPostIdInput.pop_back();
                    }
                } else if (unicode != '\r' && unicode != '\n') {
                    viewPostIdInput += static_cast<char>(unicode);
                }
            }
        }
    }
}

void SocialNetworkApp::handleLoginTextInput(uint32_t unicode) {
    std::string currentText = inputText.getString();
    if (unicode == '\b') {
        if (!currentText.empty()) {
            currentText.pop_back();
            inputText.setString(currentText);
        }
    } else if (unicode != '\r' && unicode != '\n') {
        currentText += static_cast<char>(unicode);
        inputText.setString(currentText);
    }
}

void SocialNetworkApp::handleProfileTextInput(uint32_t unicode) {
    if (activityTypeActive) {

        return;
    }
    if (activityValueActive) {
        if (unicode == '\b' && !activityValue.empty()) {
            activityValue.pop_back();
        } else if (unicode < 128 && unicode != '\r' && unicode != '\n') {
            activityValue += static_cast<char>(unicode);
        }
    }
    if (profileInputActive) {
        if (unicode == '\b' && !profilePostInput.empty()) {
            profilePostInput.pop_back();
        } else if (unicode < 128 && unicode != '\r' && unicode != '\n') {
            profilePostInput += static_cast<char>(unicode);
        }
    }
    if (dateInputActive) {
        if (unicode == '\b' && !dateInput.empty()) {
            dateInput.pop_back();
        } else if (unicode < 128 && unicode != '\r' && unicode != '\n') {
            char c = static_cast<char>(unicode);
            if ((c >= '0' && c <= '9') || c == '/') {
                dateInput += c;
            }
        }
    }
}

void SocialNetworkApp::handleLogin(const std::string& inputName) {
    if (currentView == View::LoginID) {
        bool userExists = false;
        for (auto user : users) {
            if (user->getName() == inputName || user->getId() == inputName) {
                currentUser = user;
                isLoggedIn = true;
                currentView = View::Home;
                viewPage = nullptr;  
                setupNavigationBar();
                std::cout << "Logged in as: " << inputName << std::endl;
                userExists = true;
                break;
            }
        }
        if (!userExists) {
            std::cout << "User not found. Please sign up." << std::endl;
        }
    } else {  
        bool pageExists = false;
        for (auto page : pages) {
            if (page->getName() == inputName) {
                currentUser = reinterpret_cast<User*>(page);
                isLoggedIn = true;
                currentView = View::Profile;
                viewPage = nullptr;  
                setupNavigationBar();
                std::cout << "Logged in as page: " << inputName << std::endl;
                pageExists = true;
                break;
            }
        }
        if (!pageExists) {
            std::cout << "Page not found. Please sign up." << std::endl;
        }
    }
}

void SocialNetworkApp::handleSignup(const std::string& inputName) {
    if (currentView == View::LoginID) {
        bool userExists = false;
        for (auto user : users) {
            if (user->getName() == inputName) {
                std::cout << "User already exists. Please login." << std::endl;
                userExists = true;
                break;
            }
        }
        if (!userExists) {
            saveUser(inputName);

            currentUser = nullptr;
            for (auto user : users) {
                if (user->getName() == inputName) {
                    currentUser = user;
                    break;
                }
            }
            if (currentUser) {
                isLoggedIn = true;
                currentView = View::Home;
                viewPage = nullptr;  
                setupNavigationBar();
                std::cout << "Created new personal ID: " << inputName << std::endl;
            } else {
                std::cerr << "Error: User not found after signup!" << std::endl;
            }
        }
    } else {  
        bool pageExists = false;
        for (auto page : pages) {
            if (page->getName() == inputName) {
                std::cout << "Page already exists. Please login." << std::endl;
                pageExists = true;
                break;
            }
        }
        if (!pageExists) {
            savePage(inputName);

            currentUser = nullptr;
            for (auto page : pages) {
                if (page->getName() == inputName) {
                    currentUser = reinterpret_cast<User*>(page);
                    break;
                }
            }
            if (currentUser) {
                isLoggedIn = true;
                currentView = View::Profile;
                viewPage = nullptr;  
                setupNavigationBar();
                std::cout << "Created new page: " << inputName << std::endl;
            } else {
                std::cerr << "Error: Page not found after signup!" << std::endl;
            }
        }
    }
}

void SocialNetworkApp::handleProfileClick(const sf::Vector2f& mousePos) {

    sf::FloatRect activityTypeBox(sf::Vector2f(180, 68), sf::Vector2f(180, 32));
    if (activityTypeBox.contains(mousePos)) {
        selectedActivityType = (selectedActivityType % 4) + 1; 
        activityTypeActive = true;
        profileInputActive = false;
        dateInputActive = false;
        activityValueActive = false;
        return;
    }

    sf::FloatRect activityInputBox(sf::Vector2f(20, 128), sf::Vector2f(340, 32));
    if (activityInputBox.contains(mousePos)) {
        activityValueActive = true;
        profileInputActive = false;
        dateInputActive = false;
        activityTypeActive = false;
        return;
    }

    sf::FloatRect postInputBox(sf::Vector2f(20, 188), sf::Vector2f(340, 32));
    if (postInputBox.contains(mousePos)) {
        profileInputActive = true;
        activityValueActive = false;
        dateInputActive = false;
        activityTypeActive = false;
        return;
    }

    sf::FloatRect dateInputBox(sf::Vector2f(20, 248), sf::Vector2f(180, 32));
    if (dateInputBox.contains(mousePos)) {
        dateInputActive = true;
        profileInputActive = false;
        activityValueActive = false;
        activityTypeActive = false;
        return;
    }

    sf::FloatRect addPostButton(sf::Vector2f(20, 308), sf::Vector2f(180, 40));
    if (addPostButton.contains(mousePos) && !profilePostInput.empty() && !dateInput.empty()) {
        try {

            std::tm tm = {};
            std::istringstream ss(dateInput);
            ss >> std::get_time(&tm, "%d/%m/%Y");
            std::time_t postTime = std::mktime(&tm);
            if (postTime == -1) {
                postTime = std::time(nullptr); 
            }
            std::string postId = "post" + std::to_string(globalPostCounter++);
            Activity* activity = nullptr;
            if (isCurrentUserPage()) {
                Page* page = nullptr;
                for (auto p : pages) {
                    if (p && currentUser && p->getId() == currentUser->getId()) {
                        page = p;
                        break;
                    }
                }
                if (page && currentUser && page == reinterpret_cast<Page*>(currentUser)) {
                    try {
                        std::string safeText = profilePostInput.empty() ? "No content" : profilePostInput;
                        activity = new Activity(postId, safeText, postTime, selectedActivityType, "-");
                        if (activity) {
                            page->addPost(activity);
                            savePostToFile(activity, page->getId());
                            profilePostInput.clear();
                            dateInput.clear();
                            activityValue.clear();
                            std::cout << "Clicked Add Post. Post added." << std::endl;
                        }
                    } catch (const std::exception& e) {
                        std::cerr << "Error creating activity: " << e.what() << std::endl;
                        if (activity) {
                            delete activity;
                            activity = nullptr;
                        }
                    }
                } else {
                    std::cerr << "[ERROR] Page pointer invalid or cast mismatch when adding post as page." << std::endl;
                }
            } else {
                try {
                    std::string safeText = profilePostInput.empty() ? "No content" : profilePostInput;
                    std::string safeValue = activityValue.empty() ? "-" : activityValue;
                    activity = new Activity(postId, safeText, postTime, selectedActivityType, safeValue);
                    if (activity) {
                        currentUser->addPost(activity);
                        savePostToFile(activity, currentUser->getId());
                        profilePostInput.clear();
                        dateInput.clear();
                        activityValue.clear();
                        std::cout << "Clicked Add Post. Post added." << std::endl;
                    }
                } catch (const std::exception& e) {
                    std::cerr << "Error creating activity: " << e.what() << std::endl;
                    if (activity) {
                        delete activity;
                        activity = nullptr;
                    }
                }
            }
        } catch (const std::exception& e) {
            std::cerr << "Error in post creation: " << e.what() << std::endl;
        }
        return;
    }

    sf::FloatRect seeMemoriesButton(sf::Vector2f(20, 244), sf::Vector2f(200, 40));
    if (seeMemoriesButton.contains(mousePos)) {
        showMemories = true;
        todaysMemories.clear();

    }
    sf::FloatRect shareMemoriesButton(sf::Vector2f(230, 244), sf::Vector2f(200, 40));
    if (shareMemoriesButton.contains(mousePos)) {
        shareMemoryInputActive = true;
        shareMemoryPostIdInput.clear();
        return;
    }

}

void SocialNetworkApp::update() {

    if (isLoggedIn) {

    }
}

void SocialNetworkApp::render() {
    window.clear(sf::Color::White);

    if (!isLoggedIn) {

        window.draw(titleText);

        if (currentView == View::Login) {

            sf::Text selectTitle(font, "Select", 30);
            selectTitle.setFillColor(sf::Color::Black);
            selectTitle.setStyle(sf::Text::Bold);
            centerText(selectTitle, sf::FloatRect(sf::Vector2f(0, 200), sf::Vector2f(window.getSize().x, 50)));
            window.draw(selectTitle);
            window.draw(loginButton);
            window.draw(signupButton);
            window.draw(loginText);
            window.draw(signupText);
        }
        else if (currentView == View::LoginID || currentView == View::LoginPage) {

            sf::Text nameTitle(font, (currentView == View::LoginID) ? "Personal ID" : "Page", 30);
            nameTitle.setFillColor(sf::Color::Black);
            nameTitle.setStyle(sf::Text::Bold);
            centerText(nameTitle, sf::FloatRect(sf::Vector2f(0, 200), sf::Vector2f(window.getSize().x, 50)));
            window.draw(nameTitle);
            window.draw(inputBox);
            window.draw(inputText);
            window.draw(loginButton);
            window.draw(loginText);
            window.draw(signupButton);
            window.draw(signupText);
            window.draw(backArrow);
            sf::ConvexShape arrowHead;
            arrowHead.setPointCount(3);
            arrowHead.setPoint(0, sf::Vector2f(35, 40));
            arrowHead.setPoint(1, sf::Vector2f(20, 40));
            arrowHead.setPoint(2, sf::Vector2f(27.5, 25));
            arrowHead.setFillColor(sf::Color::Black);
            window.draw(arrowHead);
        }
    } else {

        for (const auto& button : navigationButtons) {
            window.draw(button);
        }
        for (const auto& text : navigationTexts) {
            window.draw(text);
        }


        bool isPage = currentUser && currentUser->getName().rfind("Owner_", 0) == 0;
        switch (currentView) {
            case View::Home:
                if (!isPage) renderHome();
                break;
            case View::Profile:
                renderProfile();
                break;
            case View::Friends:
                if (!isPage) renderFriends();
                break;
            case View::Pages:
                if (!isPage) renderPages();
                break;
            default:
                break;
        }
    }

    window.display();
}

void SocialNetworkApp::run() {
    while (window.isOpen()) {
        handleEvents();
        update();
        render();
    }
}

std::string SocialNetworkApp::getTimeAgo(std::time_t postTime) {
    std::time_t now = std::time(nullptr);
    double diff = difftime(now, postTime);
    
    if (diff < 60) {
        return "just now";
    } else if (diff < 3600) {
        int minutes = static_cast<int>(diff / 60);
        return std::to_string(minutes) + " minutes ago";
    } else if (diff < 86400) {
        int hours = static_cast<int>(diff / 3600);
        return std::to_string(hours) + " hours ago";
    } else {
        int days = static_cast<int>(diff / 86400);
        return std::to_string(days) + " days ago";
    }
}

void SocialNetworkApp::setupUI() {
    window.setFramerateLimit(60);
    
    float windowWidth = window.getSize().x;
    float windowHeight = window.getSize().y;
    float buttonWidth = 150.0f; 
    float buttonHeight = 50.0f;
    float spacing = 20.0f;


    titleText.setFont(font);
    titleText.setString("Social Network");
    titleText.setCharacterSize(40);
    titleText.setFillColor(sf::Color::Black);
    titleText.setStyle(sf::Text::Bold);
    centerText(titleText, sf::FloatRect(sf::Vector2f(0, 100), sf::Vector2f(windowWidth, 50)));

    if (currentView == View::Login) {

        sf::Text selectTitle(font, "Select", 30);
        selectTitle.setFillColor(sf::Color::Black);
        selectTitle.setStyle(sf::Text::Bold);
        centerText(selectTitle, sf::FloatRect(sf::Vector2f(0, 200), sf::Vector2f(windowWidth, 50)));


        loginButton.setSize(sf::Vector2f(buttonWidth, buttonHeight));
        loginButton.setFillColor(sf::Color(65, 105, 225)); 
        loginButton.setOutlineColor(sf::Color::White);
        loginButton.setOutlineThickness(2);
        loginButton.setPosition(sf::Vector2f((windowWidth - buttonWidth) / 2 - buttonWidth - spacing, windowHeight / 2));
        
        loginText.setFont(font);
        loginText.setString("ID");
        loginText.setCharacterSize(24);
        loginText.setFillColor(sf::Color::White);
        loginText.setStyle(sf::Text::Bold);
        centerText(loginText, sf::FloatRect(loginButton.getPosition(), loginButton.getSize()));
        

        signupButton.setSize(sf::Vector2f(buttonWidth, buttonHeight));
        signupButton.setFillColor(sf::Color(46, 139, 87)); 
        signupButton.setOutlineColor(sf::Color::White);
        signupButton.setOutlineThickness(2);
        signupButton.setPosition(sf::Vector2f((windowWidth - buttonWidth) / 2 + buttonWidth + spacing, windowHeight / 2));
        
        signupText.setFont(font);
        signupText.setString("Page");
        signupText.setCharacterSize(24);
        signupText.setFillColor(sf::Color::White);
        signupText.setStyle(sf::Text::Bold);
        centerText(signupText, sf::FloatRect(signupButton.getPosition(), signupButton.getSize()));
    }
    else if (currentView == View::LoginID || currentView == View::LoginPage) {

        std::string title = (currentView == View::LoginID) ? "Personal ID" : "Page";
        sf::Text nameTitle(font, title, 30);
        nameTitle.setFillColor(sf::Color::Black);
        nameTitle.setStyle(sf::Text::Bold);
        centerText(nameTitle, sf::FloatRect(sf::Vector2f(0, 200), sf::Vector2f(windowWidth, 50)));


        float totalWidth = buttonWidth * 2 + buttonWidth * 1.5f + spacing * 2;
        float startX = (windowWidth - totalWidth) / 2;


        inputBox.setSize(sf::Vector2f(buttonWidth * 1.5f, buttonHeight));
        inputBox.setFillColor(sf::Color::White);
        inputBox.setOutlineColor(sf::Color::Black);
        inputBox.setOutlineThickness(2);
        inputBox.setPosition(sf::Vector2f(startX, windowHeight / 2));
        
        inputText.setFont(font);
        inputText.setCharacterSize(24);
        inputText.setFillColor(sf::Color::Black);
        inputText.setPosition(sf::Vector2f(inputBox.getPosition().x + 10, inputBox.getPosition().y + 10));


        loginButton.setSize(sf::Vector2f(buttonWidth, buttonHeight));
        loginButton.setFillColor(sf::Color(65, 105, 225)); 
        loginButton.setOutlineColor(sf::Color::White);
        loginButton.setOutlineThickness(2);
        loginButton.setPosition(sf::Vector2f(startX + buttonWidth * 1.5f + spacing, windowHeight / 2));
        
        loginText.setFont(font);
        loginText.setString("Login");
        loginText.setCharacterSize(24);
        loginText.setFillColor(sf::Color::White);
        loginText.setStyle(sf::Text::Bold);
        centerText(loginText, sf::FloatRect(loginButton.getPosition(), loginButton.getSize()));


        signupButton.setSize(sf::Vector2f(buttonWidth, buttonHeight));
        signupButton.setFillColor(sf::Color(46, 139, 87)); 
        signupButton.setOutlineColor(sf::Color::White);
        signupButton.setOutlineThickness(2);
        signupButton.setPosition(sf::Vector2f(startX + buttonWidth * 1.5f + buttonWidth + spacing * 2, windowHeight / 2));
        
        signupText.setFont(font);
        signupText.setString("Sign Up");
        signupText.setCharacterSize(24);
        signupText.setFillColor(sf::Color::White);
        signupText.setStyle(sf::Text::Bold);
        centerText(signupText, sf::FloatRect(signupButton.getPosition(), signupButton.getSize()));
    }
    

    if (isLoggedIn) {
        setupNavigationBar();
    }

    if (currentView == View::LoginID || currentView == View::LoginPage) {
        backArrow.setPosition(sf::Vector2f(20, 20));
    }
}

void SocialNetworkApp::handleCommentOnPost(const std::string& postId, const std::string& commentText) {
    if (!currentUser) return;
    bool found = false;
    for (int i = 0; i < currentUser->getFriendCount(); ++i) {
        User* friend_ = currentUser->getFriend(i);
        for (int j = 0; j < friend_->getPostCount(); ++j) {
            Post* post = friend_->getPost(j);
            if (post && post->getId() == postId) {
                Comment* comment = new Comment(commentText, currentUser);
                post->addComment(comment);
                saveCommentToFile(postId, currentUser->getName(), commentText);
                found = true;
                break;
            }
        }
        if (found) break;
    }
    if (!found) {
        for (int i = 0; i < currentUser->getLikedPagesCount(); ++i) {
            Page* page = currentUser->getLikedPage(i);
            for (int j = 0; j < page->getPostCount(); ++j) {
                Post* post = page->getPost(j);
                if (post && post->getId() == postId) {
                    Comment* comment = new Comment(commentText, currentUser);
                    post->addComment(comment);
                    saveCommentToFile(postId, currentUser->getName(), commentText);
                    found = true;
                    break;
                }
            }
            if (found) break;
        }
    }
    std::cout << (found ? "Commented on post: " : "Post not found: ") << postId << std::endl;
}

void SocialNetworkApp::showPostInWindow(Post* post) {
    if (!post) return;
    sf::RenderWindow postWindow(sf::VideoMode(sf::Vector2u(600, 400)), "View Post");
    postWindow.setFramerateLimit(60);
    while (postWindow.isOpen()) {
        std::optional<sf::Event> eventOpt;
        while ((eventOpt = postWindow.pollEvent())) {
            const sf::Event& event = *eventOpt;
            event.visit([&](const auto& e) {
                using T = std::decay_t<decltype(e)>;
                if constexpr (std::is_same_v<T, sf::Event::Closed>) {
                    postWindow.close();
                }
            });
        }
        postWindow.clear(sf::Color::White);
        float y = 30;

        sf::Text postText(font, post->getText(), 20);
        postText.setFillColor(sf::Color::Black);
        postText.setPosition(sf::Vector2f(30, y));
        postWindow.draw(postText);
        y += 40;

        std::string timeText = "Posted " + getTimeAgo(post->getSharedDate());
        sf::Text postTime(font, timeText, 16);
        postTime.setFillColor(sf::Color(100, 100, 100));
        postTime.setPosition(sf::Vector2f(30, y));
        postWindow.draw(postTime);
        y += 30;

        std::string likesStr = "Likes: ";
        for (int l = 0; l < post->getLikesCount(); ++l) {
            User* liker = post->getLike(l);
            if (liker) {
                likesStr += liker->getName();
                if (l < post->getLikesCount() - 1) likesStr += ", ";
            }
        }
        if (post->getLikesCount() == 0) likesStr += "No one yet";
        sf::Text likesText(font, likesStr, 16);
        likesText.setFillColor(sf::Color(65, 105, 225));
        likesText.setPosition(sf::Vector2f(30, y));
        postWindow.draw(likesText);
        y += 30;

        sf::Text commentsTitle(font, "Comments:", 16);
        commentsTitle.setFillColor(sf::Color(120, 120, 120));
        commentsTitle.setPosition(sf::Vector2f(30, y));
        postWindow.draw(commentsTitle);
        y += 25;
        for (int c = 0; c < post->getCommentCount(); ++c) {
            Comment* comment = post->getComment(c);
            if (!comment) continue;
            std::string commentStr = comment->getAuthor()->getName() + ": \"" + comment->getText() + "\"";
            sf::Text commentText(font, commentStr, 15);
            commentText.setFillColor(sf::Color(80, 80, 80));
            commentText.setPosition(sf::Vector2f(40, y));
            postWindow.draw(commentText);
            y += 22;
        }
        postWindow.display();
    }
}

void SocialNetworkApp::handleViewPost(const std::string& postId) {
    if (!currentUser) return;
    bool found = false;
    Post* foundPost = nullptr;

    for (int i = 0; i < currentUser->getFriendCount(); ++i) {
        User* friend_ = currentUser->getFriend(i);
        for (int j = 0; j < friend_->getPostCount(); ++j) {
            Post* post = friend_->getPost(j);
            if (post && post->getId() == postId) {
                foundPost = post;
                found = true;
                break;
            }
        }
        if (found) break;
    }

    if (!found) {
        for (int i = 0; i < currentUser->getLikedPagesCount(); ++i) {
            Page* page = currentUser->getLikedPage(i);
            for (int j = 0; j < page->getPostCount(); ++j) {
                Post* post = page->getPost(j);
                if (post && post->getId() == postId) {
                    foundPost = post;
                    found = true;
                    break;
                }
            }
            if (found) break;
        }
    }
    if (foundPost) {
        showPostInWindow(foundPost);
    } else {
        std::cout << "Post not found: " << postId << std::endl;
    }
}





void SocialNetworkApp::ShareMemory(Post* originalPost, const std::string& text) {
    if (!currentUser || !originalPost) return;


    std::string memoryId = "memory" + std::to_string(currentUser->getPostCount() + 1);
    time_t currentTime = std::time(nullptr);
    Memory* memory = new Memory(memoryId, text, currentTime, originalPost, originalPost->getSharedDate());
    

    currentUser->addPost(memory);
    
    memoryShareText.clear();
    memoryShareInputActive = false;
    selectedMemoryPost = nullptr;
    showMemories = false;
}


void SocialNetworkApp::savePostToFile(Activity* activity, const std::string& userId) {
    std::ofstream file("build/posts.txt", std::ios::app);
    if (file.is_open()) {
        file << activity->getId() << "|" << userId << "|" << activity->getType() << "|" 
             << activity->getValue() << "|" << activity->getText() << "|" 
             << activity->getSharedDate() << std::endl;
        file.close();
    }
}

void SocialNetworkApp::saveLikeToFile(const std::string& postId, const std::string& userName) {
    std::ofstream file(likesFilePath, std::ios::app);
    if (!file.is_open()) return;
    file << postId << "|" << userName << "\n";
    file.close();
}

void SocialNetworkApp::saveCommentToFile(const std::string& postId, const std::string& userName, const std::string& text) {
    std::ofstream file(commentsFilePath2, std::ios::app);
    if (!file.is_open()) return;
    file << postId << "|" << userName << "|" << text << "\n";
    file.close();
}

void SocialNetworkApp::loadAllPosts() {
    std::ifstream file("build/posts.txt");
    if (file.is_open()) {
        std::string line;
        std::set<std::string> seenPosts;
        while (std::getline(file, line)) {
            std::istringstream iss(line);
            std::string postId, userId, activityTypeStr, activityContent, postContent, dateStr;
            if (std::getline(iss, postId, '|') && std::getline(iss, userId, '|') &&
                std::getline(iss, activityTypeStr, '|') && std::getline(iss, activityContent, '|') &&
                std::getline(iss, postContent, '|') && std::getline(iss, dateStr)) {

                int activityType = 1;
                if (activityTypeStr == "feeling") activityType = 1;
                else if (activityTypeStr == "thinking about") activityType = 2;
                else if (activityTypeStr == "making") activityType = 3;
                else if (activityTypeStr == "celebration" || activityTypeStr == "celebrating") activityType = 4;

                std::tm tm = {};
                std::istringstream dss(dateStr);
                dss >> std::get_time(&tm, "%d/%m/%Y");
                std::time_t postTime = std::mktime(&tm);
                if (postTime == -1) postTime = std::time(nullptr);

                Activity* activity = new Activity(postId, postContent, postTime, activityType, activityContent);

                bool attached = false;
                for (auto user : users) {
                    if (user->getId() == userId) {
                        user->addPost(activity);
                        attached = true;
                        break;
                    }
                }
                if (!attached) {
                    for (auto page : pages) {
                        if (page->getId() == userId) {
                            page->addPost(activity);
                            break;
                        }
                    }
                }
            } else {
                std::cerr << "[WARNING] Malformed post line: " << line << std::endl;
            }
        }
        file.close();
    }
}
void SocialNetworkApp::loadLikesAndCommentsFromFiles() {

    std::ifstream likeFile("build/likes.txt");
    if (likeFile.is_open()) {
        std::string line;
        while (std::getline(likeFile, line)) {
            std::istringstream iss(line);
            std::string postId, userName;
            if (std::getline(iss, postId, '|') && std::getline(iss, userName)) {

                User* liker = nullptr;
                for (auto user : users) {
                    if (user->getName() == userName) { liker = user; break; }
                }
                if (!liker) continue;

                for (auto user : users) {
                    for (int i = 0; i < user->getPostCount(); ++i) {
                        Post* post = user->getPost(i);
                        if (post && post->getId() == postId) {
                            post->addLike(liker);
                        }
                    }
                }
                for (auto page : pages) {
                    for (int i = 0; i < page->getPostCount(); ++i) {
                        Post* post = page->getPost(i);
                        if (post && post->getId() == postId) {
                            post->addLike(liker);
                        }
                    }
                }
            }
        }
        likeFile.close();
    }

    std::ifstream commentFile("build/comments.txt");
    if (commentFile.is_open()) {
        std::string line;
        while (std::getline(commentFile, line)) {
            std::istringstream iss(line);
            std::string postId, userName, text;
            if (std::getline(iss, postId, '|') && std::getline(iss, userName, '|') && std::getline(iss, text)) {

                User* commenter = nullptr;
                for (auto user : users) {
                    if (user->getName() == userName) { commenter = user; break; }
                }
                if (!commenter) continue;

                for (auto user : users) {
                    for (int i = 0; i < user->getPostCount(); ++i) {
                        Post* post = user->getPost(i);
                        if (post && post->getId() == postId) {
                            post->addComment(new Comment(text, commenter));
                        }
                    }
                }
                for (auto page : pages) {
                    for (int i = 0; i < page->getPostCount(); ++i) {
                        Post* post = page->getPost(i);
                        if (post && post->getId() == postId) {
                            post->addComment(new Comment(text, commenter));
                        }
                    }
                }
            }
        }
        commentFile.close();
    }
}


void SocialNetworkApp::handlePostLikeById(const std::string& postId) {
    if (!currentUser) return;

    for (int i = 0; i < currentUser->getFriendCount(); ++i) {
        User* friend_ = currentUser->getFriend(i);
        for (int j = 0; j < friend_->getPostCount(); ++j) {
            Post* post = friend_->getPost(j);
            if (post && post->getId() == postId) {
                post->addLike(currentUser);
                saveLikeToFile(postId, currentUser->getName());
                return;
            }
        }
    }
    for (int i = 0; i < currentUser->getLikedPagesCount(); ++i) {
        Page* page = currentUser->getLikedPage(i);
        for (int j = 0; j < page->getPostCount(); ++j) {
            Post* post = page->getPost(j);
            if (post && post->getId() == postId) {
                post->addLike(currentUser);
                saveLikeToFile(postId, currentUser->getName());
                return;
            }
        }
    }
}


bool SocialNetworkApp::isCurrentUserPage() const {
    for (auto page : pages) {
        if (reinterpret_cast<User*>(page) == currentUser) return true;
    }
    return false;
}



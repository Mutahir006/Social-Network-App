#pragma once

#include <SFML/Graphics.hpp>
#include <SFML/Window.hpp>
#include <string>
#include <vector>
#include <memory>
#include <optional>
#include <ctime>
#include "User.h"
#include "Page.h"
#include "Post.h"
#include "Activity.h"
#include "Comment.h"
#include "Memory.h"

class SocialNetworkApp {
public:
    enum class View {
        Login,
        LoginID,
        LoginPage,
        Home,
        Profile,
        Friends,
        Pages
    };

    SocialNetworkApp();
    ~SocialNetworkApp();
    void run();

private:

    std::string postsFilePath;
    std::string commentsFilePath;
    std::string likesFilePath;
    std::string commentsFilePath2;


    sf::RenderWindow window;
    sf::Font font;
    sf::Text titleText;
    sf::Text loginText;
    sf::Text signupText;
    sf::Text inputText;
    sf::RectangleShape loginButton;
    sf::RectangleShape signupButton;
    sf::RectangleShape inputBox;
    sf::RectangleShape backArrow;
    std::vector<sf::RectangleShape> navigationButtons;
    std::vector<sf::Text> navigationTexts;


    User* currentUser;
    Page* viewPage;
    bool isLoggedIn;
    View currentView;
    float homeScrollOffset;
    bool showMemories;
    std::vector<Post*> todaysMemories;
    Post* selectedMemoryPost;
    std::string memoryShareText;
    bool memoryShareInputActive;
    bool shareMemoryInputActive;
    std::string shareMemoryPostIdInput;


    bool profileInputActive;
    bool valueInputActive;
    bool activityValueActive;
    bool dateInputActive;
    bool commentPostIdActive;
    bool commentTextActive;
    bool viewPostIdActive;
    bool likePostInputActive;
    bool idNameInputActive;
    bool pageNameInputActive;
    std::string profilePostInput;
    std::string activityValue;
    std::string dateInput;
    std::string commentPostIdInput;
    std::string commentText;
    std::string viewPostIdInput;
    std::string likePostIdInput;
    std::string idNameInput;
    std::string pageNameInput;
    int selectedActivityType;
    bool activityTypeActive;


    std::vector<User*> users;
    std::vector<Page*> pages;


    void setupUI();
    void setupNavigationBar();
    void handleEvents();
    void handleMouseClick(const sf::Vector2f& mousePos);
    void handleTextInput(uint32_t unicode);
    void handleLoginScreenClick(const sf::Vector2f& mousePos);
    void handleLoggedInClick(const sf::Vector2f& mousePos);
    void handleNavigationClick(const sf::Vector2f& mousePos);
    void handleProfileClick(const sf::Vector2f& mousePos);
    void handlePostLike(const sf::Vector2f& mousePos);
    void handlePageLike(const sf::Vector2f& mousePos);
    void handleFriendRequest(const sf::Vector2f& mousePos);
    void handleLoginTextInput(uint32_t unicode);
    void handleProfileTextInput(uint32_t unicode);
    void handleLogin(const std::string& inputName);
    void handleSignup(const std::string& inputName);
    void handleCommentOnPost(const std::string& postId, const std::string& commentText);
    void handleViewPost(const std::string& postId);
    void ShareMemory(Post* originalPost, const std::string& text);
    void showPostInWindow(Post* post);
    void loadUsers();
    void loadPages();
    void saveUser(const std::string& username);
    void savePage(const std::string& name);
    void update();
    void render();
    void renderHome();
    void renderProfile();
    void renderFriends();
    void renderPages();
    void renderSecondScreen();
    void renderPost(Post* post, float yPos);
    void centerText(sf::Text& text, const sf::FloatRect& bounds);
    std::string getTimeAgo(std::time_t postTime);
    bool isPostRecent(Post* post);

    int globalPostCounter;
    void loadAllPosts();
    void saveAllPosts();
    void loadAllCommentsAndLikes();
    void saveComment(const std::string& postId, const std::string& userId, const std::string& text, std::time_t date);
    void saveLike(const std::string& postId, const std::string& userId);
    void savePostToFile(Activity* activity, const std::string& userId);
    void saveLikeToFile(const std::string& postId, const std::string& userName);
    void saveCommentToFile(const std::string& postId, const std::string& userName, const std::string& text);
    void loadLikesAndCommentsFromFiles();

    std::string homeUserIdInput;
    bool homeUserIdInputActive;
    std::string homePageIdInput;
    bool homePageIdInputActive;

    void handlePostLikeById(const std::string& postId);

    int selectedContentType; 

    float profileScrollOffset; 

    bool isCurrentUserPage() const;
};

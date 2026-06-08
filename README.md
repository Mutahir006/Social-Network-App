# Social Network App

A C++ Object-Oriented Programming project that implements a simple desktop social network using SFML. The application lets users sign up or log in, view a home feed, create activity posts, like posts, comment on posts, browse friends and pages, and share memories.

## Features

- User login and signup
- Home feed with recent posts
- User profiles and timelines
- Activity posts with types such as feeling, thinking about, making, and celebrating
- Post likes and comments
- Friend and page views
- Page data support
- Memory viewing and sharing
- File-based persistence for users, pages, posts, comments, and likes
- SFML graphical interface

## OOP Design

The project is organized around these main classes:

- `SocialNetworkApp`: Controls the SFML window, screens, input handling, rendering, loading data, and saving data.
- `User`: Stores a user's id, name, posts, friends, and liked pages.
- `Page`: Represents a social network page with an id, name, owner, and posts.
- `Post`: Base class for social posts. Stores text, date, likes, and comments.
- `Activity`: Inherits from `Post` and adds an activity type and activity value.
- `Memory`: Inherits from `Post` and links back to an original post.
- `Comment`: Stores comment text, author information, and timestamp.

This structure demonstrates core OOP concepts including encapsulation, composition, inheritance, and polymorphism.

## Project Structure

```text
.
+-- assets/
|   +-- fonts/
|       +-- arial.ttf
+-- include/
|   +-- Activity.h
|   +-- Comment.h
|   +-- Memory.h
|   +-- Page.h
|   +-- Post.h
|   +-- SocialNetworkApp.h
|   +-- User.h
+-- src/
|   +-- Activity.cpp
|   +-- Comment.cpp
|   +-- main.cpp
|   +-- Memory.cpp
|   +-- Page.cpp
|   +-- Post.cpp
|   +-- SocialNetworkApp.cpp
|   +-- User.cpp
+-- build/build/
|   +-- comments.txt
|   +-- likes.txt
|   +-- pages.txt
|   +-- posts.txt
|   +-- users.txt
+-- CMakeLists.txt
```

## Requirements

- C++17 compatible compiler
- CMake 3.21 or newer
- SFML 3

The `CMakeLists.txt` tries to find SFML 3 locally. If SFML is not installed, CMake uses `FetchContent` to download SFML 3.0.1 during configuration.

## Build and Run

From the project root:

```bash
cmake -S . -B build
cmake --build build
cd build
./SocialNetwork
```

On Windows, the executable may be named:

```bash
SocialNetwork.exe
```

Run the program from inside the `build` directory. The app reads and writes data files using paths such as `build/users.txt`, `build/posts.txt`, `build/comments.txt`, and `build/likes.txt`. CMake copies the seed files into the correct runtime location.

## Data Files

The application uses plain text files for storage:

- `users.txt`: User ids and names
- `pages.txt`: Page ids and names
- `posts.txt`: Post records
- `comments.txt`: Comment records
- `likes.txt`: Like records

These files are loaded when the app starts and updated when users create posts, add comments, or like posts.

## How to Use

1. Start the application.
2. Log in with an existing user name or sign up as a new user.
3. Use the navigation bar to switch between Home, Profile, Friends, and Pages.
4. On the Profile screen, create posts by selecting an activity type, entering activity text, entering post text, and adding a date.
5. On the Home screen, like or comment on posts using their post ids.
6. Use the memory options on the Profile screen to view or share previous posts.

Sample users in the seed data include:

- `waheed khan`
- `ahsan ali`
- `abdullah`
- `abdul ali`

## Notes

- The repository currently contains generated CMake and build output files. For a cleaner submission, keep only source files, headers, assets, seed data, `CMakeLists.txt`, and this README.
- The app depends on `assets/fonts/arial.ttf`, so keep the `assets` folder with the executable's runtime files.
- If SFML cannot be found or downloaded, install SFML 3 manually and configure CMake again.

cmake_minimum_required(VERSION 3.21)
project(SocialNetwork LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

set(SOURCES
    src/main.cpp
    src/SocialNetworkApp.cpp
    src/User.cpp
    src/Page.cpp
    src/Post.cpp
    src/Activity.cpp
    src/Comment.cpp
    src/Memory.cpp
)

add_executable(${PROJECT_NAME} ${SOURCES})
target_include_directories(${PROJECT_NAME} PRIVATE ${CMAKE_SOURCE_DIR}/include)

find_package(SFML 3 COMPONENTS Graphics Window System QUIET)

if(NOT SFML_FOUND)
    include(FetchContent)
    set(BUILD_SHARED_LIBS OFF CACHE BOOL "Build SFML as static libraries" FORCE)
    FetchContent_Declare(
        SFML
        GIT_REPOSITORY https://github.com/SFML/SFML.git
        GIT_TAG 3.0.1
    )
    FetchContent_MakeAvailable(SFML)
endif()

target_link_libraries(${PROJECT_NAME} PRIVATE SFML::Graphics SFML::Window SFML::System)

file(COPY ${CMAKE_SOURCE_DIR}/assets DESTINATION ${CMAKE_BINARY_DIR})

set(SEED_DATA_DIR ${CMAKE_SOURCE_DIR}/build/build)
if(EXISTS ${SEED_DATA_DIR})
    file(MAKE_DIRECTORY ${CMAKE_BINARY_DIR}/build)
    file(COPY
        ${SEED_DATA_DIR}/users.txt
        ${SEED_DATA_DIR}/pages.txt
        ${SEED_DATA_DIR}/posts.txt
        ${SEED_DATA_DIR}/comments.txt
        ${SEED_DATA_DIR}/likes.txt
        DESTINATION ${CMAKE_BINARY_DIR}/build
    )
endif()

message(STATUS "C++ compiler: ${CMAKE_CXX_COMPILER}")
message(STATUS "Executable name: ${PROJECT_NAME}")

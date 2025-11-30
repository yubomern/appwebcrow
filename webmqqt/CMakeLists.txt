cmake_minimum_required(VERSION 3.16)
project(webmqqt LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_BUILD_TYPE Release)

# Include local headers if needed
include_directories(${PROJECT_SOURCE_DIR}/include)

# Fetch Crow library
include(FetchContent)
FetchContent_Declare(
  crow
  GIT_REPOSITORY https://github.com/CrowCpp/Crow.git
  GIT_TAG v1.2.0
)
FetchContent_MakeAvailable(crow)

# Build single main.cpp
#add_executable(webmqqt ${PROJECT_SOURCE_DIR}/app_web_client.cpp)
add_executable(webmqqt ${PROJECT_SOURCE_DIR}/app_28.cpp)
target_link_libraries(webmqqt PRIVATE Crow::Crow pthread)

cmake_minimum_required(VERSION 3.15...3.27)
project(CalendarBackend LANGUAGES CXX)

# Set C++ standard to C++17
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF) # Ensure strict C++17 adherence

# Find Crow library
find_package(Crow CONFIG REQUIRED)

# Find JsonCpp library
find_package(JsonCpp CONFIG REQUIRED) # This will find JsonCpp

# Add your existing C++ source files to a static library
add_library(calendar_lib STATIC
    calendar.cpp
)

# Add the main executable for your Crow application
add_executable(calendar_server main.cpp)

# Link the executable with your calendar library, Crow, and JsonCpp
target_link_libraries(calendar_server PRIVATE calendar_lib Crow::Crow JsonCpp::JsonCpp)

# Optional: Set the output directory for the compiled executable
set_property(TARGET calendar_server

cmake_minimum_required(VERSION 3.14)
project(CalendarApp)

find_package(Crow REQUIRED)

add_executable(calendar_app main.cpp calendar.cpp)
target_link_libraries(calendar_app Crow::Crow)
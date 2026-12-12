cmake_minimum_required(VERSION 3.10)
project(triangulate_image CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

if(NOT CMAKE_BUILD_TYPE)
    set(CMAKE_BUILD_TYPE Release)
endif()

find_package(OpenCV REQUIRED COMPONENTS core imgproc imgcodecs)

add_executable(triangulate_image main.cpp controlador_fluxo.cpp Halfedge.cpp)
target_include_directories(triangulate_image PRIVATE ${CMAKE_CURRENT_SOURCE_DIR})
target_link_libraries(triangulate_image PRIVATE ${OpenCV_LIBS})

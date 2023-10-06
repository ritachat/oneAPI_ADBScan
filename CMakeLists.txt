cmake_minimum_required(VERSION 2.8 FATAL_ERROR)

project(doDBSCAN)

find_package(PCL 1.2 REQUIRED)
SET(CMAKE_CXX_FLAGS "${CMAKE_CXX_FLAGS} -fsycl")


include_directories(${PCL_INCLUDE_DIRS})
link_directories(${PCL_LIBRARY_DIRS})
add_definitions(${PCL_DEFINITIONS})

add_executable (doDBSCAN dbscan_adaptiveK.cpp main.cpp)
target_link_libraries (doDBSCAN pcl_oneapi_kdtree pcl_kdtree pcl_io -lsycl)

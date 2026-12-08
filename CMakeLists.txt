cmake_minimum_required(VERSION 4.0)
project(CMakeWithLib LANGUAGES C)

add_subdirectory(aiv-collections)
add_subdirectory(app)

target_link_libraries(RayApp PRIVATE AivCollectionsLib)

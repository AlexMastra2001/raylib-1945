file(GLOB_RECURSE SOURCES src/*.c)
add_executable(RayApp ${SOURCES})
target_include_directories(RayApp PRIVATE include)

target_link_directories(RayApp PRIVATE lib)
target_link_libraries(RayApp PRIVATE raylibdll)
# target_link_libraries(RayApp PRIVATE clovelibdll)

# target_link_libraries(RayApp AivCollectionsLib)

add_custom_command(
    TARGET RayApp POST_BUILD
    COMMAND ${CMAKE_COMMAND} -E copy_if_different
        ${CMAKE_SOURCE_DIR}/app/lib/raylib.dll $<TARGET_FILE_DIR:RayApp>
)

# add_custom_command(
#     TARGET RayApp POST_BUILD
#     COMMAND ${CMAKE_COMMAND} -E copy_if_different
#         ${CMAKE_SOURCE_DIR}/app/lib/clovelib.dll $<TARGET_FILE_DIR:RayApp>
# )
    
# add_custom_command(
#     TARGET RayApp POST_BUILD
#     COMMAND ${CMAKE_COMMAND} -E copy
#     $<TARGET_FILE:AivCollectionsLib> $<TARGET_FILE_DIR:RayApp>
# )
        
add_custom_command(
    TARGET RayApp POST_BUILD
    COMMAND ${CMAKE_COMMAND} -E copy_directory
    ${CMAKE_SOURCE_DIR}/app/resources $<TARGET_FILE_DIR:RayApp>/resources
)

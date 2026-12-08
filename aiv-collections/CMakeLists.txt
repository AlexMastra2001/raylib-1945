file(GLOB_RECURSE SOURCES src/*.c)
add_library(AivCollectionsLib SHARED ${SOURCES})
target_include_directories(AivCollectionsLib PUBLIC include)
target_compile_definitions(AivCollectionsLib PRIVATE BUILD_DLL)

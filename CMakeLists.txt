cmake_minimum_required(VERSION 3.19)

project(Hooter)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

# Setup release flags properly via CMake variables
set(CMAKE_CXX_FLAGS_RELEASE "${CMAKE_CXX_FLAGS_RELEASE} -O3 -DNDEBUG")

find_package(SDL2 REQUIRED)

# Collect source files
file(GLOB_RECURSE MY_SOURCES CONFIGURE_DEPENDS "${CMAKE_CURRENT_SOURCE_DIR}/src/*.cpp")
add_executable(${CMAKE_PROJECT_NAME} ${MY_SOURCES})

# ONLY add global -O3 if we aren't in a specific build type
if(NOT CMAKE_BUILD_TYPE MATCHES "Release")
    target_compile_options(${CMAKE_PROJECT_NAME} PRIVATE -O3 -DNDEBUG)
endif()

# PLATFORM CONDITIONAL LINKING
if(WIN32)
    # Point to local SDL2 CMake configuration
    set(SDL2_DIR "${CMAKE_CURRENT_SOURCE_DIR}/libs/SDL2/lib/cmake/SDL2")
    include_directories("${CMAKE_CURRENT_SOURCE_DIR}/libs/SDL2/include/SDL2")
    target_link_libraries(${CMAKE_PROJECT_NAME} PRIVATE SDL2::SDL2main SDL2::SDL2)
else()
    find_package(SDL2 REQUIRED)
    target_include_directories(Hooter PRIVATE ${SDL2_INCLUDE_DIRS})
    target_link_libraries(Hooter PRIVATE ${SDL2_LIBRARIES})
    # target_link_libraries(${CMAKE_PROJECT_NAME} PRIVATE SDL2::SDL2)

    # FORCE STRIP UNRECOGNIZED FLAGS ON LINUX/MAC:
    # If the imported SDL2 targets try to inject -mwindows on a non-Windows OS, 
    # this forcibly removes it from the executable's link options interface.
    get_target_property(SDL2_INTERFACE_LINK_OPTS SDL2::SDL2 INTERFACE_LINK_OPTIONS)
    if(SDL2_INTERFACE_LINK_OPTS)
        list(REMOVE_ITEM SDL2_INTERFACE_LINK_OPTS "-mwindows")
        set_target_properties(SDL2::SDL2 PROPERTIES INTERFACE_LINK_OPTIONS "${SDL2_INTERFACE_LINK_OPTS}")
    endif()
endif()


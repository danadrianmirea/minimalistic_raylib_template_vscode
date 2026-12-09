cmake_minimum_required(VERSION 3.10)
project(minimalistic_raylib_template_vscode VERSION 1.0)

# Set C++ standard
set(CMAKE_CXX_STANDARD 14)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# Locate raylib. By default the installed raylib package is used
# (find_package finds raylib-config.cmake). Set RAYLIB_PATH to a raylib
# source directory to build raylib as part of this project instead.
set(RAYLIB_PATH "" CACHE PATH "Optional path to a raylib source directory (leave empty to use installed raylib)")

if(RAYLIB_PATH)
    # Configure static linking for the in-tree raylib build
    set(BUILD_SHARED_LIBS OFF CACHE BOOL "Build shared libraries" FORCE)
    add_subdirectory(${RAYLIB_PATH} ${CMAKE_BINARY_DIR}/raylib)
else()
    find_package(raylib REQUIRED)
endif()

# Add source files
set(SOURCES
    src/main.cpp
)

# Create executable
add_executable(${PROJECT_NAME} ${SOURCES})

# Link with raylib
target_link_libraries(${PROJECT_NAME} PRIVATE raylib)

# Set compiler flags
if(MSVC)
    target_compile_options(${PROJECT_NAME} PRIVATE /W4)
    # Hide console window in Release builds
    set_target_properties(${PROJECT_NAME} PROPERTIES
        LINK_FLAGS_RELEASE "/SUBSYSTEM:WINDOWS /ENTRY:mainCRTStartup"
    )
elseif(MINGW)
    target_compile_options(${PROJECT_NAME} PRIVATE -Wall -Wextra)
    target_link_options(${PROJECT_NAME} PRIVATE -static -static-libgcc -static-libstdc++)
    # Hide console window in Release builds
    set_target_properties(${PROJECT_NAME} PROPERTIES
        LINK_FLAGS_RELEASE "-mwindows"
    )
    message(STATUS "Building statically linked executable")
else()
    target_compile_options(${PROJECT_NAME} PRIVATE -Wall -Wextra)
endif()

# Copy assets next to the executable and package a distributable zip.
# The staging directory lives under package/ so it cannot collide with the
# executable itself (which has no .exe suffix on Linux).
set(PACKAGE_STAGE_DIR "${CMAKE_BINARY_DIR}/package")
file(MAKE_DIRECTORY "${PACKAGE_STAGE_DIR}")
add_custom_command(TARGET ${PROJECT_NAME} POST_BUILD
    COMMAND ${CMAKE_COMMAND} -E copy_directory
        "${CMAKE_CURRENT_SOURCE_DIR}/data" "${CMAKE_BINARY_DIR}/data"
    COMMAND ${CMAKE_COMMAND} -E remove_directory "${PACKAGE_STAGE_DIR}/${PROJECT_NAME}"
    COMMAND ${CMAKE_COMMAND} -E make_directory "${PACKAGE_STAGE_DIR}/${PROJECT_NAME}"
    COMMAND ${CMAKE_COMMAND} -E copy
        "$<TARGET_FILE:${PROJECT_NAME}>" "${PACKAGE_STAGE_DIR}/${PROJECT_NAME}/"
    COMMAND ${CMAKE_COMMAND} -E copy_directory
        "${CMAKE_BINARY_DIR}/data" "${PACKAGE_STAGE_DIR}/${PROJECT_NAME}/data"
    COMMAND ${CMAKE_COMMAND} -E remove "${CMAKE_BINARY_DIR}/${PROJECT_NAME}.zip"
    COMMAND ${CMAKE_COMMAND} -E tar "cfv" "${CMAKE_BINARY_DIR}/${PROJECT_NAME}.zip" --format=zip -- "${PROJECT_NAME}"
    COMMAND ${CMAKE_COMMAND} -E remove_directory "${PACKAGE_STAGE_DIR}/${PROJECT_NAME}"
    WORKING_DIRECTORY "${PACKAGE_STAGE_DIR}"
    COMMENT "Creating ${PROJECT_NAME}.zip"
)

# Install targets
install(TARGETS ${PROJECT_NAME}
    RUNTIME DESTINATION bin
    LIBRARY DESTINATION lib
    ARCHIVE DESTINATION lib
)

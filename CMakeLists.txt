cmake_minimum_required(VERSION 4.3)
set(CMAKE_COMPILE_WARNING_LEVEL 4)
set(CMAKE_CXX_STANDARD 20)

project(birdemon)

include(FetchContent)

if(EMSCRIPTEN)

    message(STATUS "Fetching raylib for Emscripten...")

    FetchContent_Declare(
        raylib
        URL "https://github.com/raysan5/raylib/archive/refs/heads/master.zip"
    )

    set(BUILD_EXAMPLES OFF CACHE BOOL "" FORCE)

    FetchContent_MakeAvailable(raylib)

endif()

if(NOT EMSCRIPTEN)

    find_package(ixwebsocket QUIET)

    if(NOT ixwebsocket_FOUND)
        message(STATUS "Local ixwebsocket not found. Fetching from GitHub...")

        FetchContent_Declare(
            ixwebsocket
            GIT_REPOSITORY https://github.com/machinezone/IXWebSocket.git
            GIT_TAG master
            GIT_SHALLOW TRUE
        )

        set(USE_TLS OFF CACHE BOOL "" FORCE)
        set(IXWEBSOCKET_INSTALL OFF CACHE BOOL "" FORCE)

        FetchContent_MakeAvailable(ixwebsocket)

    endif()

endif()

if(EMSCRIPTEN)

    add_executable(
        birdemon 
        src/client/client.cpp
    )

    set(CMAKE_EXECUTABLE_SUFFIX ".html")
    set(SHELL_FILE "${raylib_SOURCE_DIR}/src/minshell.html")

    target_link_options(${PROJECT_NAME} PRIVATE
        "-lwebsocket.js"  
        "--shell-file"
        "${SHELL_FILE}"
    )

    target_link_libraries(${PROJECT_NAME} PRIVATE raylib)

endif()

if(NOT EMSCRIPTEN)

    add_executable(
        server 
        src/server/server.cpp
    )

    target_link_libraries(server PRIVATE ixwebsocket)

endif()

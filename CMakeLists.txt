cmake_minimum_required(VERSION 3.20)
project(crafty CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# Use NEW behavior for archive timestamps (avoids warnings)
if(POLICY CMP0135)
    cmake_policy(SET CMP0135 NEW)
endif()

include(FetchContent)

# Fetch nlohmann::json
FetchContent_Declare(
        json
        URL https://github.com/nlohmann/json/releases/download/v3.11.3/json.tar.xz
        DOWNLOAD_EXTRACT_TIMESTAMP TRUE
)
FetchContent_MakeAvailable(json)

# Fetch SFML
FetchContent_Declare(
        SFML
        GIT_REPOSITORY https://github.com/SFML/SFML.git
        GIT_TAG 2.6.1
)
FetchContent_MakeAvailable(SFML)

# Your library
add_subdirectory(craftlib)

# Executable sources
file(GLOB SRC_FILES src/*.cpp)
add_executable(crafty ${SRC_FILES})

target_include_directories(crafty PRIVATE src)

# Link your executable to your library (and JSON if needed)
target_link_libraries(crafty
        PRIVATE
        craftlib
        nlohmann_json::nlohmann_json
)

# ---- Assets (optional) ----
set(ASSETS_SRC "${CMAKE_SOURCE_DIR}/assets")
set(ASSETS_DST "$<TARGET_FILE_DIR:crafty>/assets")

if(EXISTS "${ASSETS_SRC}")
    add_custom_command(TARGET crafty POST_BUILD
            COMMAND ${CMAKE_COMMAND} -E make_directory "${ASSETS_DST}"
            COMMAND ${CMAKE_COMMAND} -E copy_directory "${ASSETS_SRC}" "${ASSETS_DST}"
    )
else()
    message(STATUS "No assets directory found at ${ASSETS_SRC}; skipping copy.")
endif()

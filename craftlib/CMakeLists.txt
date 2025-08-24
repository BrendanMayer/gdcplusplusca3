
add_library(craftlib
        src/Grid.cpp

)


target_include_directories(craftlib
        PUBLIC
        ${CMAKE_CURRENT_SOURCE_DIR}/include
)


target_link_libraries(craftlib
        PUBLIC
        sfml-system
        sfml-window
        sfml-graphics
        sfml-audio
        PRIVATE
        nlohmann_json::nlohmann_json
)

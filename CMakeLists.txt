cmake_minimum_required(VERSION 3.20)
project(checkers C)

set(CMAKE_C_STANDARD 11)
set(CMAKE_C_STANDARD_REQUIRED ON)
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

find_package(SDL3 REQUIRED CONFIG)

# The game: feuille2.c has the main program.
add_executable(checkers
    src/feuille2.c      # main + game screen
    src/feuille1.c      # start menu
    src/feuille3.c      # end of the game
    src/board.c         # rules
    src/ai.c            # computer player
    src/ui.c            # colours, buttons, text
    src/scores.c        # scores saved in scores.txt
    src/historique.c    # list of moves
)
target_link_libraries(checkers PRIVATE SDL3::SDL3)

# The menu on its own, for testing feuille1 without the game.
add_executable(menu_demo src/menu_demo.c src/feuille1.c src/ui.c src/scores.c src/board.c)
target_link_libraries(menu_demo PRIVATE SDL3::SDL3)

# Copy the pictures (assets/) next to the .exe after each build.
add_custom_command(TARGET checkers POST_BUILD
    COMMAND ${CMAKE_COMMAND} -E copy_directory
            ${CMAKE_SOURCE_DIR}/assets $<TARGET_FILE_DIR:checkers>/assets)

if(CMAKE_C_COMPILER_ID MATCHES "GNU|Clang")
    target_compile_options(checkers PRIVATE -Wall -Wextra)
    target_compile_options(menu_demo PRIVATE -Wall -Wextra)
endif()

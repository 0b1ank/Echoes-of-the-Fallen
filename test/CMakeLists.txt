cmake_minimum_required(VERSION 3.20)
set(CMAKE_RUNTIME_OUTPUT_DIRECTORY "${PROJECT_BINARY_DIR}/bin")
set(CMAKE_ARCHIVE_OUTPUT_DIRECTORY "${PROJECT_BINARY_DIR}/lib")
add_subdirectory(googletest)

add_executable(runAllTests
    attributeTest.cpp
    battleSystemTest.cpp
    characterTest.cpp
    elementTest.cpp
    enemyFactoryTest.cpp
    enemyTest.cpp
    gameManagerTest.cpp
    playerClassTest.cpp
    ../src/AsciiArt.cpp
    ../src/PixelArt.cpp
    ../src/Attribute.cpp
    ../src/BattleSystem.cpp
    ../src/Character.cpp
    ../src/Element.cpp
    ../src/Enemy.cpp
    ../src/EnemyFactory.cpp
    ../src/GameManager.cpp
    ../src/Input.cpp
    ../src/PlayerClass.cpp
    ../src/PlayerCreation.cpp
    ../src/RewardSystem.cpp
    ../src/subclass/Knight.cpp
    ../src/subclass/Sorcerer.cpp
    ../src/subclass/Ranger.cpp
)

target_include_directories(runAllTests PUBLIC ../header)

target_link_libraries(runAllTests gmock gtest gtest_main)


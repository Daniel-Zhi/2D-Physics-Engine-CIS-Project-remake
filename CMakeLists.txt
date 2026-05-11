set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

cmake_minimum_required(VERSION 3.15)
project(PhysicsEngine)

add_library(recipe_lib STATIC
    #src/Collision.cpp
    src/Mat2.cpp
    src/MyShape.cpp
    src/Rigid_Body.cpp
    src/Vec2.cpp
    #src/World.cpp
    src/Entity.cpp
)
target_include_directories(recipe_lib PUBLIC include)
target_link_libraries(recipe_lib PUBLIC sfml-graphics sfml-window sfml-system)

include(FetchContent)
set(SFML_BUILD_EXAMPLES OFF CACHE BOOL "" FORCE)
set(SFML_BUILD_DOC OFF CACHE BOOL "" FORCE)
FetchContent_Declare(
    SFML
    GIT_REPOSITORY https://github.com/SFML/SFML.git
    GIT_TAG 2.6.1
)
FetchContent_MakeAvailable(SFML)

add_executable(PhysicsApp src/main.cpp)
target_link_libraries(PhysicsApp recipe_lib)

#test for Vec2
add_executable(test_Vec2 tests/test_Vec2.cpp)
target_link_libraries(test_Vec2 recipe_lib)

#test for Mat2
add_executable(test_Mat2 tests/test_Mat2.cpp)
target_link_libraries(test_Mat2 recipe_lib)

enable_testing()
add_test(NAME test_Vec2 COMMAND test_Vec2)
add_test(NAME test_Mat2 COMMAND test_Mat2)
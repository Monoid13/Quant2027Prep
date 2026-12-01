# Hold'em Lab poker engine: table, hand evaluator, equity, bots, coach, drills and course content.
# Pure C++17 with no UI dependency; the Qt front end lives in app/.
file(GLOB_RECURSE HOLDEM_CORE_SOURCES CONFIGURE_DEPENDS
    ${CMAKE_CURRENT_SOURCE_DIR}/src/*.cpp
    ${CMAKE_CURRENT_SOURCE_DIR}/src/*.hpp)
add_library(holdem_core STATIC ${HOLDEM_CORE_SOURCES})
target_include_directories(holdem_core PUBLIC ${CMAKE_CURRENT_SOURCE_DIR}/src)
target_compile_features(holdem_core PUBLIC cxx_std_17)
target_compile_definitions(holdem_core PRIVATE HOLDEMLAB_VERSION="${PROJECT_VERSION}")
set_target_properties(holdem_core PROPERTIES POSITION_INDEPENDENT_CODE ON)
if(MSVC)
    target_compile_options(holdem_core PRIVATE /W3 /utf-8)
    target_compile_definitions(holdem_core PRIVATE _CRT_SECURE_NO_WARNINGS NOMINMAX)
else()
    target_compile_options(holdem_core PRIVATE -Wall -Wextra -Wno-unused-parameter)
endif()

if(QUANTPREP_BUILD_TESTS AND NOT ANDROID AND NOT IOS)
    add_executable(holdem_tests tests/tests.cpp)
    target_link_libraries(holdem_tests PRIVATE holdem_core)
    add_test(NAME holdem_tests COMMAND holdem_tests)
endif()

add_library(quantcore STATIC
    include/quantcore/random.hpp
    include/quantcore/rational.hpp
    include/quantcore/arithmetic.hpp
    include/quantcore/eighty_in_eight.hpp
    include/quantcore/sequences.hpp
    include/quantcore/market_making.hpp
    include/quantcore/kelly.hpp
    src/rational.cpp
    src/arithmetic.cpp
    src/eighty_in_eight.cpp
    src/sequences.cpp
    src/market_making.cpp
    src/kelly.cpp
)

target_include_directories(quantcore PUBLIC ${CMAKE_CURRENT_SOURCE_DIR}/include)
target_compile_features(quantcore PUBLIC cxx_std_17)
set_target_properties(quantcore PROPERTIES POSITION_INDEPENDENT_CODE ON)

if(MSVC)
    target_compile_options(quantcore PRIVATE /W4 /utf-8)
else()
    target_compile_options(quantcore PRIVATE -Wall -Wextra -Wpedantic)
endif()

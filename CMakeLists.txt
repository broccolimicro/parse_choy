# This module is included by the Bok root build.
set(sources
    parse_bok/attribute.cpp
    parse_bok/datatype.cpp
    parse_bok/expression.cpp
    parse_bok/function.cpp
    parse_bok/function_decl.cpp
    parse_bok/include.cpp
    parse_bok/include_list.cpp
    parse_bok/modfile.cpp
    parse_bok/prototype.cpp
    parse_bok/require.cpp
    parse_bok/signature.cpp
    parse_bok/source.cpp
    parse_bok/type_signature.cpp
)
add_library(bok_parse_bok STATIC ${sources})
target_include_directories(bok_parse_bok PUBLIC "${CMAKE_CURRENT_SOURCE_DIR}")
target_link_libraries(bok_parse_bok PUBLIC bok_parse_expression bok_parse bok_common)

if(BUILD_TESTING)
    set(test_sources)
    if(test_sources)
        add_executable(bok_parse_bok_test ${test_sources})
        target_include_directories(bok_parse_bok_test PRIVATE "${CMAKE_CURRENT_SOURCE_DIR}/tests")
        target_link_libraries(bok_parse_bok_test PRIVATE bok_parse_bok bok_parse_expression bok_parse bok_common GTest::gtest_main)
        add_test(NAME parse_bok COMMAND bok_parse_bok_test)
    endif()
endif()

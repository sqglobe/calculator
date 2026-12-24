find_package(GTest REQUIRED)

add_executable( parser-test 
                parser.test.cpp
                parser-errors.test.cpp )

target_link_libraries(parser-test 
                      calculation
                      GTest::gtest_main)

gtest_discover_tests(parser-test)
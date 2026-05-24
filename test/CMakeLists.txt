file(GLOB test_sources "*.cpp")

add_executable(test_${library} ${test_sources})
target_link_libraries(test_${library} ${library} gtest_main gtest pthread)
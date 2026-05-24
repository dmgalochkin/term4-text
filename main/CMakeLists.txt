file(GLOB sources "*.cpp")

add_executable(${application} ${sources})
target_link_libraries(${application} ${library})
cmake_minimum_required(VERSION 3.16)
project(iconv_downstream_test C)

find_package(iconv CONFIG REQUIRED)

add_executable(test_iconv main.c)
target_link_libraries(test_iconv PRIVATE Iconv::Iconv)

enable_testing()
add_test(NAME test_iconv COMMAND test_iconv)

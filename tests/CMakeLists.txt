include(FetchContent)
FetchContent_Declare(
  googletest
  GIT_REPOSITORY https://github.com/google/googletest.git
  GIT_TAG v1.17.0
)

FetchContent_MakeAvailable(googletest)
enable_testing()

add_executable(
  tinycache_tests
  tinycache_tests.cpp
)


target_link_libraries(
  tinycache_tests
  PRIVATE
  GTest::gtest_main
  tinycache
)

add_test(commands_gtest tinycache_tests)
#add_test(NAME CommandsFixture.OSCommand COMMAND tinycache_tests --gtest_filter=CommandsFixture.OSCommand)

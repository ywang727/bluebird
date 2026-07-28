# Get the git commit hash
find_package(Git)
if(GIT_FOUND)
  execute_process(
    COMMAND ${GIT_EXECUTABLE} rev-parse --short HEAD
    WORKING_DIRECTORY ${CMAKE_CURRENT_SOURCE_DIR}
    OUTPUT_VARIABLE GIT_COMMIT_HASH
    OUTPUT_STRIP_TRAILING_WHITESPACE
    ERROR_QUIET
  )
else()
  set(GIT_COMMIT_HASH "unknown")
endif()

# Zephyr automatically parses the VERSION file and populates APP_VERSION_STRING
if(NOT APP_VERSION_STRING)
  set(APP_VERSION_STRING "0.0.0")
endif()

# Generate app_version.h in the binary directory
file(WRITE ${CMAKE_BINARY_DIR}/app_version.h
  "#ifndef APP_VERSION_H\n"
  "#define APP_VERSION_H\n\n"
  "#define APP_VERSION_STR \"${APP_VERSION_STRING}\"\n"
  "#define GIT_COMMIT_HASH \"${GIT_COMMIT_HASH}\"\n\n"
  "#endif\n"
)

# Add binary directory to include path
target_include_directories(app PRIVATE ${CMAKE_BINARY_DIR})

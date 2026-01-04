cmake_minimum_required(VERSION 3.20)

project(c-shell VERSION 0.1.0 LANGUAGES C)

set(CMAKE_C_STANDARD 23)
set(CMAKE_C_STANDARD_REQUIRED ON)
set(CMAKE_C_EXTENSIONS ON)

include(GNUInstallDirs)

option(SHELL_WARNINGS_AS_ERRORS "Treat warnings as errors" OFF)
option(SHELL_ENABLE_ASAN "Enable AddressSanitizer" OFF)
option(SHELL_ENABLE_UBSAN "Enable UndefinedBehaviorSanitizer" OFF)

add_library(shell_options INTERFACE)

if (CMAKE_C_COMPILER_ID MATCHES "Clang|GNU")
	target_compile_options(shell_options INTERFACE -Wall -Wextra -Wpedantic)
	if (SHELL_WARNINGS_AS_ERRORS)
		target_compile_options(shell_options INTERFACE -Werror)
	endif()

	if (SHELL_ENABLE_ASAN)
		target_compile_options(shell_options INTERFACE -fsanitize=address -fno-omit-frame-pointer)
		target_link_options(shell_options INTERFACE -fsanitize=address)
	endif()
	if (SHELL_ENABLE_UBSAN)
		target_compile_options(shell_options INTERFACE -fsanitize=undefined -fno-omit-frame-pointer)
		target_link_options(shell_options INTERFACE -fsanitize=undefined)
	endif()
endif()

file(GLOB_RECURSE SHELL_SOURCES CONFIGURE_DEPENDS src/*.c)
list(FILTER SHELL_SOURCES EXCLUDE REGEX "(/|\\\\)main\\.c$")

add_library(shell_lib STATIC ${SHELL_SOURCES})
target_include_directories(shell_lib PUBLIC ${CMAKE_CURRENT_SOURCE_DIR}/include)
target_link_libraries(shell_lib PRIVATE shell_options)

add_executable(c_shell src/main.c)
set_target_properties(c_shell PROPERTIES OUTPUT_NAME "c-shell")
target_link_libraries(c_shell PRIVATE shell_lib shell_options)

install(TARGETS c_shell
	RUNTIME DESTINATION ${CMAKE_INSTALL_BINDIR}
)

include(CTest)

add_executable(shell_tests tests/shell_tests.c)
target_link_libraries(shell_tests PRIVATE shell_lib shell_options)

add_test(NAME shell_tests COMMAND shell_tests)


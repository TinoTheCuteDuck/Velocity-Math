cmake_minimum_required(VERSION 4.4.5)

project(
		VelocityMath
		VERSION 0.1
		LANGUAGES CXX
)


# ----------------------------
# C++ configuration
# ----------------------------


set(CMAKE_CXX_STANDARD 26)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

# MSVC runtime
if(MSVC)
	set(CMAKE_MSVC_RUNTIME_LIBRARY
			"MultiThreaded$<$<CONFIG:Debug>:Debug>"
	)
endif()


# ----------------------------
# Build options
# ----------------------------


option(
		PRODUCTION_BUILD
		"Build production version"
		ON
)

option(
		VELOCITY_MATH_BUILD_TESTS
		"Build VelocityMathTests"
		OFF
)

option(
		VELOCITY_MATH_BUILD_BENCHMARKS
		"Build VelocityMathBenchmarks"
		OFF
)


# ----------------------------
# Sources
# ----------------------------


file(
		GLOB_RECURSE HEADERS CONFIGURE_DEPENDS
		"${CMAKE_CURRENT_SOURCE_DIR}/src/*.hpp"
)

add_library(VelocityMath INTERFACE)

target_sources(
		VelocityMath
		INTERFACE
		FILE_SET HEADERS
		BASE_DIRS "${CMAKE_CURRENT_SOURCE_DIR}/src"
		FILES ${HEADERS}
)

add_library(
		math ALIAS VelocityMath
)

target_include_directories(
		VelocityMath
		INTERFACE
		"${CMAKE_CURRENT_SOURCE_DIR}/src"
)


# ----------------------------
# Tests
# ----------------------------


if(VELOCITY_MATH_BUILD_TESTS)

	add_executable(
			VelocityMathManualTests
			tests/main/main.cpp
	)

	target_link_libraries(
			VelocityMathManualTests
			PRIVATE
			VelocityMath
	)

	file(GLOB_RECURSE TEST_SOURCES
			CONFIGURE_DEPENDS
			"${CMAKE_CURRENT_SOURCE_DIR}/tests/unit/*.cpp"
	)

	include(FetchContent)
	FetchContent_Declare(
			googletest
			URL https://github.com/google/googletest/archive/03597a01ee50ed33e9dfd640b249b4be3799d395.zip
	)

	FetchContent_MakeAvailable(googletest)

	add_executable(
			VelocityMathTests
			${TEST_SOURCES}
	)

	target_link_libraries(
			VelocityMathTests
			PRIVATE
			VelocityMath
			GTest::gtest_main
	)

	include(CTest)
	enable_testing()

	include(GoogleTest)
	gtest_discover_tests(VelocityMathTests)

endif()


# ----------------------------
# Benchmarks
# ----------------------------


if(VELOCITY_MATH_BUILD_BENCHMARKS)

	file(GLOB_RECURSE BENCHMARK_SOURCES
			CONFIGURE_DEPENDS
			"${CMAKE_CURRENT_SOURCE_DIR}/tests/benchmarks/*.cpp"
	)

	set(BENCHMARK_ENABLE_TESTING OFF CACHE BOOL "" FORCE)
	set(BENCHMARK_ENABLE_GTEST_TESTS OFF CACHE BOOL "" FORCE)
	set(BENCHMARK_ENABLE_INSTALL OFF CACHE BOOL "" FORCE)

	include(FetchContent)
	FetchContent_Declare(
			googlebenchmark
			URL https://github.com/google/benchmark/archive/refs/tags/v1.9.5.zip
	)

	FetchContent_MakeAvailable(googlebenchmark)

	add_executable(
			VelocityMathBenchmarks
			${BENCHMARK_SOURCES}
	)

	target_link_libraries(
			VelocityMathBenchmarks
			PRIVATE
			VelocityMath
			benchmark::benchmark_main
	)

endif()


# ----------------------------
# Defines
# ----------------------------


target_compile_definitions(
		VelocityMath
		INTERFACE
		_CRT_SECURE_NO_WARNINGS
)

if(PRODUCTION_BUILD)

	target_compile_definitions(
			VelocityMath
			INTERFACE
			PRODUCTION_BUILD=1
			DEVELOPMENT_BUILD=0
	)

else()

	target_compile_definitions(
			VelocityMath
			INTERFACE
			PRODUCTION_BUILD=0
			DEVELOPMENT_BUILD=1
	)

endif()


# ----------------------------
# Compiler warnings
# ----------------------------


if(MSVC)

	target_compile_options(
			VelocityMath
			INTERFACE
			/W4
	)

else()

	target_compile_options(
			VelocityMath
			INTERFACE
			-Wall
			-Wextra
			-Wpedantic
	)

endif()


# ----------------------------
# Optimizations
# ----------------------------


if(PRODUCTION_BUILD)

	include(CheckIPOSupported)

	check_ipo_supported(
			RESULT ipo_supported
	)

	if(ipo_supported)
		set_target_properties(
				VelocityMath
				PROPERTIES
				INTERPROCEDURAL_OPTIMIZATION TRUE
		)
	endif()

endif()
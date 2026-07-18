cmake_minimum_required(VERSION 3.15)
project(Task_2_4_Passgen C)

set(CMAKE_C_STANDARD 11)
set(CMAKE_C_STANDARD_REQUIRED ON)

# Настройки для MSVC
if(MSVC)
    add_compile_options(/wd5045)
    set(CMAKE_MSVC_RUNTIME_LIBRARY "MultiThreadedDLL")
endif()

list(APPEND CMAKE_MODULE_PATH "${CMAKE_CURRENT_SOURCE_DIR}/cmake")
include(MyFunctions) # Убедитесь, что MyFunctions.cmake существует в папке cmake/

option(BUILD_SHARED_LIBS "Build libraries as shared" OFF)
option(BUILD_TESTING "Build testing suite" ON)

if(BUILD_TESTING)
    enable_testing()
endif()

# Подключаем библиотеку и приложение
add_subdirectory(lib)
add_subdirectory(app)

if(BUILD_TESTING)
    add_custom_target(test_all
        COMMAND ${CMAKE_CTEST_COMMAND} -C $<CONFIG> --output-on-failure
        COMMENT "Running ALL tests..."
    )
endif()
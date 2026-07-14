get_all_sources("${CMAKE_CURRENT_SOURCE_DIR}/src" APP_SOURCES)
add_executable(my_program ${APP_SOURCES})

target_link_libraries(my_program PRIVATE app_lib)

# Тесты программы
if(BUILD_TESTING)
	add_subdirectory(tests)

	# Позитивные тесты
	add_test(NAME Test_DefaultArgs COMMAND app_main)
	add_test(NAME Test_MinMax COMMAND app_main -minl 5 -maxl 10)

endif()

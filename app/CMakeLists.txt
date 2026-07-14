get_all_sources("${CMAKE_CURRENT_SOURCE_DIR}/src" APP_SOURCES)
add_executable(my_program ${APP_SOURCES})

target_link_libraries(my_program PRIVATE app_lib)

# Тесты программы
if(BUILD_TESTING)
	add_subdirectory(tests)

	# Позитивные тесты
	add_test(NAME Test_DefaultArgs COMMAND app_main)
	add_test(NAME Test_MinMax COMMAND app_main -minl 5 -maxl 10)

	add_test(NAME Test_DelimiterColon COMMAND app_main -minl:5 -maxl:10)
	add_test(NAME Test_DelimiterEqual COMMAND app_main -minl=5 -maxl=10)
	add_test(NAME Test_Count COMMAND app_main -c 5)

	add_test(NAME Test_BadLength COMMAND app_main -minl 20 -maxl 10)
	set_tests_properties(Test_BadLength PROPERTIES WILL_FAIL TRUE)

	add_test(NAME Test_ConflictAlpha COMMAND app_main -a abc -C aD)
	set_tests_properties(Test_ConflictAlpha PROPERTIES WILL_FAIL TRUE)

	add_test(NAME Test_CustomDelim COMMAND app_main -d ! -minl!10)
	add_test(NAME Test_Probabilities COMMAND app_main -C:aD -p 0.8 0.2)

endif()

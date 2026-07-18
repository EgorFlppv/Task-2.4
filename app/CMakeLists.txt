get_all_sources("${CMAKE_CURRENT_SOURCE_DIR}/src" APP_SOURCES)
add_executable(app_main ${APP_SOURCES})

target_link_libraries(app_main PRIVATE app_lib)

if(BUILD_TESTING)
	add_subdirectory(tests)
    	

	# Запуск без аргументов. Должен сгенерировать 1 пароль длиной 8 из стандартного алфавита
    	add_test(NAME Test_2.4_Default COMMAND $<TARGET_FILE:app_main>)

	# Парсер правильно обрабатывает диапазон длин
    	add_test(NAME Test_2.4_MinMaxLengths COMMAND $<TARGET_FILE:app_main> -minl 6 -maxl 15) 

	# Флаг -n задаёт фиксированную длину
    	add_test(NAME Test_2.4_Count COMMAND $<TARGET_FILE:app_main> -n 5)

	# Кастомный разделитель :. Флаг -n перезаписывает -minl/-maxl
    	add_test(NAME Test_2.4_DelimColon COMMAND $<TARGET_FILE:app_main> -d: -minl:10 -maxl:14 -n:3)

	# Кастомный разделитель =
    	add_test(NAME Test_2.4_DelimEqual COMMAND $<TARGET_FILE:app_main> -d= -minl=5 -maxl=9) 

	# Парсинг весов через запятую
    	add_test(NAME Test_2.4_Weights COMMAND $<TARGET_FILE:app_main> -p 0.1,0.2,0.4,0.3)

	# Комбинация разделителя, длин и весов
    	add_test(NAME Test_2.4_MixedArgs COMMAND $<TARGET_FILE:app_main> -d= -minl=8 -maxl=12 -p 0.5,0.5) 

    	# Негативные тесты
	# min_len > max_len
    	add_test(NAME Test_2.4_BadLengths COMMAND $<TARGET_FILE:app_main> -minl 15 -maxl 10)
    	set_tests_properties(Test_2.4_BadLengths PROPERTIES WILL_FAIL TRUE)
    
	# Пустое значение у -n
    	add_test(NAME Test_2.4_EmptyCount COMMAND $<TARGET_FILE:app_main> -n) 
    	set_tests_properties(Test_2.4_EmptyCount PROPERTIES WILL_FAIL TRUE)
    
	# Пустой разделитель у -d
    	add_test(NAME Test_2.4_InvalidDelim COMMAND $<TARGET_FILE:app_main> -d) 
    	set_tests_properties(Test_2.4_InvalidDelim PROPERTIES WILL_FAIL TRUE)
endif()
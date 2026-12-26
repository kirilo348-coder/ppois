execute_process(
    COMMAND ${CMAKE_COMMAND} -E make_directory ${REPORT_DIRECTORY}
)

execute_process(
    COMMAND ${GCOVR_EXECUTABLE}
        --root ${SOURCE_ROOT}
        --object-directory ${OBJECT_DIRECTORY}
        --exclude tests
        --exclude-noncode
        --fail-under-line 90
        --txt
        --html-details ${REPORT_DIRECTORY}/coverage.html
    OUTPUT_VARIABLE coverage_output
    RESULT_VARIABLE coverage_result
)

message("${coverage_output}")

if(NOT coverage_result EQUAL 0)
    message(FATAL_ERROR "Проверка покрытия не пройдена")
endif()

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
        --print-summary
        --html-details ${REPORT_DIRECTORY}/coverage.html
    OUTPUT_VARIABLE coverage_output
    RESULT_VARIABLE coverage_result
)

string(REPLACE "\r\n" "\n" coverage_output "${coverage_output}")
string(REPLACE "\n" ";" coverage_lines "${coverage_output}")

foreach(line IN LISTS coverage_lines)
    if(line MATCHES "^lines:|^functions:")
        message(STATUS "${line}")
    endif()
endforeach()

if(NOT coverage_result EQUAL 0)
    message(FATAL_ERROR "Проверка покрытия не пройдена")
endif()

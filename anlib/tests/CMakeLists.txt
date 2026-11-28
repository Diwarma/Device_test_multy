project(tests)

set(HEADER_FILES
	api_tests.h
	test1.h
)

set(SOURCE_FILES
	api_tests.cpp
	test1.cpp
	tests.cpp
)

add_executable (tests ${SOURCE_FILES} ${HEADER_FILES})
target_link_libraries(tests anlib)

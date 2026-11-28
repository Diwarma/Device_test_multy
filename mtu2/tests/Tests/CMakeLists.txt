cmake_minimum_required(VERSION 3.5)

set(PROJECT Tests)
project (${PROJECT})

 
include_directories (${Ratatosk_Path}anlib/include)
#include_directories(${MTU_Qt_PATH})
include_directories(${CMAKE_CURRENT_SOURCE_DIR}/../..)

 
set (HEADERS 
                     ../../includer.h
                     ../../TaskSerialize.h
                     stdafx.h
                     targetver.h
	)
 
set (SOURCES 
                   ../../ExCh.cpp
                   ../../includer.cpp
                   ../../Log.cpp
                   ../../N2Phelper.cpp
                   ../../TaskSerialize.cpp
                   stdafx.cpp
                   Tests.cpp
	)
 
 
#set(CMAKE_INCLUDE_CURRENT_DIR ON)

find_package(Qt5 5.3.2 CONFIG REQUIRED Core Widgets XmlPatterns Xml PrintSupport)
include_directories(${Qt5Widgets_INCLUDE_DIRS})
message(STATUS "QT_LIBRARIES = ${QT_LIBRARIES}")

if (MSVC)
	add_definitions (/W3)
elseif (CMAKE_COMPILER_IS_GNUCXX)
	add_definitions (-Wall -pedantic)
else ()
	message ("Unknown compiler")
endif ()
 
source_group ("Header Files" FILES ${HEADERS})
source_group ("Source Files" FILES ${SOURCES})
 
add_executable (${PROJECT}  ${HEADERS} ${SOURCES}  )

target_link_libraries (${PROJECT} Qt5::Widgets Qt5::Xml Qt5::XmlPatterns Qt5::PrintSupport)
target_link_libraries(Tests ${Ratatosk_Path}build/anlib/libanlib.a)
find_library(FTD2XX_LIB NAMES ftd2xx)
if(FTD2XX_LIB)
    target_link_libraries(Tests ${FTD2XX_LIB})
endif()
find_package(Threads REQUIRED)
target_link_libraries(Tests Threads::Threads)

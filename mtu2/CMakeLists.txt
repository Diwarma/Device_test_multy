cmake_minimum_required(VERSION 3.5)


set(PROJECT MULTY)
project (${PROJECT})

set (Ratatosk_Path /home/diana/Work/HS_dev/anlib/)
if(CMAKE_BUILD_TYPE MATCHES Release)
	set (CURRENT_CONFIGURATION Release)
else()
	set (CURRENT_CONFIGURATION Debug)
endif()

include_directories (${Ratatosk_Path}anlib/include)
include_directories(${CMAKE_CURRENT_SOURCE_DIR})
include_directories(${CMAKE_CURRENT_SOURCE_DIR}/custom)
include_directories(${CMAKE_CURRENT_BINARY_DIR})
include_directories(${CMAKE_CURRENT_BINARY_DIR}/custom)
include_directories(/usr/include)


set (HEADERS 
                   Assistive.h
                   BaseOfThread.h
                   ce.hpp
                   custom/dataset.h
                   custom/datawordswidget.h
				   custom/ConfigUIBCWidget.h
				   custom/ConfigUIRTWidget.h
                   dialbuffrt.h
                   dialinitune.h
                   dialmessages.h
                   dialog.h
                   dialparamscircle.h
                   dialprogrammsetup.h
                   dialselectdevice.h
                   dialtestram.h
                   dialtransmtsetup.h
                   helpout.h
                   ExCh.h
                   includer.h
                   initialization.h
                   inspector.h
                   Log.h
                   Mode.h
                   Mode_BC.h
                   Mode_Idle.h
                   Mode_MM.h
                   Mode_RT.h
                   Mode_WM.h
                   multy.h
                   mylighter.h
                   mydockwidget.h
                   N2Phelper.h
                   paramsmessage.h
                   ramtestincluder.h
                   RamTests.h
                   ramtestthread.h
                   Rounding.h
                   setupdialog.h
                   TaskSerialize.h
                   Testing.h
                   Transmitter.h
                   viewer.h
				   dumpandfill.h
				   paramscfgregs.h
				   Config.h
				   ConfigRT.h
				   ConfigBC.h
				   ConfigBM.h
				   ConfigUI.h
				   ConfigUIRT.h
				   ConfigUIBC.h
				   ConfigUIBM.h
	)
 
set (SOURCES 
                   Assistive.cpp
                   BaseOfThread.cpp
                   custom/dataset.cpp
                   custom/datawordswidget.cpp
				   custom/ConfigUIBCWidget.cpp
				   custom/ConfigUIRTWidget.cpp
                   dialbuffrt.cpp
                   dialinitune.cpp
                   dialmessages.cpp
                   dialog.cpp
                   dialparamscircle.cpp
                   dialprogrammsetup.cpp
                   dialselectdevice.cpp
                   dialtestram.cpp
                   dialtransmtsetup.cpp
                   helpout.cpp
                   ExCh.cpp
                   includer.cpp
                   initialization.cpp
                   inspector.cpp
                   Log.cpp
                   main.cpp
                   Mode.cpp
                   Mode_BC.cpp
                   Mode_Idle.cpp
                   Mode_MM.cpp
                   Mode_RT.cpp
                   Mode_WM.cpp
                   multy.cpp
                   mylighter.cpp
                   N2Phelper.cpp
                   paramsmessage.cpp
                   RamTests.cpp
                   ramtestthread.cpp
                   Rounding.cpp
                   setupdialog.cpp
                   TaskSerialize.cpp
                   Testing.cpp
                   Transmitter.cpp
                   viewer.cpp
				   dumpandfill.cpp
				   paramscfgregs.cpp
				   Config.cpp
				   ConfigRT.cpp
				   ConfigBC.cpp
				   ConfigBM.cpp
				   ConfigUI.cpp
				   ConfigUIRT.cpp
				   ConfigUIBC.cpp
				   ConfigUIBM.cpp
	)
 
 set (FORMS 	
                   custom/dataset.ui
                   custom/ConfigUIBCWidget.ui
                   custom/ConfigUIRTWidget.ui
                   custom/datawordswidget.ui
                   dialbuffrt.ui
                   DialIniTune.ui
                   dialmessages.ui
                   dialog.ui
                   dialparamscircle.ui
                   dialprogrammsetup.ui
                   dialselectdevice.ui
                   dialtestram.ui
                   dialtransmtsetup.ui
                   helpout.ui
                   initialization.ui
                   inspector.ui
                   multy.ui
                   paramsmessage.ui
                   setupdialog.ui
                   viewer.ui
				   dumpandfill.ui
				   paramscfgregs.ui
				   ConfigUI.ui
	)
 
set (RESOURCES 
			mtu_1.qrc
			)


find_package(Qt5 5.3.2 CONFIG REQUIRED Core Widgets XmlPatterns Xml PrintSupport)
 include_directories(
    ${Qt5Widgets_INCLUDE_DIRS}
    ${Qt5Core_INCLUDE_DIRS}
    ${Qt5Xml_INCLUDE_DIRS}
    ${Qt5XmlPatterns_INCLUDE_DIRS}
    ${Qt5PrintSupport_INCLUDE_DIRS}
)
qt5_add_resources (QRC_SOURCES ${RESOURCES})
qt5_wrap_cpp (MOC_SOURCES ${HEADERS})
qt5_wrap_ui (UI_HEADERS ${FORMS})

 
if (MSVC)
	add_definitions (/W3)
elseif (CMAKE_COMPILER_IS_GNUCXX)
	add_definitions (-Wall -pedantic)
else ()
	message ("Unknown compiler")
endif ()
 
source_group ("Form Files" FILES ${FORMS})
source_group ("Header Files" FILES ${HEADERS})
source_group ("Source Files" FILES ${SOURCES})
source_group ("Generated Files" FILES ${MOC_SOURCES})
source_group ("Generated Headers" FILES ${UI_HEADERS})
source_group ("Resource Files" FILES ${QRC_SOURCES})
source_group ("Resources" FILES ${RESOURCES})
 
add_executable (${PROJECT} ${HEADERS} ${UI_HEADERS} ${SOURCES} ${MOC_SOURCES} ${QRC_SOURCES} )
set_property(DIRECTORY ${CMAKE_CURRENT_SOURCE_DIR} PROPERTY VS_STARTUP_PROJECT ${PROJECT})
set(CMAKE_DEFAULT_STARTUP_PROJECT ${PROJECT})

# Следующие две строки для удаления консоли при запуске графики
if(MSVC)
    set(CMAKE_EXE_LINKER_FLAGS "${CMAKE_EXE_LINKER_FLAGS} /ENTRY:mainCRTStartup")
    set(CMAKE_EXE_LINKER_FLAGS "${CMAKE_EXE_LINKER_FLAGS} /SUBSYSTEM:WINDOWS")
endif()

target_link_libraries (${PROJECT} Qt5::Widgets Qt5::Xml Qt5::XmlPatterns Qt5::PrintSupport)
target_link_libraries (${PROJECT} ${Ratatosk_Path}build/anlib/libanlib.a)

find_library(FTD2XX_LIB NAMES ftd2xx PATHS /usr/local/lib /usr/lib)
if(FTD2XX_LIB)
    target_link_libraries(${PROJECT} ${FTD2XX_LIB})
else()
    message(FATAL_ERROR "libftd2xx не найден. Установите его в /usr/local/lib и выполните sudo ldconfig")
endif()

# для многопоточности (BaseOfThread, ramtestthread и т.п.)
find_package(Threads REQUIRED)
target_link_libraries(${PROJECT} Threads::Threads)

add_subdirectory(tests/Tests)

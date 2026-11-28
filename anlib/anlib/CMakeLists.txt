project(anlib)

set(HEADER_FILES
	include/anlib.h
	include/types.h
	include/errors.h
	include/Device.h
	include/DeviceManager.h
	UsbMessage.h
	usb_bus.h
	usb_proto.h
	ftd2xx_wrapper.h
	access_platform.h
)

set(SOURCE_FILES
	anlib.cpp
	Device.cpp
	DeviceManager.cpp
	UsbMessage.cpp
	usb_bus.c
	errors.c
	ftd2xx_wrapper.c
)

add_library (anlib STATIC ${SOURCE_FILES} ${HEADER_FILES})
target_include_directories(anlib
    PUBLIC
        ${CMAKE_CURRENT_SOURCE_DIR}/include
    PRIVATE
        ${CMAKE_CURRENT_SOURCE_DIR}
        /usr/local/include
)


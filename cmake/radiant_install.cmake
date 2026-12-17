
#
# install rules
#

if(UNIX)
	configure_file(${PROJECT_SOURCE_DIR}/cmake/desktop.in ${PROJECT_BINARY_DIR}/${PROJECT_NAME}.desktop @ONLY)
	install(FILES ${PROJECT_BINARY_DIR}/${PROJECT_NAME}.desktop DESTINATION "share/applications")
endif()

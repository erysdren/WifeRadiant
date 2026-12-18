
#
# install rules
#

include(GNUInstallDirs)

string(TOLOWER ${PROJECT_NAME} PROJECT_NAME_LOWER)

if(UNIX)
	configure_file(${PROJECT_SOURCE_DIR}/cmake/desktop.in ${PROJECT_BINARY_DIR}/${PROJECT_NAME}.desktop @ONLY)
	install(FILES ${PROJECT_BINARY_DIR}/${PROJECT_NAME}.desktop DESTINATION "${CMAKE_INSTALL_DATADIR}/applications")
	install(FILES ${PROJECT_SOURCE_DIR}/cmake/logo256.png DESTINATION "${CMAKE_INSTALL_DATADIR}/icons/hicolor/256x256/apps" RENAME "${PROJECT_NAME_LOWER}.png")
	install(FILES ${PROJECT_SOURCE_DIR}/cmake/logo512.png DESTINATION "${CMAKE_INSTALL_DATADIR}/icons/hicolor/512x512/apps" RENAME "${PROJECT_NAME_LOWER}.png")
endif()

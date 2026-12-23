cmake_minimum_required(VERSION 3.20)
project(matrix LANGUAGES C CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

find_package(PkgConfig REQUIRED)
pkg_check_modules(GTK4 REQUIRED gtk4)
pkg_check_modules(LIBRSVG REQUIRED IMPORTED_TARGET librsvg-2.0)
pkg_check_modules(CAIRO_SVG REQUIRED IMPORTED_TARGET cairo-svg)
find_package(yaml-cpp REQUIRED)

set(SOURCES
	src/cli/cli.cpp
	src/config/config.cpp
	src/core/app.cpp
	src/core/game.cpp
	src/core/game_matrix.cpp
	src/main.cpp
	src/ui/ui.cpp
	src/ui/window.cpp
)

set(EXTRA_INCLUDES "")
set(EXTRA_LIBS "")

include(GNUInstallDirs)

add_executable(${PROJECT_NAME} ${SOURCES})

target_include_directories(${PROJECT_NAME} PRIVATE
	${CMAKE_CURRENT_SOURCE_DIR}/src
	${CMAKE_CURRENT_BINARY_DIR}
	${GTK4_INCLUDE_DIRS}
	${EXTRA_INCLUDES}
)

target_link_libraries(${PROJECT_NAME} PRIVATE
	${GTK4_LIBRARIES}
	PkgConfig::LIBRSVG
	PkgConfig::CAIRO_SVG
	${EXTRA_LIBS}
	yaml-cpp::yaml-cpp
)

set(CONFIG_SRC "${CMAKE_CURRENT_SOURCE_DIR}/config/matrix.yaml")
set(CONFIG_DST "${CMAKE_CURRENT_BINARY_DIR}/matrix.yaml")

add_custom_command(
	OUTPUT ${CONFIG_DST}
	COMMAND ${CMAKE_COMMAND} -E copy_if_different ${CONFIG_SRC} ${CONFIG_DST}
	DEPENDS ${CONFIG_SRC}
	COMMENT "Copying updated matrix.yaml to build directory"
)
target_sources(${PROJECT_NAME} PRIVATE ${CONFIG_DST})

install(TARGETS ${PROJECT_NAME} DESTINATION ${CMAKE_INSTALL_BINDIR})
install(FILES ${CONFIG_SRC} DESTINATION ${CMAKE_INSTALL_SYSCONFDIR}/matrix)
install(FILES ${CMAKE_CURRENT_SOURCE_DIR}/assets/org.assador.matrix.desktop DESTINATION ${CMAKE_INSTALL_DATADIR}/applications)
install(FILES ${CMAKE_CURRENT_SOURCE_DIR}/assets/matrix.svg DESTINATION ${CMAKE_INSTALL_DATADIR}/icons/hicolor/scalable/apps)


# stb

radiant_add_library(stb
	SOURCES
		${PROJECT_SOURCE_DIR}/libs/stb_image.c
	INCLUDE_DIRECTORIES
		${stb_SOURCE_DIR}
)

# commandlib

radiant_add_library(commandlib
	SOURCES
		${PROJECT_SOURCE_DIR}/libs/commandlib.cpp
	INCLUDE_DIRECTORIES
		${PROJECT_SOURCE_DIR}/include
		${PROJECT_SOURCE_DIR}/libs
	DEPENDENCIES
		Qt6::Core
		Qt6::Gui
		Qt6::Widgets
		Qt6::Svg
		Qt6::OpenGL
		Qt6::OpenGLWidgets
)

# mathlib

radiant_add_library(mathlib
	SOURCES
		${PROJECT_SOURCE_DIR}/libs/mathlib/bbox.c
		${PROJECT_SOURCE_DIR}/libs/mathlib/line.c
		${PROJECT_SOURCE_DIR}/libs/mathlib/m4x4.c
		${PROJECT_SOURCE_DIR}/libs/mathlib/mathlib.c
		${PROJECT_SOURCE_DIR}/libs/mathlib/ray.c
	INCLUDE_DIRECTORIES
		${PROJECT_SOURCE_DIR}/include
		${PROJECT_SOURCE_DIR}/libs
)

# gtkutil

radiant_add_library(gtkutil
	SOURCES
		${PROJECT_SOURCE_DIR}/libs/gtkutil/accelerator.cpp
		${PROJECT_SOURCE_DIR}/libs/gtkutil/clipboard.cpp
		${PROJECT_SOURCE_DIR}/libs/gtkutil/dialog.cpp
		${PROJECT_SOURCE_DIR}/libs/gtkutil/entry.cpp
		${PROJECT_SOURCE_DIR}/libs/gtkutil/filechooser.cpp
		${PROJECT_SOURCE_DIR}/libs/gtkutil/glfont.cpp
		${PROJECT_SOURCE_DIR}/libs/gtkutil/glwidget.cpp
		${PROJECT_SOURCE_DIR}/libs/gtkutil/guisettings.cpp
		${PROJECT_SOURCE_DIR}/libs/gtkutil/idledraw.cpp
		${PROJECT_SOURCE_DIR}/libs/gtkutil/image.cpp
		${PROJECT_SOURCE_DIR}/libs/gtkutil/menu.cpp
		${PROJECT_SOURCE_DIR}/libs/gtkutil/messagebox.cpp
		${PROJECT_SOURCE_DIR}/libs/gtkutil/nonmodal.cpp
		${PROJECT_SOURCE_DIR}/libs/gtkutil/toolbar.cpp
		${PROJECT_SOURCE_DIR}/libs/gtkutil/widget.cpp
		${PROJECT_SOURCE_DIR}/libs/gtkutil/xorrectangle.cpp
	INCLUDE_DIRECTORIES
		${PROJECT_SOURCE_DIR}/include
		${PROJECT_SOURCE_DIR}/libs
	DEPENDENCIES
		Qt6::Core
		Qt6::Gui
		Qt6::Widgets
		Qt6::Svg
		Qt6::OpenGL
		Qt6::OpenGLWidgets
)

# l_net

radiant_add_library(l_net
	SOURCES
		${PROJECT_SOURCE_DIR}/libs/l_net/l_net.c
		${PROJECT_SOURCE_DIR}/libs/l_net/l_net_wins.c
	INCLUDE_DIRECTORIES
		${PROJECT_SOURCE_DIR}/libs/l_net
		${PROJECT_SOURCE_DIR}/libs
)

# xmllib

radiant_add_library(xmllib
	SOURCES
		${PROJECT_SOURCE_DIR}/libs/xml/ixml.cpp
		${PROJECT_SOURCE_DIR}/libs/xml/xmlelement.cpp
		${PROJECT_SOURCE_DIR}/libs/xml/xmlparser.cpp
		${PROJECT_SOURCE_DIR}/libs/xml/xmltextags.cpp
		${PROJECT_SOURCE_DIR}/libs/xml/xmlwriter.cpp
	INCLUDE_DIRECTORIES
		${PROJECT_SOURCE_DIR}/include
		${PROJECT_SOURCE_DIR}/libs
	DEPENDENCIES
		LibXml2::LibXml2
)

# quickhull

radiant_add_library(quickhull
	SOURCES
		${PROJECT_SOURCE_DIR}/libs/quickhull/QuickHull.cpp
)

# filematch

radiant_add_library(filematch
	SOURCES
		${PROJECT_SOURCE_DIR}/libs/filematch/filematch.c
	INCLUDE_DIRECTORIES
		${PROJECT_SOURCE_DIR}/libs/filematch
)

# ddslib

radiant_add_library(ddslib
	SOURCES
		${PROJECT_SOURCE_DIR}/libs/ddslib/ddslib.c
	INCLUDE_DIRECTORIES
		${PROJECT_SOURCE_DIR}/libs/ddslib
)

# etclib

radiant_add_library(etclib
	SOURCES
		${PROJECT_SOURCE_DIR}/libs/etclib/etclib.c
	INCLUDE_DIRECTORIES
		${PROJECT_SOURCE_DIR}/libs/etclib
		${PROJECT_SOURCE_DIR}/libs
)

# crnlib

radiant_add_library(crnlib
	SOURCES
		${PROJECT_SOURCE_DIR}/libs/crnlib/crnlib.cpp
	INCLUDE_DIRECTORIES
		${PROJECT_SOURCE_DIR}/libs/crnlib
	DEPENDENCIES
		wiferadiant-library-ddslib
)

# webplib

radiant_add_library(webplib
	SOURCES
		${PROJECT_SOURCE_DIR}/libs/webplib/webplib.cpp
	INCLUDE_DIRECTORIES
		${PROJECT_SOURCE_DIR}/libs/webplib
)

# picomodel

radiant_add_library(picomodel
	SOURCES
		${PROJECT_SOURCE_DIR}/libs/picomodel/lwo/clip.c
		${PROJECT_SOURCE_DIR}/libs/picomodel/lwo/envelope.c
		${PROJECT_SOURCE_DIR}/libs/picomodel/lwo/list.c
		${PROJECT_SOURCE_DIR}/libs/picomodel/lwo/lwio.c
		${PROJECT_SOURCE_DIR}/libs/picomodel/lwo/lwo2.c
		${PROJECT_SOURCE_DIR}/libs/picomodel/lwo/lwob.c
		${PROJECT_SOURCE_DIR}/libs/picomodel/lwo/pntspols.c
		${PROJECT_SOURCE_DIR}/libs/picomodel/lwo/surface.c
		${PROJECT_SOURCE_DIR}/libs/picomodel/lwo/vecmath.c
		${PROJECT_SOURCE_DIR}/libs/picomodel/lwo/vmap.c
		${PROJECT_SOURCE_DIR}/libs/picomodel/cgltf/cgltf.c
		${PROJECT_SOURCE_DIR}/libs/picomodel/picointernal.c
		${PROJECT_SOURCE_DIR}/libs/picomodel/picomodel.c
		${PROJECT_SOURCE_DIR}/libs/picomodel/picomodules.c
		${PROJECT_SOURCE_DIR}/libs/picomodel/pm_3ds.c
		${PROJECT_SOURCE_DIR}/libs/picomodel/pm_ase.c
		${PROJECT_SOURCE_DIR}/libs/picomodel/pm_fm.c
		${PROJECT_SOURCE_DIR}/libs/picomodel/pm_gltf.c
		${PROJECT_SOURCE_DIR}/libs/picomodel/pm_lwo.c
		${PROJECT_SOURCE_DIR}/libs/picomodel/pm_md2.c
		${PROJECT_SOURCE_DIR}/libs/picomodel/pm_md3.c
		${PROJECT_SOURCE_DIR}/libs/picomodel/pm_mdc.c
		${PROJECT_SOURCE_DIR}/libs/picomodel/pm_ms3d.c
		${PROJECT_SOURCE_DIR}/libs/picomodel/pm_obj.c
		${PROJECT_SOURCE_DIR}/libs/picomodel/pm_terrain.c
	INCLUDE_DIRECTORIES
		${PROJECT_SOURCE_DIR}/libs/
)

# gamepacklib

add_library(gamepacklib STATIC ${PROJECT_SOURCE_DIR}/libs/gamepacklib/gamepacklib.cpp)
target_include_directories(gamepacklib PUBLIC ${PROJECT_SOURCE_DIR}/libs/gamepacklib)
target_link_libraries(gamepacklib PRIVATE pugixml::pugixml)
radiant_add_common(gamepacklib)

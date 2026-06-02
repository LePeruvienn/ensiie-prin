# CMakeLists.txt pour la liaison des librairie nécessaire à la compilation

# Ajout des libarie présente en locale
add_subdirectory(glad)
add_subdirectory(nuklear)
add_subdirectory(stb)
add_subdirectory(incbin)

# Recherche des paquets nécessaire à la compilation du projet
set(OpenGL_GL_PREFERENCE GLVND)
find_package(OpenGL REQUIRED)

find_package(glfw3 CONFIG QUIET)

if(NOT glfw3_FOUND)

	if(NOT EXISTS "${CMAKE_SOURCE_DIR}/libs/GLFW/CMakeLists.txt")
		message(FATAL_ERROR "GLFW submodule missing, run : git submodule update --init --recursive")
	endif()

	add_subdirectory(GLFW)
endif()

# Création d'une interface regroupant toute les dépendance du projets
add_library(deps INTERFACE)

# Ajout des dépendance du projet à la libarie
target_link_libraries(deps INTERFACE
	glad
	nuklear
	glfw
	OpenGL::GL
	stb_image
	incbin
)

# Liaison de la librairie math (Pas obligatoire pour les système l'incluant déjà par défaut)
find_library(MATH_LIBRARY m)

if(MATH_LIBRARY)
	target_link_libraries(deps INTERFACE ${MATH_LIBRARY})
endif()

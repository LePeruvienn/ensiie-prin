cmake_minimum_required(VERSION 3.10)
project(prin_groupe_1)

# Nom de l'executable
set(EXECUTABLE_NAME prin_groupe_1 )

# Passage du standart C99 en C11
set(CMAKE_C_STANDARD 11)
# Pour que les extension d'autocomplétion fonctionne pour nvim / vscode
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

# Tout les binaire sont mis dans le dossier bin/
set(CMAKE_RUNTIME_OUTPUT_DIRECTORY ${CMAKE_CURRENT_SOURCE_DIR}/bin)
set(CMAKE_RUNTIME_OUTPUT_DIRECTORY_DEBUG ${CMAKE_CURRENT_SOURCE_DIR}/bin)
set(CMAKE_RUNTIME_OUTPUT_DIRECTORY_RELEASE ${CMAKE_CURRENT_SOURCE_DIR}/bin)

# IMPORTANT !! A mettre à jour à chaque fois qu'on rajoute un fichier .c au programme
add_executable(${EXECUTABLE_NAME}

	# source déjà présente avant le lot_h
	src/camera.c
	src/distribution.c
	src/environment.c
	src/interface.c
	src/main.c
	src/particule.c
	src/source.c
	src/vector.c

	# Lot H
	src/renderer.c
	src/shader.c
	src/mesh.c
	src/geometry.c
	src/batcher.c
	src/texture.c
	src/vertex_layout.c
	src/gui.c
	src/matrix.c
	src/window.c
	src/input.c
	src/asset.c
	src/read_file.c
)

# Pour asset.c on as besoin du dossier assets qui se trouve à la racine du projet
set_property(SOURCE src/asset.c PROPERTY
	COMPILE_FLAGS "-I${CMAKE_SOURCE_DIR}"
)

# Configuration des flags de compilation différentes sur Windows et Linux
if(MSVC)
	# Flag de warnings
	# target_compile_options(${EXECUTABLE_NAME} PRIVATE /W4 /WX)

	# INCBIN ne fonctionnement pas sur MSCV on active alors le chargement du assets au runtime
	target_compile_definitions(${EXECUTABLE_NAME} PRIVATE ASSET_ON_RUNTIME)
else()
	# Flag warnings
	target_compile_options(${EXECUTABLE_NAME} PRIVATE -Wall -Werror -Wextra)
endif()

# Ajout des headers nécessaire à la compilation
target_include_directories(${EXECUTABLE_NAME} PRIVATE ${CMAKE_SOURCE_DIR}/headers)

# Liason des libaries nécessaire à la compilation (Fichier CMake présent dans le dossier libs)
add_subdirectory(libs)

# Liaison des dépendances avec l'executable
target_link_libraries(${EXECUTABLE_NAME} PRIVATE deps)

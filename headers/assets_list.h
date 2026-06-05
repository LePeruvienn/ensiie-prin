/**
 * \file assets_list.h
 * \brief Fichier contenant la liste de toutes les assets utilisé
 *
 * \attention Ce fichier n'as pas pour but d'être inclut !!! Sauf dans \ref asset.h dans un cas spécial
 */


// This is only to make autocompletion work
#ifndef ASSET_BIN
	#define ASSET_BIN(name, path)
#endif
#ifndef ASSET_TXT
	#define ASSET_TXT(name, path)
#endif

// the Asset folder should be the same that in asset.h !!!
ASSET_TXT(shader_default_vert,    "assets/shader/vert/default.glsl")
ASSET_TXT(shader_default_frag,    "assets/shader/frag/default.glsl")
ASSET_TXT(shader_instancied_vert, "assets/shader/vert/instancied_v2.glsl")
ASSET_TXT(shader_lighting_frag,   "assets/shader/frag/lighting_v2.glsl")
ASSET_TXT(shader_skybox_vert,     "assets/shader/vert/skybox.glsl")
ASSET_TXT(shader_skybox_frag,     "assets/shader/frag/skybox.glsl")

ASSET_BIN(skybox_skyvoid_right, "assets/image/skybox/skyvoid/right.jpg")
ASSET_BIN(skybox_skyvoid_left, "assets/image/skybox/skyvoid/left.jpg")
ASSET_BIN(skybox_skyvoid_top, "assets/image/skybox/skyvoid/top.jpg")
ASSET_BIN(skybox_skyvoid_bottom, "assets/image/skybox/skyvoid/bottom.jpg")
ASSET_BIN(skybox_skyvoid_front, "assets/image/skybox/skyvoid/front.jpg")
ASSET_BIN(skybox_skyvoid_back, "assets/image/skybox/skyvoid/back.jpg")

ASSET_BIN(skybox_yokohama_posx, "assets/image/skybox/yokohama/posx.jpg")
ASSET_BIN(skybox_yokohama_negx, "assets/image/skybox/yokohama/negx.jpg")
ASSET_BIN(skybox_yokohama_posy, "assets/image/skybox/yokohama/posy.jpg")
ASSET_BIN(skybox_yokohama_negy, "assets/image/skybox/yokohama/negy.jpg")
ASSET_BIN(skybox_yokohama_posz, "assets/image/skybox/yokohama/posz.jpg")
ASSET_BIN(skybox_yokohama_negz, "assets/image/skybox/yokohama/negz.jpg")

ASSET_BIN(skybox_sanfransisco_posx, "assets/image/skybox/sanfransisco/posx.jpg")
ASSET_BIN(skybox_sanfransisco_negx, "assets/image/skybox/sanfransisco/negx.jpg")
ASSET_BIN(skybox_sanfransisco_posy, "assets/image/skybox/sanfransisco/posy.jpg")
ASSET_BIN(skybox_sanfransisco_negy, "assets/image/skybox/sanfransisco/negy.jpg")
ASSET_BIN(skybox_sanfransisco_posz, "assets/image/skybox/sanfransisco/posz.jpg")
ASSET_BIN(skybox_sanfransisco_negz, "assets/image/skybox/sanfransisco/negz.jpg")

ASSET_BIN(skybox_powerlines_posx, "assets/image/skybox/powerlines/posx.jpg")
ASSET_BIN(skybox_powerlines_negx, "assets/image/skybox/powerlines/negx.jpg")
ASSET_BIN(skybox_powerlines_posy, "assets/image/skybox/powerlines/posy.jpg")
ASSET_BIN(skybox_powerlines_negy, "assets/image/skybox/powerlines/negy.jpg")
ASSET_BIN(skybox_powerlines_posz, "assets/image/skybox/powerlines/posz.jpg")
ASSET_BIN(skybox_powerlines_negz, "assets/image/skybox/powerlines/negz.jpg")

ASSET_BIN(black_pixel_texture, "assets/image/texture/black_pixel.png")

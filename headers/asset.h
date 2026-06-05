#ifndef ASSET_H
#define ASSET_H

#include <stddef.h>

/**
 * \file asset.h
 * \brief Structure stockant les ressources utiliser par les programmes.
 *
 * Ce fichier est un gestionnaire d'assets, il permet de charger les ressources nécessaire
 * à l'exeuction du programme (shader, images ...).
 *
 * Mais au lieu d'uniquement pendant le lancement de l'application, le gestionnaire de resources gère aussi
 * celle qui sont directement stocké dans le binaire grâce à la librairie INCBIN qui permet d'inclure facilement
 * des données binaire ou textuelle dans ds fichier .c au moment de la compilation.
 *
 * Pour changer entre le chargement des données en mode 'run-time' et 'compile-time',
 * vous devez changer la valeur du define `ASSET_ON_RUNTIME`
 *
 * Néanmoins la listes des assets doit être définis dans le fichier \ref assets_list.h
 *
 * On peut alors charger des assets en donnant leurs nom, ou leurs chemin de fichier depuis le dossier assets,
 * définit dans le define `ASSETS_DIR`.
 */

/**
* \brief Le nom du dossier des ressource à la racine du projet
* \attention Doit être mit à jour ! Et doit être le même que dans \ref assets_list.h
*/
#define ASSETS_DIR "assets/"

/**
* \brief Permet de définir si les assses sont charger à l'execution ou à la compilation
* \attention cette valeur est définit sans valeur lors de la compilation sous Window avec MSVC
*/
#ifndef ASSET_ON_RUNTIME 
	#define ASSET_ON_RUNTIME 0
#endif

/**
* \brief Type représentatant une ressource du système
* \note n'as pas pas besoin d'être libérer de la mémoire
*/
typedef struct asset* asset;

/**
* \brief Représente le type d'asset, textuelle ou binaire
*/
typedef enum
{
	ASSET_TXT,
	ASSET_BIN

} asset_type;

/**
* \brief Structure représentant une ressource (asset)
*/
struct asset
{
	const char* name;
	const char* path;

	asset_type type;

	size_t size;
	const void* data;
};

/**
* \brief Charge l'asset via le nom en paramêtre.
*
* On peut donner le chemin vers le fichier, ça marche aussi
*
* \param name nom ou chemin de l'asset
* \return asset charger, peut valoir NULL si pas trouver
*/
asset load_asset(const char* name);

#endif // ASSET_H

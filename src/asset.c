#include "asset.h"
#include "logger.h"

#include <string.h>
#include <stdbool.h>

static void asset_print_mode()
{
	#if ASSET_ON_RUNTIME 
		LOG_INFO(" >> Asset mode = on run-time << ");
	#else
		LOG_INFO(" >> Asset mode = on compile-time << ");
	#endif
}

#if ASSET_ON_RUNTIME 

	#include "read_file.h"

	#define ASSET_BIN(name, path) { #name, path, ASSET_BIN, 0, NULL },
	#define ASSET_TXT(name, path) { #name, path, ASSET_TXT, 0, NULL },

	static struct asset assets[] =
	{
		#include "assets_list.h"
	};

	#undef ASSET_BIN
	#undef ASSET_TXT

	asset load_asset(const char* name)
	{
		static bool print_mode = true;

		if (print_mode)
		{
			asset_print_mode();
			print_mode = false;
		}

		for (unsigned int i = 0; i < sizeof(assets) / sizeof(assets[0]); ++i)
		{
			if (strcmp(assets[i].name, name) == 0 || strcmp(assets[i].path, name) == 0)
			{
				if (assets[i].data == NULL)
				{
					if (assets[i].type == ASSET_TXT)
					{
						assets[i].data = read_file_txt(assets[i].path);
					}
					else
					{
						assets[i].data = read_file_bin(assets[i].path, &assets[i].size);
					}
				}
				return &assets[i];
			}
		}

		LOG_ERROR("Failed to find asset : %s", name);
		return NULL;
	}

#else

#include "incbin.h"

#define ASSET_BIN(name, path) INCBIN(name, path);
#define ASSET_TXT(name, path) INCTXT(name, path);
#include "assets_list.h"

#undef ASSET_BIN
#undef ASSET_TXT

#define ASSET_BIN(name, path) { #name, path, ASSET_BIN, 0, g##name##Data },
#define ASSET_TXT(name, path) { #name, path, ASSET_TXT, 0, g##name##Data },

static struct asset assets[] = 
{
	#include "assets_list.h"
};

#undef ASSET_BIN
#undef ASSET_TXT

#define ASSET_BIN(name, path) assets[i++].size = g##name##Size;
#define ASSET_TXT(name, path) assets[i++].size = g##name##Size;

// Rempli les tailles au runtime
static void init_assets_size()
{
	unsigned int i = 0;
	#include "assets_list.h"
}

#undef ASSET_BIN
#undef ASSET_TXT

asset load_asset(const char* name)
{
	static bool is_initialized = false;

	if (is_initialized == false)
	{
		asset_print_mode();
		init_assets_size();
		is_initialized = true;
	}

	for (unsigned int i = 0; i < sizeof(assets) / sizeof(assets[0]); ++i)
	{
		if (strcmp(assets[i].name, name) == 0 || strcmp(assets[i].path, name) == 0)
		{
			return &assets[i];
		}
	}

	LOG_ERROR("Failed to find asset : %s", name);
	return NULL;
}

#endif

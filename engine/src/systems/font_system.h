/**
 * @file font_system.h
 * @author Travis Vroman (travis@kohiengine.com)
 * @brief The font system is responsible for managing fonts throughout the engine.
 * @version 1.0
 * @date 2022-09-19
 * 
 * @copyright Kohi Game Engine is Copyright (c) Travis Vroman 2021-2022
*/

#pragma once

#include "defines.h"

#include "renderer/renderer_types.inl"

typedef struct system_font_config
{
    char* name;
    u16 default_size;
    char* resource_name;
} system_font_config;

typedef struct bitmap_font_config
{
    char* name;
    u16 size;
    char* resource_name;
} bitmap_font_config;

typedef struct font_system_config
{
    u8 default_system_font_count;
    system_font_config* system_font_configs;
    u8 default_bitmap_font_count;
    bitmap_font_config* bitmap_font_configs;
    u8 max_system_font_count;
    u8 max_bitmap_font_count;
    b8 auto_release;
} font_system_config;

struct ui_text;

/**
 * @brief Initializes the font system.
 * Should be called twice; once to get the memory requirement (passing state = 0), and a second
 * time passing an allocated block of memory to actually initialize the system.
 * 
 * @param memory_requirement A pointer to hold the memory requirement as it is calculated.
 * @param state A block of memory to hold the state or, if gathering the memory requirement, 0.
 * @param config The configuration for this system.
 * @returns true on success; otherwise false.
*/
b8 font_system_initialize(u64* memory_requirement, void* state, font_system_config* config);

/**
 * @brief Shuts down the font system.
 * 
 * @param state The state block of memory.
*/
void font_system_shutdown(void* state);

/**
 * @brief Loads a system font using the provided configuration.
 * 
 * @param config The configuration to use to load a system font.
 * @returns true on success; otherwise false.
*/
b8 font_system_load_system_font(system_font_config* config);

/**
 * @brief Loads a bitmap font using the provided configuration.
 * 
 * @param config The configuration to use to load a bitmap font.
 * @returns true on success; otherwise false.
*/
b8 font_system_load_bitmap_font(bitmap_font_config* config);

/**
 * @brief Attempts to acquire a font of the given name and assign it to the given ui_text.
 * 
 * @param font_name The name of the font to acquire. Must be an already loaded font.
 * @param font_size The font size. Ignored for bitmap fonts.
 * @param text A pointer to the text object for which to acquire the font.
 * @returns true on success; otherwise false.
*/
b8 font_system_acquire(const char* font_name, u16 font_size, struct ui_text* text);

/**
 * @brief Releases references to the font held by the provided ui_text.
 * 
 * @param text A pointer to the text object to release the font from.
 * @returns true on success; otherwise false.
*/
b8 font_system_release(struct ui_text* text);

/**
 * @brief Determines if the provided texture atlas supports the characters in the provided array.
 * Does not work on bitmap fonts.
 * 
 * @param font The texture atlas.
 * @param text A character array to use to verify the texture atlas.
 * @returns true on success; otherwise false.
 */
b8 font_system_verify_atlas(font_data* font, const char* text);

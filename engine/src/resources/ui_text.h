/**
 * @file ui_text.h
 * @author Travis Vroman (travis@kohiengine.com)
 * @brief Provides an interface for loading and unloading meshes.
 * @version 1.0
 * @date 2022-09-19
 * 
 * @copyright Kohi Game Engine is Copyright (c) Travis Vroman 2021-2022
*/

#pragma once

#include "defines.h"

#include "math/math_types.h"
#include "renderer/renderer_types.inl"

struct font_data;

typedef enum ui_text_type
{
    UI_TEXT_TYPE_BITMAP,
    UI_TEXT_TYPE_SYSTEM
} ui_text_type;

typedef struct ui_text
{
    ui_text_type type;
    struct font_data* data;
    renderbuffer vertex_buffer;
    renderbuffer index_buffer;
    char* text;
    transform transform;
    u32 instance_id;
    u64 render_frame_number;
} ui_text;

/**
 * @brief Creates a UI text.
 * 
 * @param type The type of text, (i.e.) bitmap.
 * @param font_name The name of the font.
 * @param font_size The size of the font. Ignored for bitmap fonts.
 * @param text_content The text that will be rendered.
 * @param out_text A pointer to hold the created UI text.
 * @returns true on success; otherwise false.
 */
b8 ui_text_create(ui_text_type type, const char* font_name, u16 font_size, const char* text_content, ui_text* out_text);

/**
 * @brief Destroys the provided UI text.
 * 
 * @param text The UI text to destroy.
*/
void ui_text_destroy(ui_text* text);

/**
 * @brief Sets the position of the provided UI text.
 * 
 * @param u_text The UI text.
 * @param position The position of the UI text.
*/
void ui_text_set_position(ui_text* u_text, vec3 position);

/**
 * @brief Sets the text of the UI text.
 * 
 * @param u_text The UI text.
 * @param text The text to set.
*/
void ui_text_set_text(ui_text* u_text, const char* text);

/**
 * @brief Draws the provided UI text.
 * 
 * @param u_text The UI text to draw.
*/
void ui_text_draw(ui_text* u_text);

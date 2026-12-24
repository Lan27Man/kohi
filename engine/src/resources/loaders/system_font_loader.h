/**
 * @file system_font_loader.h
 * @author Travis Vroman (travis@kohiengine.com)
 * @brief The loader for system fonts.
 * @version 1.0
 * @date 2022-09-18
 * 
 * @copyright Kohi Game Engine is Copyright (c) Travis Vroman 2021-2022
*/

#pragma once

#include "systems/resource_system.h"

/**
 * @brief Creates and returns a system font resource loader.
 * 
 * @returns The newly create resource loader.
*/
resource_loader system_font_resource_loader_create();

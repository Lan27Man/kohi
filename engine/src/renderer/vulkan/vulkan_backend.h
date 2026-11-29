/**
 * @file vulkan_backend.h
 * @author Travis Vroman (travis@kohiengine.com)
 * @brief This file contains the Vulkan implementation of the renderer backend.
 * All Vulkan calls are made behind this facade to keep the rest of the engine
 * unaware about the inner workings of Vulkan.
 * @version 1.0
 * @date 2022-01-11
 * 
 * @copyright Kohi Game Engine is Copyright (c) Travis Vroman 2021-2022
*/

#pragma once

#include "renderer/renderer_backend.h"
#include "resources/resource_types.h"

struct shader;
struct shader_uniform;

/**
 * @brief Initializes the Vulkan backend.
 * 
 * @param backend A pointer to the generic backend interface.
 * @param config A pointer to the configuration to be used when initializing the backend.
 * @param out_window_render_target_count A pointer to hold how many render targets are needed for renderpasses targeting the window.
 * @returns true if initialized successfully; otherwise false.
*/
b8 vulkan_renderer_initialize(renderer_backend* backend, const renderer_backend_config* config, u8* out_window_render_target_count);

/**
 * @brief Shuts the Vulkan renderer backend down.
 * 
 * @param backend A pointer to the generic backend interface.
*/
void vulkan_renderer_shutdown(renderer_backend* backend);

/**
 * @brief Handles window resizes.
 * 
 * @param backend A pointer to the generic backend interface.
 * @param width The new window width.
 * @param height The new window height.
*/
void vulkan_renderer_on_resized(renderer_backend* backend, u16 width, u16 height);

/**
 * @brief Performs setup routines required at the start of a frame.
 * @note A false result does not necessarily indicate failure. It can also specify that
 * the backend is simply not in a state capable of drawing a frame at the moment, and
 * that it should be attempted again on the next loop. End frame does not need to (and
 * should not) be called if this is the case.
 * 
 * @param backend A pointer to the generic backend interface.
 * @param delta_time The time in seconds since the last frame.
 * @returns true if successful; otherwise false.
*/
b8 vulkan_renderer_begin_frame(renderer_backend* backend, f32 delta_time);

/**
 * @brief Performs routines required to draw a frame, such as presentation. Should only be called
 * after a successful return of begin_frame.
 * 
 * @param backend A pointer to the generic backend interface.
 * @param delta_time The time in seconds since the last frame.
 * @returns true on success; otherwise false.
*/
b8 vulkan_renderer_end_frame(renderer_backend* backend, f32 delta_time);

/**
 * @brief Begins a renderpass with the given id.
 * 
 * @param pass A pointer to the renderpass to begin.
 * @param target A pointer to the render target to be used.
 * @returns true on success; otherwise false.
*/
b8 vulkan_renderer_renderpass_begin(renderpass* pass, render_target* target);

/**
 * @brief Ends a renderpass with the given id.
 * 
 * @param pass A pointer to the renderpass to end.
 * @returns true on success; otherwise false.
*/
b8 vulkan_renderer_renderpass_end(renderpass* pass);

/**
 * @brief Obtains a pointer to a renderpass using the provided name.
 * 
 * @param name The renderpass name.
 * @returns A pointer to a renderpass, if found; otherwise 0.
*/
renderpass* vulkan_renderer_renderpass_get(const char* name);

/**
 * @brief Draws the given geometry. Should only be called inside a renderpass, within a frame.
 * 
 * @param data A pointer to the render data of the geometry to be drawn.
*/
void vulkan_renderer_draw_geometry(geometry_render_data* data);

/**
 * @brief Creates a Vulkan-specific texture, acquiring internal resources as needed.
 * 
 * @param pixels The raw image data used for the texture.
 * @param texture A pointer to the texture to hold the resources.
*/
void vulkan_renderer_texture_create(const u8* pixels, texture* texture);

/**
 * @brief Destroys the given texture, releasing internal resources.
 * 
 * @param texture A pointer to the texture to be destroyed.
*/
void vulkan_renderer_texture_destroy(texture* texture);

/**
 * @brief Creates a new writeable texture with no data written to it.
 * 
 * @param texture A pointer to the texture to hold the resources.
*/
void vulkan_renderer_texture_create_writeable(texture* texture);

/**
 * @brief Resizes a texture. There is no check at this level to see if the
 * texture is writeable. Internal resources are destroyed and re-created at
 * the new resolution. Data is lost and would need to be reloaded.
 * 
 * @param texture A pointer to the texture to be resized.
 * @param new_width The new width in pixels.
 * @param new_height The new height in pixels.
*/
void vulkan_renderer_texture_resize(texture* texture, u32 new_width, u32 new_height);

/**
 * @brief Writes the given data to the provided texture.
 * NOTE: At this level, this can either be a writeable or non-writeable texture because
 * this also handles the initial texture load. The texture system itself should be
 * responsible for blocking write requests to non-writeable textures.
 * 
 * @param texture A pointer to the texture to be written to.
 * @param offset The offset in bytes from the beginning of the data to be written.
 * @param size The number of bytes to be written.
 * @param pixels The raw image data to be written.
*/
void vulkan_renderer_texture_write_data(texture* texture, u32 offset, u32 size, const u8* pixels);

/**
 * @brief Creates Vulkan-specific internal resources for the given geometry using
 * the data provided.
 * 
 * @param geometry A pointer to the geometry to be created.
 * @param vertex_size The size of a single vertex.
 * @param vertex_count The total number of vertices.
 * @param vertices An array of vertices.
 * @param index_size The size of an individual index.
 * @param index_count The total number of indices.
 * @param indices An array of indices.
 * @returns true on success; otherwise false.
*/
b8 vulkan_renderer_create_geometry(geometry* geometry, u32 vertex_size, u32 vertex_count, const void* vertices, u32 index_size, u32 index_count, const void* indices);

/**
 * @brief Destroys the given geometry, releasing internal resources.
 * 
 * @param geometry A pointer to the geometry to be destroyed.
*/
void vulkan_renderer_destroy_geometry(geometry* geometry);

/**
 * @brief Creates internal shader resources using the provided parameters.
 * 
 * @param shader A pointer to the shader.
 * @param config A constant pointer to the shader configuration.
 * @param pass A pointer to the renderpass to be associated with the shader.
 * @param stage_count The total number of stages.
 * @param stage_filenames An array of shader stage filenames to be loaded. Should align with stages array.
 * @param stages An array of shader_stages indicating what render stages (vertex, fragment, etc.) are used in this shader.
 * @returns true on success; otherwise false.
*/
b8 vulkan_renderer_shader_create(struct shader* shader, const shader_config* config, renderpass* pass, u8 stage_count, const char** stage_filenames, shader_stage* stages);

/**
 * @brief Destroys the given shader and releases any resources held by it.
 * 
 * @param shader A pointer to the shader to be destroyed.
*/
void vulkan_renderer_shader_destroy(struct shader* shader);

/**
 * @brief Initializes a configured shader. Will be automatically destroyed if this step fails.
 * Must be done after shader_create().
 * 
 * @param shader A pointer to the shader to be initialized.
 * @returns true on success; otherwise false.
*/
b8 vulkan_renderer_shader_initialize(struct shader* shader);

/**
 * @brief Uses the given shader, activating it for updates to attributes, uniforms and such,
 * and for use in draw calls.
 * 
 * @param shader A pointer to the shader to be used.
 * @returns true on success; otherwise false.
*/
b8 vulkan_renderer_shader_use(struct shader* shader);

/**
 * @brief Binds global resources for use and updating.
 * 
 * @param shader A pointer to the shader whose globals are to be bound.
 * @returns true on success; otherwise false.
*/
b8 vulkan_renderer_shader_bind_globals(struct shader* shader);

/**
 * @brief Binds instance resources for use and updating.
 * 
 * @param shader A pointer to the shader whose instance resources are to be bound.
 * @param instance_id The identifier of the instance to be bound.
 * @returns true on success; otherwise false.
*/
b8 vulkan_renderer_shader_bind_instance(struct shader* shader, u32 instance_id);

/**
 * @brief Applies global data to the uniform buffer.
 * 
 * @param shader A pointer to the shader to apply the global data for.
 * @returns true on success; otherwise false.
*/
b8 vulkan_renderer_shader_apply_globals(struct shader* shader);

/**
 * @brief Applies data for the currently bound instance.
 * 
 * @param shader A pointer to the shader to apply the instance data for.
 * @param needs_update Indicates if the shader uniforms need to be updated or just bound.
 * @returns true on success; otherwise false.
*/
b8 vulkan_renderer_shader_apply_instance(struct shader* shader, b8 needs_update);

/**
 * @brief Acquires internal instance-level resources and provides an instance id.
 * 
 * @param shader A pointer to the shader to acquire resources from.
 * @param texture_maps A pointer to the texture map to acquire resources from.
 * @param out_instance_id A pointer to hold the new instance identifier.
 * @returns true on success; otherwise false.
*/
b8 vulkan_renderer_shader_acquire_instance_resources(struct shader* shader, texture_map** texture_maps, u32* out_instance_id);

/**
 * @brief Releases internal instance-level resources for the given instance id.
 * 
 * @param shader A pointer to the shader to release resources from.
 * @param instance_id The instance identifier whose resources are to be released.
 * @returns true on success; otherwise false.
*/
b8 vulkan_renderer_shader_release_instance_resources(struct shader* shader, u32 instance_id);

/**
 * @brief Sets the uniform of the given shader to the provided value.
 * 
 * @param shader A pointer to the shader.
 * @param uniform A constant pointer to the uniform.
 * @param value A pointer to the value to be set.
 * @returns true on success; otherwise false.
*/
b8 vulkan_renderer_set_uniform(struct shader* shader, struct shader_uniform* uniform, const void* value);

/**
 * @brief Acquires resources using the provided texture map.
 * 
 * @param map A pointer to the texture map to acquire resources from.
 * @returns true on success; otherwise false.
*/
b8 vulkan_renderer_texture_map_acquire_resources(texture_map* map);

/**
 * @brief Releases resources using the provided texture map.
 * 
 * @param map The texture map whose resources are to be released.
*/
void vulkan_renderer_texture_map_release_resources(texture_map* map);

/**
 * @brief Creates a new renderpass.
 * 
 * @param out_renderpass A pointer to hold the newly-created renderpass.
 * @param depth The depth clear amount.
 * @param stencil The stencil clear value.
 * @param has_prev_pass Indicates if there is a previous renderpass.
 * @param has_next_pass Indicates if there is a next renderpass.
*/
void vulkan_renderer_renderpass_create(renderpass* out_renderpass, f32 depth, u32 stencil, b8 has_prev_pass, b8 has_next_pass);

/**
 * @brief Destroys the given renderpass.
 * 
 * @param pass A pointer to the renderpass to be destroyed.
*/
void vulkan_renderer_renderpass_destroy(renderpass* pass);

/**
 * @brief Creates a new render target using the provided data.
 * 
 * @param attachment_count The number of attachments (texture pointers).
 * @param attachments An array of attachments (texture pointers).
 * @param pass A pointer to the renderpass the render target is associated with.
 * @param width The width of the render target in pixels.
 * @param height The height of the render target in pixels.
 * @param out_target A pointer to hold the newly created render target.
*/
void vulkan_renderer_render_target_create(u8 attachment_count, texture** attachments, renderpass* pass, u32 width, u32 height, render_target* out_target);

/**
 * @brief Destroys the provided render target.
 * 
 * @param target A pointer to the render target to be destroyed.
 * @param free_internal_memory Indicates if internal memory should be freed.
*/
void vulkan_renderer_render_target_destroy(render_target* target, b8 free_internal_memory);

/**
 * @brief Attempts to get the window render target at the given index.
 * 
 * @param index The index of the attachment to get. Must be within the range of window render target count.
 * @returns A pointer to a texture attachment if successful; otherwise 0.
*/
texture* vulkan_renderer_window_attachment_get(u8 index);

/**
 * @brief Returns a pointer to the main depth texture target.
 * 
 * @returns A pointer to the main depth texture target.
*/
texture* vulkan_renderer_depth_attachment_get();

/**
 * @brief Returns the current window attachment index.
 * 
 * @returns The current window attachment index.
*/
u8 vulkan_renderer_window_attachment_index_get();

/**
 * @brief Determines if the Vulkan renderer is multithreaded.
 * 
 * @returns true if the Vulkan renderer is multithreaded; otherwise false.
*/
b8 vulkan_renderer_is_multithreaded();

/**
 * @brief Creates and assigns the renderer backend-specific buffer.
 * 
 * @param buffer A pointer to create the internal buffer for.
 * @returns true on success; otherwise false.
*/
b8 vulkan_buffer_create_internal(renderbuffer* buffer);

/**
 * @brief Destroys the given buffer.
 * 
 * @param buffer A pointer to the buffer to be destroyed.
*/
void vulkan_buffer_destroy_internal(renderbuffer* buffer);

/**
 * @brief Resizes the given buffer to new_total_size. new_total_size must be
 * greater than the current buffer size. Data from the old internal buffer is
 * copied over.
 * 
 * @param buffer A pointer to the buffer to be resized.
 * @param new_total_size The new size in bytes. Must be larger than the current size.
 * @returns true on success; otherwise false.
*/
b8 vulkan_buffer_resize(renderbuffer* buffer, u64 new_total_size);

/**
 * @brief Binds the given buffer at the provided offset.
 * 
 * @param buffer A pointer to the buffer to bind.
 * @param offset The offset in bytes from the beginning of the buffer.
 * @returns true on success; otherwise false.
*/
b8 vulkan_buffer_bind(renderbuffer* buffer, u64 offset);

/**
 * @brief Unbinds the given buffer.
 * 
 * @param buffer A pointer to the buffer to be unbound.
 * @returns true on success; otherwise false.
*/
b8 vulkan_buffer_unbind(renderbuffer* buffer);

/**
 * @brief Maps memory from the given buffer in the provided range to a block of memory and returns it.
 * This memory should be considered invalid once unmapped.
 * 
 * @param buffer A pointer to the buffer to map.
 * @param offset The number of bytes from the beginning of the buffer to map.
 * @param size The amount of memory in the buffer to map.
 * @returns A mapped block of memory. Freed and invalid once unmapped.
*/
void* vulkan_buffer_map_memory(renderbuffer* buffer, u64 offset, u64 size);

/**
 * @brief Unmaps memory from the given buffer in the provided range to a block of memory.
 * This memory should be considered invalid once unmapped.
 * 
 * @param buffer A pointer to the buffer to unmap.
 * @param offset The number of bytes from the beginning of the buffer to unmap.
 * @param size The amount of memory in the buffer to unmap.
*/
void vulkan_buffer_unmap_memory(renderbuffer* buffer, u64 offset, u64 size);

/**
 * @brief Flushes buffer memory at the given range. Should be done after a write.
 * 
 * @param buffer A pointer to the buffer to flush.
 * @param offset The number of bytes from the beginning of the buffer to flush.
 * @param size The amount of memory in the buffer to flush.
 * @returns true on success; otherwise false.
*/
b8 vulkan_buffer_flush(renderbuffer* buffer, u64 offset, u64 size);

/**
 * @brief Reads memory from the provided buffer at the given range to the output variable.
 * 
 * @param buffer A pointer to the buffer to read from.
 * @param offset The number of bytes from the beginning of the buffer to read.
 * @param size The amount of memory in the buffer to read.
 * @param out_memory A pointer to a block of memory to read to. Must be of appropriate size.
 * @returns true on success; otherwise false.
*/
b8 vulkan_buffer_read(renderbuffer* buffer, u64 offset, u64 size, void** out_memory);

/**
 * @brief Loads provided data into the specified range of the given buffer.
 * 
 * @param buffer A pointer to the buffer to load data into.
 * @param offset The offset in bytes from the beginning of the buffer.
 * @param size The size of the data in bytes to be loaded.
 * @param data The data to be loaded.
 * @returns true on success; otherwise false.
*/
b8 vulkan_buffer_load_range(renderbuffer* buffer, u64 offset, u64 size, const void* data);

/**
 * @brief Copies data in the specified range from the source to the destination buffer.
 * 
 * @param source A pointer to the source buffer to copy data from.
 * @param source_offset The offset in bytes from the beginning of the source buffer.
 * @param dest A pointer to the destination buffer to copy data to.
 * @param dest_offset The offset in bytes from the beginning of the destination buffer.
 * @param size The size of the data in bytes to be copied.
 * @returns true on success; otherwise false.
*/
b8 vulkan_buffer_copy_range(renderbuffer* source, u64 source_offset, renderbuffer* dest, u64 dest_offset, u64 size);

/**
 * @brief Attempts to draw the contents of the provided buffer at the given offset
 * and element count. Only meant for use with vertex and index buffers.
 * 
 * @param buffer A pointer to the buffer to be drawn.
 * @param offset The offset in bytes from the beginning of the buffer.
 * @param element_count The number of elements to be drawn.
 * @param bind_only Only binds the buffer, but does not call draw.
 * @returns true on success; otherwise false.
*/
b8 vulkan_buffer_draw(renderbuffer* buffer, u64 offset, u32 element_count, b8 bind_only);

/**************************************************************************/
/*  cacao_rd.cpp                                                          */
/**************************************************************************/
/*                         This file is part of:                          */
/*                         NORTHSTAR ENGINE                               */
/**************************************************************************/

#ifdef FFX_CACAO_ENABLE_VULKAN

#include "cacao_rd.h"

#include "core/os/memory.h"
#include "servers/rendering/renderer_rd/storage_rd/render_scene_buffers_rd.h"

using namespace RendererRD;

namespace {

struct CACAOCallbackData {
	FFX_CACAO_VkContext *context = nullptr;
	FFX_CACAO_Matrix4x4 projection = {};
};

void cacao_draw_callback(RenderingDeviceDriver *p_driver, RenderingDeviceDriver::CommandBufferID p_command_buffer, void *p_userdata) {
	CACAOCallbackData *data = static_cast<CACAOCallbackData *>(p_userdata);
	VkCommandBuffer command_buffer = (VkCommandBuffer)(uintptr_t)p_driver->command_buffer_get_native_handle(p_command_buffer);
	FFX_CACAO_Status status = FFX_CACAO_VkDraw(data->context, command_buffer, &data->projection, nullptr);
	if (status != FFX_CACAO_STATUS_OK) {
		ERR_PRINT(vformat("FidelityFX CACAO draw failed with status %d.", status));
	}
	memdelete(data);
}

} // namespace

void CACAOContextRD::_destroy_view(ViewContext &p_view) {
	if (p_view.context == nullptr) {
		return;
	}

	if (p_view.screen_resources_initialized) {
		FFX_CACAO_VkDestroyScreenSizeDependentResources(p_view.context);
		p_view.screen_resources_initialized = false;
	}
	FFX_CACAO_VkDestroyContext(p_view.context);
	memfree(p_view.context);
	p_view = ViewContext();
}

Error CACAOContextRD::_initialize_context(ViewContext &p_view) {
	if (p_view.context != nullptr) {
		return OK;
	}

	device = (VkDevice)RD::get_singleton()->get_driver_resource(RD::DRIVER_RESOURCE_LOGICAL_DEVICE);
	physical_device = (VkPhysicalDevice)RD::get_singleton()->get_driver_resource(RD::DRIVER_RESOURCE_PHYSICAL_DEVICE);
	if (device == VK_NULL_HANDLE || physical_device == VK_NULL_HANDLE) {
		ERR_PRINT("FidelityFX CACAO requires valid Vulkan device handles.");
		return ERR_UNAVAILABLE;
	}

	const size_t context_size = FFX_CACAO_VkGetContextSize();
	p_view.context = static_cast<FFX_CACAO_VkContext *>(memalloc(context_size));
	ERR_FAIL_NULL_V(p_view.context, ERR_OUT_OF_MEMORY);

	FFX_CACAO_VkCreateInfo create_info = {};
	create_info.device = device;
	create_info.physicalDevice = physical_device;
	FFX_CACAO_Status status = FFX_CACAO_VkInitContext(p_view.context, &create_info);
	if (status != FFX_CACAO_STATUS_OK) {
		memfree(p_view.context);
		p_view.context = nullptr;
		ERR_PRINT(vformat("FidelityFX CACAO context initialization failed with status %d.", status));
		return ERR_CANT_CREATE;
	}

	return OK;
}

Error CACAOContextRD::_initialize_screen_resources(ViewContext &p_view, uint32_t p_view_index, RID p_depth_texture, RID p_output_texture, const Size2i &p_size, bool p_use_downsampled_ssao) {
	const uint64_t depth_view = RD::get_singleton()->get_driver_resource(RD::DRIVER_RESOURCE_TEXTURE_VIEW, p_depth_texture);
	const uint64_t output_image = RD::get_singleton()->get_driver_resource(RD::DRIVER_RESOURCE_TEXTURE, p_output_texture);
	const uint64_t output_view = RD::get_singleton()->get_driver_resource(RD::DRIVER_RESOURCE_TEXTURE_VIEW, p_output_texture);
	if (depth_view == 0 || output_image == 0 || output_view == 0) {
		ERR_PRINT("FidelityFX CACAO could not get native handles for its depth or output textures.");
		return ERR_UNAVAILABLE;
	}

	if (p_view.screen_resources_initialized &&
			(p_view.depth_view != depth_view || p_view.output_image != output_image || p_view.output_view != output_view || p_view.size != p_size || p_view.use_downsampled_ssao != p_use_downsampled_ssao)) {
		FFX_CACAO_VkDestroyScreenSizeDependentResources(p_view.context);
		p_view.screen_resources_initialized = false;
	}

	if (!p_view.screen_resources_initialized) {
		FFX_CACAO_VkScreenSizeInfo screen_info = {};
		screen_info.width = p_size.x;
		screen_info.height = p_size.y;
		screen_info.depthView = (VkImageView)(uintptr_t)depth_view;
		screen_info.normalsView = VK_NULL_HANDLE;
		screen_info.output = (VkImage)(uintptr_t)output_image;
		screen_info.outputView = (VkImageView)(uintptr_t)output_view;
		screen_info.useDownsampledSsao = p_use_downsampled_ssao ? FFX_CACAO_TRUE : FFX_CACAO_FALSE;

		FFX_CACAO_Status status = FFX_CACAO_VkInitScreenSizeDependentResources(p_view.context, &screen_info);
		if (status != FFX_CACAO_STATUS_OK) {
			ERR_PRINT(vformat("FidelityFX CACAO screen resource initialization failed for view %d with status %d.", p_view_index, status));
			return ERR_CANT_CREATE;
		}

		p_view.depth_view = depth_view;
		p_view.output_image = output_image;
		p_view.output_view = output_view;
		p_view.size = p_size;
		p_view.use_downsampled_ssao = p_use_downsampled_ssao;
		p_view.screen_resources_initialized = true;
	}

	return OK;
}

void CACAOContextRD::configure(RenderSceneBuffersRD *p_render_buffers) {
	free_data();
	views.resize(p_render_buffers->get_view_count());
}

void CACAOContextRD::free_data() {
	for (ViewContext &view : views) {
		_destroy_view(view);
	}
	views.clear();
	device = VK_NULL_HANDLE;
	physical_device = VK_NULL_HANDLE;
}

bool CACAOContextRD::process(Ref<RenderSceneBuffersRD> p_render_buffers, uint32_t p_view, RID p_depth_texture, RID p_output_texture, bool p_use_downsampled_ssao, const Projection &p_projection, const FFX_CACAO_Settings &p_settings) {
	if (p_view >= (uint32_t)views.size()) {
		ERR_PRINT("FidelityFX CACAO view index exceeds the configured view count.");
		return false;
	}

	ViewContext &view = views.write[p_view];
	if (_initialize_context(view) != OK) {
		return false;
	}

	Size2i size = p_render_buffers->get_internal_size();
	if (_initialize_screen_resources(view, p_view, p_depth_texture, p_output_texture, size, p_use_downsampled_ssao) != OK) {
		return false;
	}

	FFX_CACAO_Settings settings = p_settings;
	settings.generateNormals = FFX_CACAO_TRUE;
	if (FFX_CACAO_VkUpdateSettings(view.context, &settings) != FFX_CACAO_STATUS_OK) {
		ERR_PRINT("FidelityFX CACAO rejected the current settings.");
		return false;
	}

	CACAOCallbackData *data = memnew(CACAOCallbackData);
	data->context = view.context;
	for (int row = 0; row < 4; row++) {
		for (int column = 0; column < 4; column++) {
			data->projection.elements[row][column] = p_projection.columns[column][row];
		}
	}

	RD::CallbackResource resources[2] = {
		{ .rid = p_depth_texture, .usage = RD::CALLBACK_RESOURCE_USAGE_TEXTURE_SAMPLE },
		{ .rid = p_output_texture, .usage = RD::CALLBACK_RESOURCE_USAGE_STORAGE_IMAGE_READ_WRITE },
	};
	Error error = RD::get_singleton()->driver_callback_add((RDD::DriverCallback)cacao_draw_callback, data, VectorView<RD::CallbackResource>(resources, 2));
	if (error != OK) {
		memdelete(data);
		ERR_PRINT(vformat("Could not schedule FidelityFX CACAO rendering (error %d).", error));
		return false;
	}
	return true;
}

#endif // FFX_CACAO_ENABLE_VULKAN

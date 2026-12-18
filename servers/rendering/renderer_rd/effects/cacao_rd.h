/**************************************************************************/
/*  cacao_rd.h                                                            */
/**************************************************************************/
/*                         This file is part of:                          */
/*                         NORTHSTAR ENGINE                               */
/**************************************************************************/

#pragma once

#ifdef FFX_CACAO_ENABLE_VULKAN

#include "servers/rendering/renderer_rd/storage_rd/render_buffer_custom_data_rd.h"

#include <ffx_cacao_impl.h>

class RenderSceneBuffersRD;

namespace RendererRD {

class CACAOContextRD : public RenderBufferCustomDataRD {
	GDCLASS(CACAOContextRD, RenderBufferCustomDataRD);

	struct ViewContext {
		FFX_CACAO_VkContext *context = nullptr;
		uint64_t depth_view = 0;
		uint64_t output_image = 0;
		uint64_t output_view = 0;
		Size2i size;
		bool use_downsampled_ssao = false;
		bool screen_resources_initialized = false;
	};

	Vector<ViewContext> views;
	VkDevice device = VK_NULL_HANDLE;
	VkPhysicalDevice physical_device = VK_NULL_HANDLE;

	void _destroy_view(ViewContext &p_view);
	Error _initialize_context(ViewContext &p_view);
	Error _initialize_screen_resources(ViewContext &p_view, uint32_t p_view_index, RID p_depth_texture, RID p_output_texture, const Size2i &p_size, bool p_use_downsampled_ssao);

protected:
	static void _bind_methods() {}

public:
	virtual void configure(RenderSceneBuffersRD *p_render_buffers) override;
	virtual void free_data() override;

	bool process(Ref<RenderSceneBuffersRD> p_render_buffers, uint32_t p_view, RID p_depth_texture, RID p_output_texture, bool p_use_downsampled_ssao, const Projection &p_projection, const FFX_CACAO_Settings &p_settings);
};

} // namespace RendererRD

#endif // FFX_CACAO_ENABLE_VULKAN

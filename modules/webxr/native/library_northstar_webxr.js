/**************************************************************************/
/*  library_northstar_webxr.js                                                */
/**************************************************************************/
/*                         This file is part of:                          */
/*                             NORTHSTAR ENGINE                               */
/*                        https://northstarengine.org                         */
/**************************************************************************/
/* Copyright (c) 2014-present Northstar Engine contributors (see AUTHORS.md). */
/* Copyright (c) 2007-2014 Juan Linietsky, Ariel Manzur.                  */
/*                                                                        */
/* Permission is hereby granted, free of charge, to any person obtaining  */
/* a copy of this software and associated documentation files (the        */
/* "Software"), to deal in the Software without restriction, including    */
/* without limitation the rights to use, copy, modify, merge, publish,    */
/* distribute, sublicense, and/or sell copies of the Software, and to     */
/* permit persons to whom the Software is furnished to do so, subject to  */
/* the following conditions:                                              */
/*                                                                        */
/* The above copyright notice and this permission notice shall be         */
/* included in all copies or substantial portions of the Software.        */
/*                                                                        */
/* THE SOFTWARE IS PROVIDED "AS IS", WITHOUT WARRANTY OF ANY KIND,        */
/* EXPRESS OR IMPLIED, INCLUDING BUT NOT LIMITED TO THE WARRANTIES OF     */
/* MERCHANTABILITY, FITNESS FOR A PARTICULAR PURPOSE AND NONINFRINGEMENT. */
/* IN NO EVENT SHALL THE AUTHORS OR COPYRIGHT HOLDERS BE LIABLE FOR ANY   */
/* CLAIM, DAMAGES OR OTHER LIABILITY, WHETHER IN AN ACTION OF CONTRACT,   */
/* TORT OR OTHERWISE, ARISING FROM, OUT OF OR IN CONNECTION WITH THE      */
/* SOFTWARE OR THE USE OR OTHER DEALINGS IN THE SOFTWARE.                 */
/**************************************************************************/

const NorthstarWebXR = {
	$NorthstarWebXR__deps: ['$MainLoop', '$GL', '$NorthstarRuntime', '$runtimeKeepalivePush', '$runtimeKeepalivePop'],
	$NorthstarWebXR: {
		gl: null,

		session: null,
		gl_binding: null,
		disable_webxr_layers: false,
		layer: null,
		space: null,
		frame: null,
		pose: null,
		view_count: 1,
		input_sources: new Array(16),
		touches: new Array(5),
		onsimpleevent: null,

		// Monkey-patch the requestAnimationFrame() used by Emscripten for the main
		// loop, so that we can swap it out for XRSession.requestAnimationFrame()
		// when an XR session is started.
		orig_requestAnimationFrame: null,
		requestAnimationFrame: (callback) => {
			if (NorthstarWebXR.session && NorthstarWebXR.space) {
				const onFrame = function (time, frame) {
					NorthstarWebXR.frame = frame;
					NorthstarWebXR.pose = frame.getViewerPose(NorthstarWebXR.space);
					callback(time);
					NorthstarWebXR.frame = null;
					NorthstarWebXR.pose = null;
				};
				NorthstarWebXR.session.requestAnimationFrame(onFrame);
			} else {
				NorthstarWebXR.orig_requestAnimationFrame(callback);
			}
		},
		monkeyPatchRequestAnimationFrame: (enable) => {
			if (NorthstarWebXR.orig_requestAnimationFrame === null) {
				NorthstarWebXR.orig_requestAnimationFrame = MainLoop.requestAnimationFrame;
			}
			MainLoop.requestAnimationFrame = enable
				? NorthstarWebXR.requestAnimationFrame
				: NorthstarWebXR.orig_requestAnimationFrame;
		},
		pauseResumeMainLoop: () => {
			// Once both NorthstarWebXR.session and NorthstarWebXR.space are set or
			// unset, our monkey-patched requestAnimationFrame() should be
			// enabled or disabled. When using the WebXR API Emulator, this
			// gets picked up automatically, however, in the Oculus Browser
			// on the Quest, we need to pause and resume the main loop.
			MainLoop.pause();
			runtimeKeepalivePush();
			window.setTimeout(function () {
				runtimeKeepalivePop();
				MainLoop.resume();
			}, 0);
		},

		getLayer: () => {
			const new_view_count = (NorthstarWebXR.pose) ? NorthstarWebXR.pose.views.length : 1;
			let layer = NorthstarWebXR.layer;

			if (layer && (NorthstarWebXR.disable_webxr_layers || NorthstarWebXR.view_count === new_view_count)) {
				return layer;
			}

			if (!NorthstarWebXR.session) {
				return null;
			}

			const gl = NorthstarWebXR.gl;

			if (NorthstarWebXR.disable_webxr_layers) {
				layer = new XRWebGLLayer(NorthstarWebXR.session, gl, {
					antialias: false,
				});
				NorthstarWebXR.session.updateRenderState({ baseLayer: layer });
			} else {
				if (!NorthstarWebXR.gl_binding || !NorthstarWebXR.gl_binding.createProjectionLayer) {
					return null;
				}

				layer = NorthstarWebXR.gl_binding.createProjectionLayer({
					textureType: new_view_count > 1 ? 'texture-array' : 'texture',
					colorFormat: gl.RGBA8,
					depthFormat: gl.DEPTH_COMPONENT24,
				});
				NorthstarWebXR.session.updateRenderState({ layers: [layer] });
			}

			NorthstarWebXR.layer = layer;
			NorthstarWebXR.view_count = new_view_count;
			return layer;
		},

		getSubImage: () => {
			if (!NorthstarWebXR.pose || NorthstarWebXR.disable_webxr_layers) {
				return null;
			}
			const layer = NorthstarWebXR.getLayer();
			if (layer === null) {
				return null;
			}

			// Because we always use "texture-array" for multiview and "texture"
			// when there is only 1 view, it should be safe to only grab the
			// subimage for the first view.
			return NorthstarWebXR.gl_binding.getViewSubImage(layer, NorthstarWebXR.pose.views[0]);
		},

		getViewport: () => {
			if (!NorthstarWebXR.pose) {
				return null;
			}
			if (NorthstarWebXR.disable_webxr_layers) {
				const layer = NorthstarWebXR.getLayer();
				if (layer === null) {
					return null;
				}
				return layer.getViewport(NorthstarWebXR.pose.views[0]);
			}
			const subimage = NorthstarWebXR.getSubImage();
			if (subimage === null) {
				return null;
			}
			return subimage.viewport;
		},

		// Some custom WebGL code for blitting our eye textures to the
		// framebuffer we get from WebXR.
		shaderPrograms: {},
		programInfos: {},
		buffer: null,
		sampler: null,
		// Vertex shader source.
		vsSource: `#version 300 es
			const vec2 scale = vec2(0.5, -0.5);
			const vec2 offset = vec2(0.5, 0.5);
			in vec4 aVertexPosition;

			out highp vec2 vTextureCoord;

			void main () {
				gl_Position = aVertexPosition;
				vTextureCoord = aVertexPosition.xy * scale + offset;
			}
		`,
		// Fragment shader source.
		fsSource: `#version 300 es
			precision highp float;

			in highp vec2 vTextureCoord;

			uniform sampler2D uSampler;

			out vec4 fragColor;

			void main() {
				fragColor = texture(uSampler, vTextureCoord);
			}
		`,
		// Fragment shader source for texture arrays (one layer per view).
		fsSourceArray: `#version 300 es
			precision highp float;
			precision highp sampler2DArray;

			in highp vec2 vTextureCoord;

			uniform sampler2DArray uSampler;
			uniform float uLayer;

			out vec4 fragColor;

			void main() {
				fragColor = texture(uSampler, vec3(vTextureCoord, uLayer));
			}
		`,

		initShaderProgram: (gl, vsSource, fsSource) => {
			const vertexShader = NorthstarWebXR.loadShader(gl, gl.VERTEX_SHADER, vsSource);
			const fragmentShader = NorthstarWebXR.loadShader(gl, gl.FRAGMENT_SHADER, fsSource);

			const shaderProgram = gl.createProgram();
			gl.attachShader(shaderProgram, vertexShader);
			gl.attachShader(shaderProgram, fragmentShader);
			gl.linkProgram(shaderProgram);

			if (!gl.getProgramParameter(shaderProgram, gl.LINK_STATUS)) {
				NorthstarRuntime.error(`Unable to initialize the shader program: ${gl.getProgramInfoLog(shaderProgram)}`);
				return null;
			}

			return shaderProgram;
		},
		loadShader: (gl, type, source) => {
			const shader = gl.createShader(type);
			gl.shaderSource(shader, source);
			gl.compileShader(shader);

			if (!gl.getShaderParameter(shader, gl.COMPILE_STATUS)) {
				NorthstarRuntime.error(`An error occurred compiling the shader: ${gl.getShaderInfoLog(shader)}`);
				gl.deleteShader(shader);
				return null;
			}

			return shader;
		},
		initBuffer: (gl) => {
			const positionBuffer = gl.createBuffer();
			gl.bindBuffer(gl.ARRAY_BUFFER, positionBuffer);
			const positions = [
				-1.0, -1.0,
				1.0, -1.0,
				-1.0, 1.0,
				1.0, 1.0,
			];
			gl.bufferData(gl.ARRAY_BUFFER, new Float32Array(positions), gl.STATIC_DRAW);
			return positionBuffer;
		},
		initSampler: (gl) => {
			const sampler = gl.createSampler();
			gl.samplerParameteri(sampler, gl.TEXTURE_MIN_FILTER, gl.LINEAR);
			gl.samplerParameteri(sampler, gl.TEXTURE_MAG_FILTER, gl.LINEAR);
			gl.samplerParameteri(sampler, gl.TEXTURE_WRAP_S, gl.CLAMP_TO_EDGE);
			gl.samplerParameteri(sampler, gl.TEXTURE_WRAP_T, gl.CLAMP_TO_EDGE);
			return sampler;
		},
		getProgramInfo: (gl, is_array) => {
			const key = is_array ? 'array' : '2d';
			if (!NorthstarWebXR.shaderPrograms[key]) {
				const shaderProgram = NorthstarWebXR.initShaderProgram(gl, NorthstarWebXR.vsSource, is_array ? NorthstarWebXR.fsSourceArray : NorthstarWebXR.fsSource);
				NorthstarWebXR.shaderPrograms[key] = shaderProgram;
				NorthstarWebXR.programInfos[key] = {
					program: shaderProgram,
					attribLocations: {
						vertexPosition: gl.getAttribLocation(shaderProgram, 'aVertexPosition'),
					},
					uniformLocations: {
						uSampler: gl.getUniformLocation(shaderProgram, 'uSampler'),
						uLayer: gl.getUniformLocation(shaderProgram, 'uLayer'),
					},
				};
			}
			return NorthstarWebXR.programInfos[key];
		},
		blitTexture: (gl, texture, is_array, layer) => {
			const programInfo = NorthstarWebXR.getProgramInfo(gl, is_array);
			if (NorthstarWebXR.buffer === null) {
				NorthstarWebXR.buffer = NorthstarWebXR.initBuffer(gl);
			}
			if (NorthstarWebXR.sampler === null) {
				NorthstarWebXR.sampler = NorthstarWebXR.initSampler(gl);
			}
			const texture_target = is_array ? gl.TEXTURE_2D_ARRAY : gl.TEXTURE_2D;

			const orig_program = gl.getParameter(gl.CURRENT_PROGRAM);
			gl.useProgram(programInfo.program);

			const orig_vertex_array = gl.getParameter(gl.VERTEX_ARRAY_BINDING);
			gl.bindVertexArray(null);
			gl.bindBuffer(gl.ARRAY_BUFFER, NorthstarWebXR.buffer);
			gl.vertexAttribPointer(programInfo.attribLocations.vertexPosition, 2, gl.FLOAT, false, 0, 0);
			gl.enableVertexAttribArray(programInfo.attribLocations.vertexPosition);

			gl.activeTexture(gl.TEXTURE0);
			gl.bindTexture(texture_target, texture);
			gl.bindSampler(0, NorthstarWebXR.sampler);
			gl.uniform1i(programInfo.uniformLocations.uSampler, 0);
			if (is_array) {
				gl.uniform1f(programInfo.uniformLocations.uLayer, layer);
			}

			const blend_enabled = gl.getParameter(gl.BLEND);
			if (blend_enabled) {
				gl.disable(gl.BLEND);
			}
			const depth_test_enabled = gl.getParameter(gl.DEPTH_TEST);
			if (depth_test_enabled) {
				gl.disable(gl.DEPTH_TEST);
			}
			const cull_face_enabled = gl.getParameter(gl.CULL_FACE);
			if (cull_face_enabled) {
				gl.disable(gl.CULL_FACE);
			}
			const scissor_test_enabled = gl.getParameter(gl.SCISSOR_TEST);
			if (scissor_test_enabled) {
				gl.disable(gl.SCISSOR_TEST);
			}
			const stencil_test_enabled = gl.getParameter(gl.STENCIL_TEST);
			if (stencil_test_enabled) {
				gl.disable(gl.STENCIL_TEST);
			}

			gl.drawArrays(gl.TRIANGLE_STRIP, 0, 4);

			// Restore state.
			gl.bindSampler(0, null);
			gl.bindTexture(texture_target, null);
			gl.disableVertexAttribArray(programInfo.attribLocations.vertexPosition);
			gl.bindBuffer(gl.ARRAY_BUFFER, null);
			gl.bindVertexArray(orig_vertex_array);
			gl.useProgram(orig_program);
			if (blend_enabled) {
				gl.enable(gl.BLEND);
			}
			if (depth_test_enabled) {
				gl.enable(gl.DEPTH_TEST);
			}
			if (cull_face_enabled) {
				gl.enable(gl.CULL_FACE);
			}
			if (scissor_test_enabled) {
				gl.enable(gl.SCISSOR_TEST);
			}
			if (stencil_test_enabled) {
				gl.enable(gl.STENCIL_TEST);
			}
		},

		getTextureId: (texture) => {
			if (texture.name !== undefined) {
				return texture.name;
			}

			const id = GL.getNewId(GL.textures);
			texture.name = id;
			GL.textures[id] = texture;

			return id;
		},

		addInputSource: (input_source) => {
			let name = -1;
			if (input_source.targetRayMode === 'tracked-pointer' && input_source.handedness === 'left') {
				name = 0;
			} else if (input_source.targetRayMode === 'tracked-pointer' && input_source.handedness === 'right') {
				name = 1;
			} else {
				for (let i = 2; i < 16; i++) {
					if (!NorthstarWebXR.input_sources[i]) {
						name = i;
						break;
					}
				}
			}
			if (name >= 0) {
				NorthstarWebXR.input_sources[name] = input_source;
				input_source.name = name;

				// Find a free touch index for screen sources.
				if (input_source.targetRayMode === 'screen') {
					let touch_index = -1;
					for (let i = 0; i < 5; i++) {
						if (!NorthstarWebXR.touches[i]) {
							touch_index = i;
							break;
						}
					}
					if (touch_index >= 0) {
						NorthstarWebXR.touches[touch_index] = input_source;
						input_source.touch_index = touch_index;
					}
				}
			}
			return name;
		},

		removeInputSource: (input_source) => {
			if (input_source.name !== undefined) {
				const name = input_source.name;
				if (name >= 0 && name < 16) {
					NorthstarWebXR.input_sources[name] = null;
				}

				if (input_source.touch_index !== undefined) {
					const touch_index = input_source.touch_index;
					if (touch_index >= 0 && touch_index < 5) {
						NorthstarWebXR.touches[touch_index] = null;
					}
				}
				return name;
			}
			return -1;
		},

		getInputSourceId: (input_source) => {
			if (input_source !== undefined) {
				return input_source.name;
			}
			return -1;
		},

		getTouchIndex: (input_source) => {
			if (input_source.touch_index !== undefined) {
				return input_source.touch_index;
			}
			return -1;
		},
	},

	northstar_webxr_is_supported__proxy: 'sync',
	northstar_webxr_is_supported__sig: 'i',
	northstar_webxr_is_supported: function () {
		return !!navigator.xr;
	},

	northstar_webxr_is_session_supported__proxy: 'sync',
	northstar_webxr_is_session_supported__sig: 'vii',
	northstar_webxr_is_session_supported: function (p_session_mode, p_callback) {
		const session_mode = NorthstarRuntime.parseString(p_session_mode);
		const cb = NorthstarRuntime.get_func(p_callback);
		if (navigator.xr) {
			navigator.xr.isSessionSupported(session_mode).then(function (supported) {
				const c_str = NorthstarRuntime.allocString(session_mode);
				cb(c_str, supported ? 1 : 0);
				NorthstarRuntime.free(c_str);
			});
		} else {
			const c_str = NorthstarRuntime.allocString(session_mode);
			cb(c_str, 0);
			NorthstarRuntime.free(c_str);
		}
	},

	northstar_webxr_initialize__deps: ['emscripten_webgl_get_current_context'],
	northstar_webxr_initialize__proxy: 'sync',
	northstar_webxr_initialize__sig: 'viiiiiiiiii',
	northstar_webxr_initialize: function (p_session_mode, p_required_features, p_optional_features, p_requested_reference_spaces, p_disable_webxr_layers, p_on_session_started, p_on_session_ended, p_on_session_failed, p_on_input_event, p_on_simple_event) {
		NorthstarWebXR.monkeyPatchRequestAnimationFrame(true);

		const session_mode = NorthstarRuntime.parseString(p_session_mode);
		const required_features = NorthstarRuntime.parseString(p_required_features).split(',').map((s) => s.trim()).filter((s) => s !== '');
		const optional_features = NorthstarRuntime.parseString(p_optional_features).split(',').map((s) => s.trim()).filter((s) => s !== '');
		const requested_reference_space_types = NorthstarRuntime.parseString(p_requested_reference_spaces).split(',').map((s) => s.trim());
		const onstarted = NorthstarRuntime.get_func(p_on_session_started);
		const onended = NorthstarRuntime.get_func(p_on_session_ended);
		const onfailed = NorthstarRuntime.get_func(p_on_session_failed);
		const oninputevent = NorthstarRuntime.get_func(p_on_input_event);
		const onsimpleevent = NorthstarRuntime.get_func(p_on_simple_event);

		let disable_webxr_layers = !!p_disable_webxr_layers;

		// Use the same check as the WebXR Layers Polyfill.
		const webxr_layers_supported = (typeof XRWebGLBinding !== 'undefined') && (typeof XRMediaBinding !== 'undefined');
		if (!disable_webxr_layers && !webxr_layers_supported) {
			console.log('WebXR: Disabling WebXR Layers because it doesn\'t appear to be supported'); // eslint-disable-line no-console
			disable_webxr_layers = true;
		}

		const session_init = {};
		if (required_features.length > 0) {
			session_init['requiredFeatures'] = required_features;
		}
		if (optional_features.length > 0) {
			session_init['optionalFeatures'] = optional_features;
		}

		navigator.xr.requestSession(session_mode, session_init).then(function (session) {
			NorthstarWebXR.session = session;

			session.addEventListener('end', function (evt) {
				onended();
			});

			session.addEventListener('inputsourceschange', function (evt) {
				evt.added.forEach(NorthstarWebXR.addInputSource);
				evt.removed.forEach(NorthstarWebXR.removeInputSource);
			});

			['selectstart', 'selectend', 'squeezestart', 'squeezeend'].forEach((input_event, index) => {
				session.addEventListener(input_event, function (evt) {
					// Since this happens in-between normal frames, we need to
					// grab the frame from the event in order to get poses for
					// the input sources.
					NorthstarWebXR.frame = evt.frame;
					oninputevent(index, NorthstarWebXR.getInputSourceId(evt.inputSource));
					NorthstarWebXR.frame = null;
				});
			});

			session.addEventListener('visibilitychange', function (evt) {
				const c_str = NorthstarRuntime.allocString('visibility_state_changed');
				onsimpleevent(c_str);
				NorthstarRuntime.free(c_str);
			});

			// Store onsimpleevent so we can use it later.
			NorthstarWebXR.onsimpleevent = onsimpleevent;

			const gl_context_handle = _emscripten_webgl_get_current_context();
			const gl = GL.getContext(gl_context_handle).GLctx;
			NorthstarWebXR.gl = gl;

			gl.makeXRCompatible().then(function () {
				if (!disable_webxr_layers) {
					try {
						NorthstarWebXR.gl_binding = new XRWebGLBinding(session, gl);
					} catch (error) {
						console.log('WebXR: Unable to create XRWebGLBinding (disabling WebXR Layers): ', error); // eslint-disable-line no-console
						disable_webxr_layers = true;
					}
				}

				if (!disable_webxr_layers && !NorthstarWebXR.gl_binding.createProjectionLayer) {
					console.log('WebXR: XRWebGLBinding.createProjectionLayer is missing (disabling WebXR Layers)'); // eslint-disable-line no-console
					disable_webxr_layers = true;
					NorthstarWebXR.gl_binding = null;
				}

				NorthstarWebXR.disable_webxr_layers = disable_webxr_layers;

				// This will trigger the layer to get created.
				const layer = NorthstarWebXR.getLayer();
				if (!layer) {
					throw new Error('Unable to create WebXR Layer.');
				}

				function onReferenceSpaceSuccess(reference_space, reference_space_type) {
					NorthstarWebXR.space = reference_space;

					// Using reference_space.addEventListener() crashes when
					// using the polyfill with the WebXR Emulator extension,
					// so we set the event property instead.
					reference_space.onreset = function (evt) {
						const c_str = NorthstarRuntime.allocString('reference_space_reset');
						onsimpleevent(c_str);
						NorthstarRuntime.free(c_str);
					};

					// Now that both NorthstarWebXR.session and NorthstarWebXR.space are
					// set, we need to pause and resume the main loop for the XR
					// main loop to kick in.
					NorthstarWebXR.pauseResumeMainLoop();

					// Call in setTimeout() so that errors in the onstarted()
					// callback don't bubble up here and cause Northstar to try the
					// next reference space.
					window.setTimeout(function () {
						const reference_space_c_str = NorthstarRuntime.allocString(reference_space_type);
						const enabled_features = 'enabledFeatures' in session ? Array.from(session.enabledFeatures) : [];
						const enabled_features_c_str = NorthstarRuntime.allocString(enabled_features.join(','));
						const environment_blend_mode = 'environmentBlendMode' in session ? session.environmentBlendMode : '';
						const environment_blend_mode_c_str = NorthstarRuntime.allocString(environment_blend_mode);
						onstarted(reference_space_c_str, enabled_features_c_str, environment_blend_mode_c_str);
						NorthstarRuntime.free(reference_space_c_str);
						NorthstarRuntime.free(enabled_features_c_str);
						NorthstarRuntime.free(environment_blend_mode_c_str);
					}, 0);
				}

				function requestReferenceSpace() {
					const reference_space_type = requested_reference_space_types.shift();
					session.requestReferenceSpace(reference_space_type)
						.then((refSpace) => {
							onReferenceSpaceSuccess(refSpace, reference_space_type);
						})
						.catch(() => {
							if (requested_reference_space_types.length === 0) {
								const c_str = NorthstarRuntime.allocString('Unable to get any of the requested reference space types');
								onfailed(c_str);
								NorthstarRuntime.free(c_str);
							} else {
								requestReferenceSpace();
							}
						});
				}

				requestReferenceSpace();
			}).catch(function (error) {
				const c_str = NorthstarRuntime.allocString(`Unable to make WebGL context compatible with WebXR: ${error}`);
				onfailed(c_str);
				NorthstarRuntime.free(c_str);
			});
		}).catch(function (error) {
			const c_str = NorthstarRuntime.allocString(`Unable to start session: ${error}`);
			onfailed(c_str);
			NorthstarRuntime.free(c_str);
		});
	},

	northstar_webxr_uninitialize__proxy: 'sync',
	northstar_webxr_uninitialize__sig: 'v',
	northstar_webxr_uninitialize: function () {
		if (NorthstarWebXR.session) {
			NorthstarWebXR.session.end()
				// Prevent exception when session has already ended.
				.catch((e) => { });
		}

		NorthstarWebXR.disable_webxr_layers = false;

		NorthstarWebXR.session = null;
		NorthstarWebXR.gl_binding = null;
		NorthstarWebXR.layer = null;
		NorthstarWebXR.space = null;
		NorthstarWebXR.frame = null;
		NorthstarWebXR.pose = null;
		NorthstarWebXR.view_count = 1;
		NorthstarWebXR.input_sources = new Array(16);
		NorthstarWebXR.touches = new Array(5);
		NorthstarWebXR.onsimpleevent = null;

		// Disable the monkey-patched window.requestAnimationFrame() and
		// pause/restart the main loop to activate it on all platforms.
		NorthstarWebXR.monkeyPatchRequestAnimationFrame(false);
		NorthstarWebXR.pauseResumeMainLoop();
	},

	northstar_webxr_get_view_count__proxy: 'sync',
	northstar_webxr_get_view_count__sig: 'i',
	northstar_webxr_get_view_count: function () {
		if (!NorthstarWebXR.session || !NorthstarWebXR.pose) {
			return 1;
		}
		const view_count = NorthstarWebXR.pose.views.length;
		return view_count > 0 ? view_count : 1;
	},

	northstar_webxr_get_render_target_size__proxy: 'sync',
	northstar_webxr_get_render_target_size__sig: 'ii',
	northstar_webxr_get_render_target_size: function (r_size) {
		const viewport = NorthstarWebXR.getViewport();
		if (viewport === null) {
			return false;
		}

		NorthstarRuntime.setHeapValue(r_size + 0, viewport.width, 'i32');
		NorthstarRuntime.setHeapValue(r_size + 4, viewport.height, 'i32');

		return true;
	},

	northstar_webxr_get_transform_for_view__proxy: 'sync',
	northstar_webxr_get_transform_for_view__sig: 'iii',
	northstar_webxr_get_transform_for_view: function (p_view, r_transform) {
		if (!NorthstarWebXR.session || !NorthstarWebXR.pose) {
			return false;
		}

		const views = NorthstarWebXR.pose.views;
		let matrix;
		if (p_view >= 0) {
			matrix = views[p_view].transform.matrix;
		} else {
			// For -1 (or any other negative value) return the HMD transform.
			matrix = NorthstarWebXR.pose.transform.matrix;
		}

		for (let i = 0; i < 16; i++) {
			NorthstarRuntime.setHeapValue(r_transform + (i * 4), matrix[i], 'float');
		}

		return true;
	},

	northstar_webxr_get_projection_for_view__proxy: 'sync',
	northstar_webxr_get_projection_for_view__sig: 'iii',
	northstar_webxr_get_projection_for_view: function (p_view, r_transform) {
		if (!NorthstarWebXR.session || !NorthstarWebXR.pose) {
			return false;
		}

		const matrix = NorthstarWebXR.pose.views[p_view].projectionMatrix;
		for (let i = 0; i < 16; i++) {
			NorthstarRuntime.setHeapValue(r_transform + (i * 4), matrix[i], 'float');
		}

		return true;
	},

	northstar_webxr_get_color_texture__proxy: 'sync',
	northstar_webxr_get_color_texture__sig: 'i',
	northstar_webxr_get_color_texture: function () {
		const subimage = NorthstarWebXR.getSubImage();
		if (subimage === null) {
			return 0;
		}
		return NorthstarWebXR.getTextureId(subimage.colorTexture);
	},

	northstar_webxr_get_depth_texture__proxy: 'sync',
	northstar_webxr_get_depth_texture__sig: 'i',
	northstar_webxr_get_depth_texture: function () {
		const subimage = NorthstarWebXR.getSubImage();
		if (subimage === null) {
			return 0;
		}
		if (!subimage.depthStencilTexture) {
			return 0;
		}
		return NorthstarWebXR.getTextureId(subimage.depthStencilTexture);
	},

	northstar_webxr_get_velocity_texture__proxy: 'sync',
	northstar_webxr_get_velocity_texture__sig: 'i',
	northstar_webxr_get_velocity_texture: function () {
		const subimage = NorthstarWebXR.getSubImage();
		if (subimage === null) {
			return 0;
		}
		if (!subimage.motionVectorTexture) {
			return 0;
		}
		return NorthstarWebXR.getTextureId(subimage.motionVectorTexture);
	},

	northstar_webxr_commit_render_target__proxy: 'sync',
	northstar_webxr_commit_render_target__sig: 'vii',
	northstar_webxr_commit_render_target: function (p_texture_id, p_layer_count) {
		if (!NorthstarWebXR.session || !NorthstarWebXR.pose || !NorthstarWebXR.disable_webxr_layers) {
			return;
		}

		const glLayer = NorthstarWebXR.getLayer();
		const texture = GL.textures[p_texture_id];
		if (glLayer === null || !texture) {
			return;
		}

		const gl = NorthstarWebXR.gl;
		const is_array = p_layer_count > 1;

		const orig_framebuffer = gl.getParameter(gl.FRAMEBUFFER_BINDING);
		const orig_viewport = gl.getParameter(gl.VIEWPORT);

		// Bind to WebXR's framebuffer.
		gl.bindFramebuffer(gl.FRAMEBUFFER, glLayer.framebuffer);

		// Drawn rather than blitted: with foveated rendering (visionOS) the reported
		// viewports are in screen space and only rasterization goes through the rate map.
		NorthstarWebXR.pose.views.forEach((view, view_index) => {
			const viewport = glLayer.getViewport(view);
			gl.viewport(viewport.x, viewport.y, viewport.width, viewport.height);
			NorthstarWebXR.blitTexture(gl, texture, is_array, view_index);
		});

		// Restore state.
		gl.bindFramebuffer(gl.FRAMEBUFFER, orig_framebuffer);
		gl.viewport(orig_viewport[0], orig_viewport[1], orig_viewport[2], orig_viewport[3]);
	},

	northstar_webxr_update_input_source__proxy: 'sync',
	northstar_webxr_update_input_source__sig: 'iiiiiiiiiiiiiii',
	northstar_webxr_update_input_source: function (p_input_source_id, r_target_pose, r_target_ray_mode, r_touch_index, r_has_grip_pose, r_grip_pose, r_has_standard_mapping, r_button_count, r_buttons, r_axes_count, r_axes, r_has_hand_data, r_hand_joints, r_hand_radii) {
		if (!NorthstarWebXR.session || !NorthstarWebXR.frame) {
			return 0;
		}

		if (p_input_source_id < 0 || p_input_source_id >= NorthstarWebXR.input_sources.length || !NorthstarWebXR.input_sources[p_input_source_id]) {
			return false;
		}

		const input_source = NorthstarWebXR.input_sources[p_input_source_id];
		const frame = NorthstarWebXR.frame;
		const space = NorthstarWebXR.space;

		// Target pose.
		const target_pose = frame.getPose(input_source.targetRaySpace, space);
		if (!target_pose) {
			// This can mean that the controller lost tracking.
			return false;
		}
		const target_pose_matrix = target_pose.transform.matrix;
		for (let i = 0; i < 16; i++) {
			NorthstarRuntime.setHeapValue(r_target_pose + (i * 4), target_pose_matrix[i], 'float');
		}

		// Target ray mode.
		let target_ray_mode = 0;
		switch (input_source.targetRayMode) {
		case 'gaze':
			target_ray_mode = 1;
			break;

		case 'tracked-pointer':
			target_ray_mode = 2;
			break;

		case 'screen':
			target_ray_mode = 3;
			break;

		default:
		}
		NorthstarRuntime.setHeapValue(r_target_ray_mode, target_ray_mode, 'i32');

		// Touch index.
		NorthstarRuntime.setHeapValue(r_touch_index, NorthstarWebXR.getTouchIndex(input_source), 'i32');

		// Grip pose.
		let has_grip_pose = false;
		if (input_source.gripSpace) {
			const grip_pose = frame.getPose(input_source.gripSpace, space);
			if (grip_pose) {
				const grip_pose_matrix = grip_pose.transform.matrix;
				for (let i = 0; i < 16; i++) {
					NorthstarRuntime.setHeapValue(r_grip_pose + (i * 4), grip_pose_matrix[i], 'float');
				}
				has_grip_pose = true;
			}
		}
		NorthstarRuntime.setHeapValue(r_has_grip_pose, has_grip_pose ? 1 : 0, 'i32');

		// Gamepad data (mapping, buttons and axes).
		let has_standard_mapping = false;
		let button_count = 0;
		let axes_count = 0;
		if (input_source.gamepad) {
			if (input_source.gamepad.mapping === 'xr-standard') {
				has_standard_mapping = true;
			}

			button_count = Math.min(input_source.gamepad.buttons.length, 10);
			for (let i = 0; i < button_count; i++) {
				NorthstarRuntime.setHeapValue(r_buttons + (i * 4), input_source.gamepad.buttons[i].value, 'float');
			}

			axes_count = Math.min(input_source.gamepad.axes.length, 10);
			for (let i = 0; i < axes_count; i++) {
				NorthstarRuntime.setHeapValue(r_axes + (i * 4), input_source.gamepad.axes[i], 'float');
			}
		}
		NorthstarRuntime.setHeapValue(r_has_standard_mapping, has_standard_mapping ? 1 : 0, 'i32');
		NorthstarRuntime.setHeapValue(r_button_count, button_count, 'i32');
		NorthstarRuntime.setHeapValue(r_axes_count, axes_count, 'i32');

		// Hand tracking data.
		let has_hand_data = false;
		if (input_source.hand && r_hand_joints !== 0 && r_hand_radii !== 0) {
			const hand_joint_array = new Float32Array(25 * 16);
			const hand_radii_array = new Float32Array(25);
			if (frame.fillPoses(input_source.hand.values(), space, hand_joint_array) && frame.fillJointRadii(input_source.hand.values(), hand_radii_array)) {
				NorthstarRuntime.heapCopy(HEAPF32, hand_joint_array, r_hand_joints);
				NorthstarRuntime.heapCopy(HEAPF32, hand_radii_array, r_hand_radii);
				has_hand_data = true;
			}
		}
		NorthstarRuntime.setHeapValue(r_has_hand_data, has_hand_data ? 1 : 0, 'i32');

		return true;
	},

	northstar_webxr_get_visibility_state__proxy: 'sync',
	northstar_webxr_get_visibility_state__sig: 'i',
	northstar_webxr_get_visibility_state: function () {
		if (!NorthstarWebXR.session || !NorthstarWebXR.session.visibilityState) {
			return 0;
		}

		return NorthstarRuntime.allocString(NorthstarWebXR.session.visibilityState);
	},

	northstar_webxr_get_bounds_geometry__proxy: 'sync',
	northstar_webxr_get_bounds_geometry__sig: 'ii',
	northstar_webxr_get_bounds_geometry: function (r_points) {
		if (!NorthstarWebXR.space || !NorthstarWebXR.space.boundsGeometry) {
			return 0;
		}

		const point_count = NorthstarWebXR.space.boundsGeometry.length;
		if (point_count === 0) {
			return 0;
		}

		const buf = NorthstarRuntime.malloc(point_count * 3 * 4);
		for (let i = 0; i < point_count; i++) {
			const point = NorthstarWebXR.space.boundsGeometry[i];
			NorthstarRuntime.setHeapValue(buf + ((i * 3) + 0) * 4, point.x, 'float');
			NorthstarRuntime.setHeapValue(buf + ((i * 3) + 1) * 4, point.y, 'float');
			NorthstarRuntime.setHeapValue(buf + ((i * 3) + 2) * 4, point.z, 'float');
		}
		NorthstarRuntime.setHeapValue(r_points, buf, 'i32');

		return point_count;
	},

	northstar_webxr_get_frame_rate__proxy: 'sync',
	northstar_webxr_get_frame_rate__sig: 'i',
	northstar_webxr_get_frame_rate: function () {
		if (!NorthstarWebXR.session || NorthstarWebXR.session.frameRate === undefined) {
			return 0;
		}
		return NorthstarWebXR.session.frameRate;
	},

	northstar_webxr_update_target_frame_rate__proxy: 'sync',
	northstar_webxr_update_target_frame_rate__sig: 'vi',
	northstar_webxr_update_target_frame_rate: function (p_frame_rate) {
		if (!NorthstarWebXR.session || NorthstarWebXR.session.updateTargetFrameRate === undefined) {
			return;
		}

		NorthstarWebXR.session.updateTargetFrameRate(p_frame_rate).then(() => {
			const c_str = NorthstarRuntime.allocString('display_refresh_rate_changed');
			NorthstarWebXR.onsimpleevent(c_str);
			NorthstarRuntime.free(c_str);
		});
	},

	northstar_webxr_get_supported_frame_rates__proxy: 'sync',
	northstar_webxr_get_supported_frame_rates__sig: 'ii',
	northstar_webxr_get_supported_frame_rates: function (r_frame_rates) {
		if (!NorthstarWebXR.session || NorthstarWebXR.session.supportedFrameRates === undefined) {
			return 0;
		}

		const frame_rate_count = NorthstarWebXR.session.supportedFrameRates.length;
		if (frame_rate_count === 0) {
			return 0;
		}

		const buf = NorthstarRuntime.malloc(frame_rate_count * 4);
		for (let i = 0; i < frame_rate_count; i++) {
			NorthstarRuntime.setHeapValue(buf + (i * 4), NorthstarWebXR.session.supportedFrameRates[i], 'float');
		}
		NorthstarRuntime.setHeapValue(r_frame_rates, buf, 'i32');

		return frame_rate_count;
	},

};

autoAddDeps(NorthstarWebXR, '$NorthstarWebXR');
mergeInto(LibraryManager.library, NorthstarWebXR);

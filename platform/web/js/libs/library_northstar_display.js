/**************************************************************************/
/*  library_northstar_display.js                                              */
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

const NorthstarDisplayVK = {

	$NorthstarDisplayVK__deps: ['$NorthstarRuntime', '$NorthstarConfig', '$NorthstarEventListeners', '$NorthstarInput'],
	$NorthstarDisplayVK__postset: 'NorthstarOS.atexit(function(resolve, reject) { NorthstarDisplayVK.clear(); resolve(); });',
	$NorthstarDisplayVK: {
		textinput: null,
		textarea: null,

		available: function () {
			return NorthstarConfig.virtual_keyboard && 'ontouchstart' in window;
		},

		init: function (input_cb) {
			function create(what) {
				const elem = document.createElement(what);
				elem.style.display = 'none';
				elem.style.position = 'absolute';
				elem.style.zIndex = '-1';
				elem.style.background = 'transparent';
				elem.style.padding = '0px';
				elem.style.margin = '0px';
				elem.style.overflow = 'hidden';
				elem.style.width = '0px';
				elem.style.height = '0px';
				elem.style.border = '0px';
				elem.style.outline = 'none';
				elem.readonly = true;
				elem.disabled = true;
				NorthstarEventListeners.add(elem, 'input', function (evt) {
					const c_str = NorthstarRuntime.allocString(elem.value);
					input_cb(c_str, elem.selectionEnd);
					NorthstarRuntime.free(c_str);
				}, false);
				if (what === 'input') {
					// Handling the "Enter" key.
					const onKey = (pEvent, pEventName) => {
						if (pEvent.key !== 'Enter') {
							return;
						}
						NorthstarInput.onKeyEvent(pEventName === 'keydown', pEvent);
					};
					NorthstarEventListeners.add(elem, 'keydown', (pEvent) => onKey(pEvent, 'keydown'), false);
					NorthstarEventListeners.add(elem, 'keyup', (pEvent) => onKey(pEvent, 'keyup'), false);
				}
				NorthstarEventListeners.add(elem, 'blur', function (evt) {
					elem.style.display = 'none';
					elem.readonly = true;
					elem.disabled = true;
				}, false);
				NorthstarConfig.canvas.insertAdjacentElement('beforebegin', elem);
				return elem;
			}
			NorthstarDisplayVK.textinput = create('input');
			NorthstarDisplayVK.textarea = create('textarea');
			NorthstarDisplayVK.updateSize();
		},
		show: function (text, type, start, end) {
			if (!NorthstarDisplayVK.textinput || !NorthstarDisplayVK.textarea) {
				return;
			}
			if (NorthstarDisplayVK.textinput.style.display !== '' || NorthstarDisplayVK.textarea.style.display !== '') {
				NorthstarDisplayVK.hide();
			}
			NorthstarDisplayVK.updateSize();

			let elem = NorthstarDisplayVK.textinput;
			switch (type) {
			case 0: // DisplayServerEnums::KEYBOARD_TYPE_DEFAULT
				elem.type = 'text';
				elem.inputmode = '';
				break;
			case 1: // DisplayServerEnums::KEYBOARD_TYPE_MULTILINE
				elem = NorthstarDisplayVK.textarea;
				break;
			case 2: // DisplayServerEnums::KEYBOARD_TYPE_NUMBER
				elem.type = 'text';
				elem.inputmode = 'numeric';
				break;
			case 3: // DisplayServerEnums::KEYBOARD_TYPE_NUMBER_DECIMAL
				elem.type = 'text';
				elem.inputmode = 'decimal';
				break;
			case 4: // DisplayServerEnums::KEYBOARD_TYPE_PHONE
				elem.type = 'tel';
				elem.inputmode = '';
				break;
			case 5: // DisplayServerEnums::KEYBOARD_TYPE_EMAIL_ADDRESS
				elem.type = 'email';
				elem.inputmode = '';
				break;
			case 6: // DisplayServerEnums::KEYBOARD_TYPE_PASSWORD
				elem.type = 'password';
				elem.inputmode = '';
				break;
			case 7: // DisplayServerEnums::KEYBOARD_TYPE_URL
				elem.type = 'url';
				elem.inputmode = '';
				break;
			default:
				elem.type = 'text';
				elem.inputmode = '';
				break;
			}

			elem.readonly = false;
			elem.disabled = false;
			elem.value = text;
			elem.style.display = 'block';
			elem.focus();
			elem.setSelectionRange(start, end);
		},
		hide: function () {
			if (!NorthstarDisplayVK.textinput || !NorthstarDisplayVK.textarea) {
				return;
			}
			[NorthstarDisplayVK.textinput, NorthstarDisplayVK.textarea].forEach(function (elem) {
				elem.blur();
				elem.style.display = 'none';
				elem.value = '';
			});
		},
		updateSize: function () {
			if (!NorthstarDisplayVK.textinput || !NorthstarDisplayVK.textarea) {
				return;
			}
			const rect = NorthstarConfig.canvas.getBoundingClientRect();
			function update(elem) {
				elem.style.left = `${rect.left}px`;
				elem.style.top = `${rect.top}px`;
				elem.style.width = `${rect.width}px`;
				elem.style.height = `${rect.height}px`;
			}
			update(NorthstarDisplayVK.textinput);
			update(NorthstarDisplayVK.textarea);
		},
		clear: function () {
			if (NorthstarDisplayVK.textinput) {
				NorthstarDisplayVK.textinput.remove();
				NorthstarDisplayVK.textinput = null;
			}
			if (NorthstarDisplayVK.textarea) {
				NorthstarDisplayVK.textarea.remove();
				NorthstarDisplayVK.textarea = null;
			}
		},
	},
};
mergeInto(LibraryManager.library, NorthstarDisplayVK);

/*
 * Display server cursor helper.
 * Keeps track of cursor status and custom shapes.
 */
const NorthstarDisplayCursor = {
	$NorthstarDisplayCursor__deps: ['$NorthstarOS', '$NorthstarConfig'],
	$NorthstarDisplayCursor__postset: 'NorthstarOS.atexit(function(resolve, reject) { NorthstarDisplayCursor.clear(); resolve(); });',
	$NorthstarDisplayCursor: {
		shape: 'default',
		visible: true,
		cursors: {},
		set_style: function (style) {
			NorthstarConfig.canvas.style.cursor = style;
		},
		set_shape: function (shape) {
			NorthstarDisplayCursor.shape = shape;
			let css = shape;
			if (shape in NorthstarDisplayCursor.cursors) {
				const c = NorthstarDisplayCursor.cursors[shape];
				css = `url("${c.url}") ${c.x} ${c.y}, default`;
			}
			if (NorthstarDisplayCursor.visible) {
				NorthstarDisplayCursor.set_style(css);
			}
		},
		clear: function () {
			NorthstarDisplayCursor.set_style('');
			NorthstarDisplayCursor.shape = 'default';
			NorthstarDisplayCursor.visible = true;
			Object.keys(NorthstarDisplayCursor.cursors).forEach(function (key) {
				URL.revokeObjectURL(NorthstarDisplayCursor.cursors[key]);
				delete NorthstarDisplayCursor.cursors[key];
			});
		},
		lockPointer: function () {
			const canvas = NorthstarConfig.canvas;
			if (canvas.requestPointerLock) {
				canvas.requestPointerLock();
			}
		},
		releasePointer: function () {
			if (document.exitPointerLock) {
				document.exitPointerLock();
			}
		},
		isPointerLocked: function () {
			return document.pointerLockElement === NorthstarConfig.canvas;
		},
	},
};
mergeInto(LibraryManager.library, NorthstarDisplayCursor);

const NorthstarDisplayScreen = {
	$NorthstarDisplayScreen__deps: ['$NorthstarConfig', '$NorthstarOS', '$GL', 'emscripten_webgl_get_current_context'],
	$NorthstarDisplayScreen: {
		desired_size: [0, 0],
		hidpi: true,
		getPixelRatio: function () {
			return NorthstarDisplayScreen.hidpi ? window.devicePixelRatio || 1 : 1;
		},
		isFullscreen: function () {
			const elem = document.fullscreenElement || document.mozFullscreenElement
				|| document.webkitFullscreenElement || document.msFullscreenElement;
			if (elem) {
				return elem === NorthstarConfig.canvas;
			}
			// But maybe knowing the element is not supported.
			return document.fullscreen || document.mozFullScreen
				|| document.webkitIsFullscreen;
		},
		hasFullscreen: function () {
			return document.fullscreenEnabled || document.mozFullScreenEnabled
				|| document.webkitFullscreenEnabled;
		},
		requestFullscreen: function () {
			if (!NorthstarDisplayScreen.hasFullscreen()) {
				return 1;
			}
			const canvas = NorthstarConfig.canvas;
			try {
				const promise = (canvas.requestFullscreen || canvas.msRequestFullscreen
					|| canvas.mozRequestFullScreen || canvas.mozRequestFullscreen
					|| canvas.webkitRequestFullscreen
				).call(canvas);
				// Some browsers (Safari) return undefined.
				// For the standard ones, we need to catch it.
				if (promise) {
					promise.catch(function () {
						// nothing to do.
					});
				}
			} catch (e) {
				return 1;
			}
			return 0;
		},
		exitFullscreen: function () {
			if (!NorthstarDisplayScreen.isFullscreen()) {
				return 0;
			}
			try {
				const promise = document.exitFullscreen();
				if (promise) {
					promise.catch(function () {
						// nothing to do.
					});
				}
			} catch (e) {
				return 1;
			}
			return 0;
		},
		_updateGL: function () {
			const gl_context_handle = _emscripten_webgl_get_current_context();
			const gl = GL.getContext(gl_context_handle);
			if (gl) {
				GL.resizeOffscreenFramebuffer(gl);
			}
		},
		updateSize: function () {
			const isFullscreen = NorthstarDisplayScreen.isFullscreen();
			const wantsFullWindow = NorthstarConfig.canvas_resize_policy === 2;
			const noResize = NorthstarConfig.canvas_resize_policy === 0;
			const dWidth = NorthstarDisplayScreen.desired_size[0];
			const dHeight = NorthstarDisplayScreen.desired_size[1];
			const canvas = NorthstarConfig.canvas;
			let width = dWidth;
			let height = dHeight;
			if (noResize) {
				// Don't resize canvas, just update GL if needed.
				if (canvas.width !== width || canvas.height !== height) {
					NorthstarDisplayScreen.desired_size = [canvas.width, canvas.height];
					NorthstarDisplayScreen._updateGL();
					return 1;
				}
				return 0;
			}
			const scale = NorthstarDisplayScreen.getPixelRatio();
			if (isFullscreen || wantsFullWindow) {
				// We need to match screen size.
				width = Math.floor(window.innerWidth * scale);
				height = Math.floor(window.innerHeight * scale);
			}
			const csw = `${Math.floor(width / scale)}px`;
			const csh = `${Math.floor(height / scale)}px`;
			if (canvas.style.width !== csw || canvas.style.height !== csh || canvas.width !== width || canvas.height !== height) {
				// Size doesn't match.
				// Resize canvas, set correct CSS pixel size, update GL.
				canvas.width = width;
				canvas.height = height;
				canvas.style.width = csw;
				canvas.style.height = csh;
				NorthstarDisplayScreen._updateGL();
				return 1;
			}
			return 0;
		},
	},
};
mergeInto(LibraryManager.library, NorthstarDisplayScreen);

/**
 * Display server interface.
 *
 * Exposes all the functions needed by DisplayServer implementation.
 */
const NorthstarDisplay = {
	$NorthstarDisplay__deps: ['$NorthstarConfig', '$NorthstarRuntime', '$NorthstarDisplayCursor', '$NorthstarEventListeners', '$NorthstarDisplayScreen', '$NorthstarDisplayVK'],
	$NorthstarDisplay: {
		window_icon: '',
		getDPI: function () {
			// devicePixelRatio is given in dppx
			// https://drafts.csswg.org/css-values/#resolution
			// > due to the 1:96 fixed ratio of CSS *in* to CSS *px*, 1dppx is equivalent to 96dpi.
			const dpi = Math.round(window.devicePixelRatio * 96);
			return dpi >= 96 ? dpi : 96;
		},
	},

	northstar_js_display_is_swap_ok_cancel__proxy: 'sync',
	northstar_js_display_is_swap_ok_cancel__sig: 'i',
	northstar_js_display_is_swap_ok_cancel: function () {
		const win = (['Windows', 'Win64', 'Win32', 'WinCE']);
		const plat = navigator.platform || '';
		if (win.indexOf(plat) !== -1) {
			return 1;
		}
		return 0;
	},

	northstar_js_tts_is_speaking__proxy: 'sync',
	northstar_js_tts_is_speaking__sig: 'i',
	northstar_js_tts_is_speaking: function () {
		return window.speechSynthesis.speaking;
	},

	northstar_js_tts_is_paused__proxy: 'sync',
	northstar_js_tts_is_paused__sig: 'i',
	northstar_js_tts_is_paused: function () {
		return window.speechSynthesis.paused;
	},

	northstar_js_tts_get_voices__proxy: 'sync',
	northstar_js_tts_get_voices__sig: 'vi',
	northstar_js_tts_get_voices: function (p_callback) {
		const func = NorthstarRuntime.get_func(p_callback);
		try {
			const arr = [];
			const voices = window.speechSynthesis.getVoices();
			for (let i = 0; i < voices.length; i++) {
				arr.push(`${voices[i].lang};${voices[i].name}`);
			}
			const c_ptr = NorthstarRuntime.allocStringArray(arr);
			func(arr.length, c_ptr);
			NorthstarRuntime.freeStringArray(c_ptr, arr.length);
		} catch (e) {
			// Fail graciously.
		}
	},

	northstar_js_tts_speak__proxy: 'sync',
	northstar_js_tts_speak__sig: 'viiiffii',
	northstar_js_tts_speak: function (p_text, p_voice, p_volume, p_pitch, p_rate, p_utterance_id, p_callback) {
		const func = NorthstarRuntime.get_func(p_callback);

		function listener_end(evt) {
			evt.currentTarget.cb(1 /* DisplayServerEnums::TTS_UTTERANCE_ENDED */, evt.currentTarget.id, 0);
		}

		function listener_start(evt) {
			evt.currentTarget.cb(0 /* DisplayServerEnums::TTS_UTTERANCE_STARTED */, evt.currentTarget.id, 0);
		}

		function listener_error(evt) {
			evt.currentTarget.cb(2 /* DisplayServerEnums::TTS_UTTERANCE_CANCELED */, evt.currentTarget.id, 0);
		}

		function listener_bound(evt) {
			evt.currentTarget.cb(3 /* DisplayServerEnums::TTS_UTTERANCE_BOUNDARY */, evt.currentTarget.id, evt.charIndex);
		}

		const utterance = new SpeechSynthesisUtterance(NorthstarRuntime.parseString(p_text));
		utterance.rate = p_rate;
		utterance.pitch = p_pitch;
		utterance.volume = p_volume / 100.0;
		utterance.addEventListener('end', listener_end);
		utterance.addEventListener('start', listener_start);
		utterance.addEventListener('error', listener_error);
		utterance.addEventListener('boundary', listener_bound);
		utterance.id = p_utterance_id;
		utterance.cb = func;
		const voice = NorthstarRuntime.parseString(p_voice);
		const voices = window.speechSynthesis.getVoices();
		for (let i = 0; i < voices.length; i++) {
			if (voices[i].name === voice) {
				utterance.voice = voices[i];
				break;
			}
		}
		window.speechSynthesis.resume();
		window.speechSynthesis.speak(utterance);
	},

	northstar_js_tts_pause__proxy: 'sync',
	northstar_js_tts_pause__sig: 'v',
	northstar_js_tts_pause: function () {
		window.speechSynthesis.pause();
	},

	northstar_js_tts_resume__proxy: 'sync',
	northstar_js_tts_resume__sig: 'v',
	northstar_js_tts_resume: function () {
		window.speechSynthesis.resume();
	},

	northstar_js_tts_stop__proxy: 'sync',
	northstar_js_tts_stop__sig: 'v',
	northstar_js_tts_stop: function () {
		window.speechSynthesis.cancel();
		window.speechSynthesis.resume();
	},

	northstar_js_display_alert__proxy: 'sync',
	northstar_js_display_alert__sig: 'vi',
	northstar_js_display_alert: function (p_text) {
		window.alert(NorthstarRuntime.parseString(p_text)); // eslint-disable-line no-alert
	},

	northstar_js_display_screen_dpi_get__proxy: 'sync',
	northstar_js_display_screen_dpi_get__sig: 'i',
	northstar_js_display_screen_dpi_get: function () {
		return NorthstarDisplay.getDPI();
	},

	northstar_js_display_pixel_ratio_get__proxy: 'sync',
	northstar_js_display_pixel_ratio_get__sig: 'f',
	northstar_js_display_pixel_ratio_get: function () {
		return NorthstarDisplayScreen.getPixelRatio();
	},

	northstar_js_display_fullscreen_request__proxy: 'sync',
	northstar_js_display_fullscreen_request__sig: 'i',
	northstar_js_display_fullscreen_request: function () {
		return NorthstarDisplayScreen.requestFullscreen();
	},

	northstar_js_display_fullscreen_exit__proxy: 'sync',
	northstar_js_display_fullscreen_exit__sig: 'i',
	northstar_js_display_fullscreen_exit: function () {
		return NorthstarDisplayScreen.exitFullscreen();
	},

	northstar_js_display_desired_size_set__proxy: 'sync',
	northstar_js_display_desired_size_set__sig: 'vii',
	northstar_js_display_desired_size_set: function (width, height) {
		NorthstarDisplayScreen.desired_size = [width, height];
		NorthstarDisplayScreen.updateSize();
	},

	northstar_js_display_size_update__proxy: 'sync',
	northstar_js_display_size_update__sig: 'i',
	northstar_js_display_size_update: function () {
		const updated = NorthstarDisplayScreen.updateSize();
		if (updated) {
			NorthstarDisplayVK.updateSize();
		}
		return updated;
	},

	northstar_js_display_screen_size_get__proxy: 'sync',
	northstar_js_display_screen_size_get__sig: 'vii',
	northstar_js_display_screen_size_get: function (width, height) {
		const scale = NorthstarDisplayScreen.getPixelRatio();
		NorthstarRuntime.setHeapValue(width, window.screen.width * scale, 'i32');
		NorthstarRuntime.setHeapValue(height, window.screen.height * scale, 'i32');
	},

	northstar_js_display_window_size_get__proxy: 'sync',
	northstar_js_display_window_size_get__sig: 'vii',
	northstar_js_display_window_size_get: function (p_width, p_height) {
		NorthstarRuntime.setHeapValue(p_width, NorthstarConfig.canvas.width, 'i32');
		NorthstarRuntime.setHeapValue(p_height, NorthstarConfig.canvas.height, 'i32');
	},

	northstar_js_display_has_webgl__proxy: 'sync',
	northstar_js_display_has_webgl__sig: 'ii',
	northstar_js_display_has_webgl: function (p_version) {
		if (p_version !== 1 && p_version !== 2) {
			return false;
		}
		try {
			return !!document.createElement('canvas').getContext(p_version === 2 ? 'webgl2' : 'webgl');
		} catch (e) { /* Not available */ }
		return false;
	},

	/*
	 * Canvas
	 */
	northstar_js_display_canvas_focus__proxy: 'sync',
	northstar_js_display_canvas_focus__sig: 'v',
	northstar_js_display_canvas_focus: function () {
		NorthstarConfig.canvas.focus();
	},

	northstar_js_display_canvas_is_focused__proxy: 'sync',
	northstar_js_display_canvas_is_focused__sig: 'i',
	northstar_js_display_canvas_is_focused: function () {
		return document.activeElement === NorthstarConfig.canvas;
	},

	/*
	 * Touchscreen
	 */
	northstar_js_display_touchscreen_is_available__proxy: 'sync',
	northstar_js_display_touchscreen_is_available__sig: 'i',
	northstar_js_display_touchscreen_is_available: function () {
		return 'ontouchstart' in window;
	},

	/*
	 * Clipboard
	 */
	northstar_js_display_clipboard_set__proxy: 'sync',
	northstar_js_display_clipboard_set__sig: 'ii',
	northstar_js_display_clipboard_set: function (p_text) {
		const text = NorthstarRuntime.parseString(p_text);
		if (!navigator.clipboard || !navigator.clipboard.writeText) {
			return 1;
		}
		navigator.clipboard.writeText(text).catch(function (e) {
			// Setting OS clipboard is only possible from an input callback.
			NorthstarRuntime.error('Setting OS clipboard is only possible from an input callback for the Web platform. Exception:', e);
		});
		return 0;
	},

	northstar_js_display_clipboard_get__proxy: 'sync',
	northstar_js_display_clipboard_get__sig: 'ii',
	northstar_js_display_clipboard_get: function (callback) {
		const func = NorthstarRuntime.get_func(callback);
		try {
			navigator.clipboard.readText().then(function (result) {
				const ptr = NorthstarRuntime.allocString(result);
				func(ptr);
				NorthstarRuntime.free(ptr);
			}).catch(function (e) {
				// Fail graciously.
			});
		} catch (e) {
			// Fail graciously.
		}
	},

	/*
	 * Window
	 */
	northstar_js_display_window_title_set__proxy: 'sync',
	northstar_js_display_window_title_set__sig: 'vi',
	northstar_js_display_window_title_set: function (p_data) {
		document.title = NorthstarRuntime.parseString(p_data);
	},

	northstar_js_display_window_icon_set__proxy: 'sync',
	northstar_js_display_window_icon_set__sig: 'vii',
	northstar_js_display_window_icon_set: function (p_ptr, p_len) {
		let link = document.getElementById('-gd-engine-icon');
		const old_icon = NorthstarDisplay.window_icon;
		if (p_ptr) {
			if (link === null) {
				link = document.createElement('link');
				link.rel = 'icon';
				link.id = '-gd-engine-icon';
				document.head.appendChild(link);
			}
			const png = new Blob([NorthstarRuntime.heapSlice(HEAPU8, p_ptr, p_len)], { type: 'image/png' });
			NorthstarDisplay.window_icon = URL.createObjectURL(png);
			link.href = NorthstarDisplay.window_icon;
		} else {
			if (link) {
				link.remove();
			}
			NorthstarDisplay.window_icon = null;
		}
		if (old_icon) {
			URL.revokeObjectURL(old_icon);
		}
	},

	/*
	 * Cursor
	 */
	northstar_js_display_cursor_set_visible__proxy: 'sync',
	northstar_js_display_cursor_set_visible__sig: 'vi',
	northstar_js_display_cursor_set_visible: function (p_visible) {
		const visible = p_visible !== 0;
		if (visible === NorthstarDisplayCursor.visible) {
			return;
		}
		NorthstarDisplayCursor.visible = visible;
		if (visible) {
			NorthstarDisplayCursor.set_shape(NorthstarDisplayCursor.shape);
		} else {
			NorthstarDisplayCursor.set_style('none');
		}
	},

	northstar_js_display_cursor_is_hidden__proxy: 'sync',
	northstar_js_display_cursor_is_hidden__sig: 'i',
	northstar_js_display_cursor_is_hidden: function () {
		return !NorthstarDisplayCursor.visible;
	},

	northstar_js_display_cursor_set_shape__proxy: 'sync',
	northstar_js_display_cursor_set_shape__sig: 'vi',
	northstar_js_display_cursor_set_shape: function (p_string) {
		NorthstarDisplayCursor.set_shape(NorthstarRuntime.parseString(p_string));
	},

	northstar_js_display_cursor_set_custom_shape__proxy: 'sync',
	northstar_js_display_cursor_set_custom_shape__sig: 'viiiii',
	northstar_js_display_cursor_set_custom_shape: function (p_shape, p_ptr, p_len, p_hotspot_x, p_hotspot_y) {
		const shape = NorthstarRuntime.parseString(p_shape);
		const old_shape = NorthstarDisplayCursor.cursors[shape];
		if (p_len > 0) {
			const png = new Blob([NorthstarRuntime.heapSlice(HEAPU8, p_ptr, p_len)], { type: 'image/png' });
			const url = URL.createObjectURL(png);
			NorthstarDisplayCursor.cursors[shape] = {
				url: url,
				x: p_hotspot_x,
				y: p_hotspot_y,
			};
		} else {
			delete NorthstarDisplayCursor.cursors[shape];
		}
		if (shape === NorthstarDisplayCursor.shape) {
			NorthstarDisplayCursor.set_shape(NorthstarDisplayCursor.shape);
		}
		if (old_shape) {
			URL.revokeObjectURL(old_shape.url);
		}
	},

	northstar_js_display_cursor_lock_set__proxy: 'sync',
	northstar_js_display_cursor_lock_set__sig: 'vi',
	northstar_js_display_cursor_lock_set: function (p_lock) {
		if (p_lock) {
			NorthstarDisplayCursor.lockPointer();
		} else {
			NorthstarDisplayCursor.releasePointer();
		}
	},

	northstar_js_display_cursor_is_locked__proxy: 'sync',
	northstar_js_display_cursor_is_locked__sig: 'i',
	northstar_js_display_cursor_is_locked: function () {
		return NorthstarDisplayCursor.isPointerLocked() ? 1 : 0;
	},

	/*
	 * Listeners
	 */
	northstar_js_display_fullscreen_cb__proxy: 'sync',
	northstar_js_display_fullscreen_cb__sig: 'vi',
	northstar_js_display_fullscreen_cb: function (callback) {
		const canvas = NorthstarConfig.canvas;
		const func = NorthstarRuntime.get_func(callback);
		function change_cb(evt) {
			if (evt.target === canvas) {
				func(NorthstarDisplayScreen.isFullscreen());
			}
		}
		NorthstarEventListeners.add(document, 'fullscreenchange', change_cb, false);
		NorthstarEventListeners.add(document, 'mozfullscreenchange', change_cb, false);
		NorthstarEventListeners.add(document, 'webkitfullscreenchange', change_cb, false);
	},

	northstar_js_display_window_blur_cb__proxy: 'sync',
	northstar_js_display_window_blur_cb__sig: 'vi',
	northstar_js_display_window_blur_cb: function (callback) {
		const func = NorthstarRuntime.get_func(callback);
		NorthstarEventListeners.add(window, 'blur', function () {
			func();
		}, false);
	},

	northstar_js_display_notification_cb__proxy: 'sync',
	northstar_js_display_notification_cb__sig: 'viiiii',
	northstar_js_display_notification_cb: function (callback, p_enter, p_exit, p_in, p_out) {
		const canvas = NorthstarConfig.canvas;
		const func = NorthstarRuntime.get_func(callback);
		const notif = [p_enter, p_exit, p_in, p_out];
		['mouseover', 'mouseleave', 'focus', 'blur'].forEach(function (evt_name, idx) {
			NorthstarEventListeners.add(canvas, evt_name, function () {
				func(notif[idx]);
			}, true);
		});
	},

	northstar_js_display_setup_canvas__proxy: 'sync',
	northstar_js_display_setup_canvas__sig: 'viiii',
	northstar_js_display_setup_canvas: function (p_width, p_height, p_fullscreen, p_hidpi) {
		const canvas = NorthstarConfig.canvas;
		NorthstarEventListeners.add(canvas, 'contextmenu', function (ev) {
			ev.preventDefault();
		}, false);
		NorthstarEventListeners.add(canvas, 'webglcontextlost', function (ev) {
			alert('WebGL context lost, please reload the page'); // eslint-disable-line no-alert
			ev.preventDefault();
		}, false);
		NorthstarDisplayScreen.hidpi = !!p_hidpi;
		switch (NorthstarConfig.canvas_resize_policy) {
		case 0: // None
			NorthstarDisplayScreen.desired_size = [canvas.width, canvas.height];
			break;
		case 1: // Project
			NorthstarDisplayScreen.desired_size = [p_width, p_height];
			break;
		default: // Full window
			// Ensure we display in the right place, the size will be handled by updateSize
			canvas.style.position = 'absolute';
			canvas.style.top = 0;
			canvas.style.left = 0;
			break;
		}
		NorthstarDisplayScreen.updateSize();
		if (p_fullscreen) {
			NorthstarDisplayScreen.requestFullscreen();
		}
	},

	/*
	 * Virtual Keyboard
	 */
	northstar_js_display_vk_show__proxy: 'sync',
	northstar_js_display_vk_show__sig: 'viiii',
	northstar_js_display_vk_show: function (p_text, p_type, p_start, p_end) {
		const text = NorthstarRuntime.parseString(p_text);
		const start = p_start > 0 ? p_start : 0;
		const end = p_end > 0 ? p_end : start;
		NorthstarDisplayVK.show(text, p_type, start, end);
	},

	northstar_js_display_vk_hide__proxy: 'sync',
	northstar_js_display_vk_hide__sig: 'v',
	northstar_js_display_vk_hide: function () {
		NorthstarDisplayVK.hide();
	},

	northstar_js_display_vk_available__proxy: 'sync',
	northstar_js_display_vk_available__sig: 'i',
	northstar_js_display_vk_available: function () {
		return NorthstarDisplayVK.available();
	},

	northstar_js_display_tts_available__proxy: 'sync',
	northstar_js_display_tts_available__sig: 'i',
	northstar_js_display_tts_available: function () {
		return 'speechSynthesis' in window;
	},

	northstar_js_display_vk_cb__proxy: 'sync',
	northstar_js_display_vk_cb__sig: 'vi',
	northstar_js_display_vk_cb: function (p_input_cb) {
		const input_cb = NorthstarRuntime.get_func(p_input_cb);
		if (NorthstarDisplayVK.available()) {
			NorthstarDisplayVK.init(input_cb);
		}
	},
};

autoAddDeps(NorthstarDisplay, '$NorthstarDisplay');
mergeInto(LibraryManager.library, NorthstarDisplay);

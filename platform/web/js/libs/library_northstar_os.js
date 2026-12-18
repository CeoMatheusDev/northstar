/**************************************************************************/
/*  library_northstar_os.js                                                   */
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

const IDHandler = {
	$IDHandler: {
		_last_id: 0,
		_references: {},

		get: function (p_id) {
			return IDHandler._references[p_id];
		},

		add: function (p_data) {
			const id = ++IDHandler._last_id;
			IDHandler._references[id] = p_data;
			return id;
		},

		remove: function (p_id) {
			delete IDHandler._references[p_id];
		},
	},
};

autoAddDeps(IDHandler, '$IDHandler');
mergeInto(LibraryManager.library, IDHandler);

const NorthstarConfig = {
	$NorthstarConfig__postset: 'Module["initConfig"] = NorthstarConfig.init_config;',
	$NorthstarConfig__deps: ['$NorthstarRuntime'],
	$NorthstarConfig: {
		canvas: null,
		locale: 'en',
		canvas_resize_policy: 2, // Adaptive
		virtual_keyboard: false,
		northstar_pool_size: 4,
		debug_port: null,
		on_execute: null,
		on_terminate_pid: null,
		on_exit: null,
		pid: 0,

		init_config: function (p_opts) {
			NorthstarConfig.canvas_resize_policy = p_opts['canvasResizePolicy'];
			NorthstarConfig.canvas = p_opts['canvas'];
			NorthstarConfig.locale = p_opts['locale'] || NorthstarConfig.locale;
			NorthstarConfig.virtual_keyboard = p_opts['virtualKeyboard'];
			NorthstarConfig.northstar_pool_size = p_opts['northstarPoolSize'];
			NorthstarConfig.debug_port = p_opts['debugPort'];
			NorthstarConfig.pid = p_opts['pid'];
			NorthstarConfig.on_execute = p_opts['onExecute'];
			NorthstarConfig.on_terminate_pid = p_opts['onTerminatePID'];
			NorthstarConfig.on_exit = p_opts['onExit'];
			if (p_opts['focusCanvas']) {
				NorthstarConfig.canvas.focus();
			}
		},

		locate_file: function (file) {
			return Module['locateFile'](file);
		},

		clear: function () {
			NorthstarConfig.canvas = null;
			NorthstarConfig.locale = 'en';
			NorthstarConfig.canvas_resize_policy = 2;
			NorthstarConfig.virtual_keyboard = false;
			NorthstarConfig.debug_port = null;
			NorthstarConfig.on_execute = null;
			NorthstarConfig.on_exit = null;
		},
	},

	northstar_js_config_pid_get__proxy: 'sync',
	northstar_js_config_pid_get__sig: 'i',
	northstar_js_config_pid_get: function () {
		return NorthstarConfig.pid;
	},

	northstar_js_config_canvas_id_get__proxy: 'sync',
	northstar_js_config_canvas_id_get__sig: 'vii',
	northstar_js_config_canvas_id_get: function (p_ptr, p_ptr_max) {
		NorthstarRuntime.stringToHeap(`#${NorthstarConfig.canvas.id}`, p_ptr, p_ptr_max);
	},

	northstar_js_config_locale_get__proxy: 'sync',
	northstar_js_config_locale_get__sig: 'vii',
	northstar_js_config_locale_get: function (p_ptr, p_ptr_max) {
		NorthstarRuntime.stringToHeap(NorthstarConfig.locale, p_ptr, p_ptr_max);
	},
};

autoAddDeps(NorthstarConfig, '$NorthstarConfig');
mergeInto(LibraryManager.library, NorthstarConfig);

const NorthstarFS = {
	$NorthstarFS__deps: ['$FS', '$IDBFS', '$NorthstarRuntime'],
	$NorthstarFS__postset: [
		'Module["initFS"] = NorthstarFS.init;',
		'Module["copyToFS"] = NorthstarFS.copy_to_fs;',
	].join(''),
	$NorthstarFS: {
		// ERRNO_CODES works every odd version of emscripten, but this will break too eventually.
		ENOENT: 44,
		_idbfs: false,
		_syncing: false,
		_mount_points: [],

		is_persistent: function () {
			return NorthstarFS._idbfs ? 1 : 0;
		},

		// Initialize northstar file system, setting up persistent paths.
		// Returns a promise that resolves when the FS is ready.
		// We keep track of mount_points, so that we can properly close the IDBFS
		// since emscripten is not doing it by itself. (emscripten GH#12516).
		init: function (persistentPaths) {
			NorthstarFS._idbfs = false;
			if (!Array.isArray(persistentPaths)) {
				return Promise.reject(new Error('Persistent paths must be an array'));
			}
			if (!persistentPaths.length) {
				return Promise.resolve();
			}
			NorthstarFS._mount_points = persistentPaths.slice();

			function createRecursive(dir) {
				try {
					FS.stat(dir);
				} catch (e) {
					if (e.errno !== NorthstarFS.ENOENT) {
						// Let mkdirTree throw in case, we cannot trust the above check.
						NorthstarRuntime.error(e);
					}
					FS.mkdirTree(dir);
				}
			}

			NorthstarFS._mount_points.forEach(function (path) {
				createRecursive(path);
				FS.mount(IDBFS, {}, path);
			});
			return new Promise(function (resolve, reject) {
				FS.syncfs(true, function (err) {
					if (err) {
						NorthstarFS._mount_points = [];
						NorthstarFS._idbfs = false;
						NorthstarRuntime.print(`IndexedDB not available: ${err.message}`);
					} else {
						NorthstarFS._idbfs = true;
					}
					resolve(err);
				});
			});
		},

		// Deinit northstar file system, making sure to unmount file systems, and close IDBFS(s).
		deinit: function () {
			NorthstarFS._mount_points.forEach(function (path) {
				try {
					FS.unmount(path);
				} catch (e) {
					NorthstarRuntime.print('Already unmounted', e);
				}
				if (NorthstarFS._idbfs && IDBFS.dbs[path]) {
					IDBFS.dbs[path].close();
					delete IDBFS.dbs[path];
				}
			});
			NorthstarFS._mount_points = [];
			NorthstarFS._idbfs = false;
			NorthstarFS._syncing = false;
		},

		sync: function () {
			if (NorthstarFS._syncing) {
				NorthstarRuntime.error('Already syncing!');
				return Promise.resolve();
			}
			NorthstarFS._syncing = true;
			return new Promise(function (resolve, reject) {
				FS.syncfs(false, function (error) {
					if (error) {
						NorthstarRuntime.error(`Failed to save IDB file system: ${error.message}`);
					}
					NorthstarFS._syncing = false;
					resolve(error);
				});
			});
		},

		// Copies a buffer to the internal file system. Creating directories recursively.
		copy_to_fs: function (path, buffer) {
			const idx = path.lastIndexOf('/');
			let dir = '/';
			if (idx > 0) {
				dir = path.slice(0, idx);
			}
			try {
				FS.stat(dir);
			} catch (e) {
				if (e.errno !== NorthstarFS.ENOENT) {
					// Let mkdirTree throw in case, we cannot trust the above check.
					NorthstarRuntime.error(e);
				}
				FS.mkdirTree(dir);
			}
			FS.writeFile(path, new Uint8Array(buffer));
		},
	},
};
mergeInto(LibraryManager.library, NorthstarFS);

const NorthstarOS = {
	$NorthstarOS__deps: ['$NorthstarRuntime', '$NorthstarConfig', '$NorthstarFS'],
	$NorthstarOS__postset: [
		'Module["request_quit"] = function() { NorthstarOS.request_quit() };',
		'Module["force_quit"] = function(code) { _emscripten_force_exit(code ?? 1) };',
		'Module["onExit"] = NorthstarOS.cleanup;',
		'NorthstarOS._fs_sync_promise = Promise.resolve();',
	].join(''),
	$NorthstarOS: {
		request_quit: function () {},
		_async_cbs: [],
		_fs_sync_promise: null,

		atexit: function (p_promise_cb) {
			NorthstarOS._async_cbs.push(p_promise_cb);
		},

		cleanup: function (exit_code) {
			const cb = NorthstarConfig.on_exit;
			NorthstarFS.deinit();
			NorthstarConfig.clear();
			if (cb) {
				cb(exit_code);
			}
		},

		finish_async: function (callback) {
			NorthstarOS._fs_sync_promise.then(function (err) {
				const promises = [];
				NorthstarOS._async_cbs.forEach(function (cb) {
					promises.push(new Promise(cb));
				});
				return Promise.all(promises);
			}).then(function () {
				return NorthstarFS.sync(); // Final FS sync.
			}).then(function (err) {
				// Always deferred.
				setTimeout(function () {
					callback();
				}, 0);
			});
		},
	},

	northstar_js_os_finish_async__proxy: 'sync',
	northstar_js_os_finish_async__sig: 'vi',
	northstar_js_os_finish_async: function (p_callback) {
		const func = NorthstarRuntime.get_func(p_callback);
		NorthstarOS.finish_async(func);
	},

	northstar_js_os_request_quit_cb__proxy: 'sync',
	northstar_js_os_request_quit_cb__sig: 'vi',
	northstar_js_os_request_quit_cb: function (p_callback) {
		NorthstarOS.request_quit = NorthstarRuntime.get_func(p_callback);
	},

	northstar_js_os_fs_is_persistent__proxy: 'sync',
	northstar_js_os_fs_is_persistent__sig: 'i',
	northstar_js_os_fs_is_persistent: function () {
		return NorthstarFS.is_persistent();
	},

	northstar_js_os_fs_sync__proxy: 'sync',
	northstar_js_os_fs_sync__sig: 'vi',
	northstar_js_os_fs_sync: function (callback) {
		const func = NorthstarRuntime.get_func(callback);
		NorthstarOS._fs_sync_promise = NorthstarFS.sync();
		NorthstarOS._fs_sync_promise.then(function (err) {
			func();
		});
	},

	northstar_js_os_has_feature__proxy: 'sync',
	northstar_js_os_has_feature__sig: 'ii',
	northstar_js_os_has_feature: function (p_ftr) {
		const ftr = NorthstarRuntime.parseString(p_ftr);
		const ua = navigator.userAgent;
		if (ftr === 'web_macos') {
			return (ua.indexOf('Mac') !== -1) ? 1 : 0;
		}
		if (ftr === 'web_windows') {
			return (ua.indexOf('Windows') !== -1) ? 1 : 0;
		}
		if (ftr === 'web_android') {
			return (ua.indexOf('Android') !== -1) ? 1 : 0;
		}
		if (ftr === 'web_ios') {
			return ((ua.indexOf('iPhone') !== -1) || (ua.indexOf('iPad') !== -1) || (ua.indexOf('iPod') !== -1)) ? 1 : 0;
		}
		if (ftr === 'web_linuxbsd') {
			return ((ua.indexOf('CrOS') !== -1) || (ua.indexOf('BSD') !== -1) || (ua.indexOf('Linux') !== -1) || (ua.indexOf('X11') !== -1)) ? 1 : 0;
		}
		return 0;
	},

	northstar_js_os_execute__proxy: 'sync',
	northstar_js_os_execute__sig: 'ipp',
	northstar_js_os_execute: function (p_path, p_args) {
		const path = NorthstarRuntime.parseString(p_path);
		const json_args = NorthstarRuntime.parseString(p_args);
		const args = JSON.parse(json_args);
		if (NorthstarConfig.on_execute) {
			return NorthstarConfig.on_execute(path, args) ?? 0;
		}
		return -1;
	},

	northstar_js_os_kill__proxy: 'sync',
	northstar_js_os_kill__sig: 'ii',
	northstar_js_os_kill: function (p_pid) {
		if (!NorthstarConfig.on_terminate_pid) {
			return -1;
		}
		NorthstarConfig.on_terminate_pid(p_pid);
		return 0;
	},

	northstar_js_os_shell_open__proxy: 'sync',
	northstar_js_os_shell_open__sig: 'vi',
	northstar_js_os_shell_open: function (p_uri) {
		window.open(NorthstarRuntime.parseString(p_uri), '_blank');
	},

	northstar_js_os_hw_concurrency_get__proxy: 'sync',
	northstar_js_os_hw_concurrency_get__sig: 'i',
	northstar_js_os_hw_concurrency_get: function () {
		// TODO Northstar core needs fixing to avoid spawning too many threads (> 24).
		const concurrency = navigator.hardwareConcurrency || 1;
		return concurrency < 2 ? concurrency : 2;
	},

	northstar_js_os_thread_pool_size_get__proxy: 'sync',
	northstar_js_os_thread_pool_size_get__sig: 'i',
	northstar_js_os_thread_pool_size_get: function () {
		if (typeof PThread === 'undefined') {
			// Threads aren't supported, so default to `1`.
			return 1;
		}

		return NorthstarConfig.northstar_pool_size;
	},

	northstar_js_os_download_buffer__proxy: 'sync',
	northstar_js_os_download_buffer__sig: 'viiii',
	northstar_js_os_download_buffer: function (p_ptr, p_size, p_name, p_mime) {
		const buf = NorthstarRuntime.heapSlice(HEAP8, p_ptr, p_size);
		const name = NorthstarRuntime.parseString(p_name);
		const mime = NorthstarRuntime.parseString(p_mime);
		const blob = new Blob([buf], { type: mime });
		const url = window.URL.createObjectURL(blob);
		const a = document.createElement('a');
		a.href = url;
		a.download = name;
		a.style.display = 'none';
		document.body.appendChild(a);
		a.click();
		a.remove();
		window.URL.revokeObjectURL(url);
	},
};

autoAddDeps(NorthstarOS, '$NorthstarOS');
mergeInto(LibraryManager.library, NorthstarOS);

/*
 * Northstar event listeners.
 * Keeps track of registered event listeners so it can remove them on shutdown.
 */
const NorthstarEventListeners = {
	$NorthstarEventListeners__deps: ['$NorthstarOS'],
	$NorthstarEventListeners__postset: 'NorthstarOS.atexit(function(resolve, reject) { NorthstarEventListeners.clear(); resolve(); });',
	$NorthstarEventListeners: {
		handlers: [],

		has: function (target, event, method, capture) {
			return NorthstarEventListeners.handlers.findIndex(function (e) {
				return e.target === target && e.event === event && e.method === method && e.capture === capture;
			}) !== -1;
		},

		add: function (target, event, method, capture) {
			if (NorthstarEventListeners.has(target, event, method, capture)) {
				return;
			}
			function Handler(p_target, p_event, p_method, p_capture) {
				this.target = p_target;
				this.event = p_event;
				this.method = p_method;
				this.capture = p_capture;
			}
			NorthstarEventListeners.handlers.push(new Handler(target, event, method, capture));
			target.addEventListener(event, method, capture);
		},

		clear: function () {
			NorthstarEventListeners.handlers.forEach(function (h) {
				h.target.removeEventListener(h.event, h.method, h.capture);
			});
			NorthstarEventListeners.handlers.length = 0;
		},
	},
};
mergeInto(LibraryManager.library, NorthstarEventListeners);

const NorthstarPWA = {

	$NorthstarPWA__deps: ['$NorthstarRuntime', '$NorthstarEventListeners'],
	$NorthstarPWA: {
		hasUpdate: false,

		updateState: function (cb, reg) {
			if (!reg) {
				return;
			}
			if (!reg.active) {
				return;
			}
			if (reg.waiting) {
				NorthstarPWA.hasUpdate = true;
				cb();
			}
			NorthstarEventListeners.add(reg, 'updatefound', function () {
				const installing = reg.installing;
				NorthstarEventListeners.add(installing, 'statechange', function () {
					if (installing.state === 'installed') {
						NorthstarPWA.hasUpdate = true;
						cb();
					}
				});
			});
		},
	},

	northstar_js_pwa_cb__proxy: 'sync',
	northstar_js_pwa_cb__sig: 'vi',
	northstar_js_pwa_cb: function (p_update_cb) {
		if ('serviceWorker' in navigator) {
			try {
				const cb = NorthstarRuntime.get_func(p_update_cb);
				navigator.serviceWorker.getRegistration().then(NorthstarPWA.updateState.bind(null, cb));
			} catch (e) {
				NorthstarRuntime.error('Failed to assign PWA callback', e);
			}
		}
	},

	northstar_js_pwa_update__proxy: 'sync',
	northstar_js_pwa_update__sig: 'i',
	northstar_js_pwa_update: function () {
		if ('serviceWorker' in navigator && NorthstarPWA.hasUpdate) {
			try {
				navigator.serviceWorker.getRegistration().then(function (reg) {
					if (!reg || !reg.waiting) {
						return;
					}
					reg.waiting.postMessage('update');
				});
			} catch (e) {
				NorthstarRuntime.error(e);
				return 1;
			}
			return 0;
		}
		return 1;
	},
};

autoAddDeps(NorthstarPWA, '$NorthstarPWA');
mergeInto(LibraryManager.library, NorthstarPWA);

/**************************************************************************/
/*  library_northstar_websocket.js                                            */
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

const NorthstarWebSocket = {
	// Our socket implementation that forwards events to C++.
	$NorthstarWebSocket__deps: ['$IDHandler', '$NorthstarRuntime'],
	$NorthstarWebSocket: {
		// Connection opened, report selected protocol
		_onopen: function (p_id, callback, event) {
			const ref = IDHandler.get(p_id);
			if (!ref) {
				return; // Northstar object is gone.
			}
			const c_str = NorthstarRuntime.allocString(ref.protocol);
			callback(c_str);
			NorthstarRuntime.free(c_str);
		},

		// Message received, report content and type (UTF8 vs binary)
		_onmessage: function (p_id, callback, event) {
			const ref = IDHandler.get(p_id);
			if (!ref) {
				return; // Northstar object is gone.
			}
			let buffer;
			let is_string = 0;
			if (event.data instanceof ArrayBuffer) {
				buffer = new Uint8Array(event.data);
			} else if (event.data instanceof Blob) {
				NorthstarRuntime.error('Blob type not supported');
				return;
			} else if (typeof event.data === 'string') {
				is_string = 1;
				buffer = new TextEncoder('utf-8').encode(event.data);
			} else {
				NorthstarRuntime.error('Unknown message type');
				return;
			}
			const len = buffer.length * buffer.BYTES_PER_ELEMENT;
			const out = NorthstarRuntime.malloc(len);
			HEAPU8.set(buffer, out);
			callback(out, len, is_string);
			NorthstarRuntime.free(out);
		},

		// An error happened, 'onclose' will be called after this.
		_onerror: function (p_id, callback, event) {
			const ref = IDHandler.get(p_id);
			if (!ref) {
				return; // Northstar object is gone.
			}
			callback();
		},

		// Connection is closed, this is always fired. Report close code, reason, and clean status.
		_onclose: function (p_id, callback, event) {
			const ref = IDHandler.get(p_id);
			if (!ref) {
				return; // Northstar object is gone.
			}
			const c_str = NorthstarRuntime.allocString(event.reason);
			callback(event.code, c_str, event.wasClean ? 1 : 0);
			NorthstarRuntime.free(c_str);
		},

		// Send a message
		send: function (p_id, p_data) {
			const ref = IDHandler.get(p_id);
			if (!ref || ref.readyState !== ref.OPEN) {
				return 1; // Northstar object is gone or socket is not in a ready state.
			}
			ref.send(p_data);
			return 0;
		},

		// Get current bufferedAmount
		bufferedAmount: function (p_id) {
			const ref = IDHandler.get(p_id);
			if (!ref) {
				return 0; // Northstar object is gone.
			}
			return ref.bufferedAmount;
		},

		create: function (socket, p_on_open, p_on_message, p_on_error, p_on_close) {
			const id = IDHandler.add(socket);
			socket.onopen = NorthstarWebSocket._onopen.bind(null, id, p_on_open);
			socket.onmessage = NorthstarWebSocket._onmessage.bind(null, id, p_on_message);
			socket.onerror = NorthstarWebSocket._onerror.bind(null, id, p_on_error);
			socket.onclose = NorthstarWebSocket._onclose.bind(null, id, p_on_close);
			return id;
		},

		// Closes the JavaScript WebSocket (if not already closing) associated to a given C++ object.
		close: function (p_id, p_code, p_reason) {
			const ref = IDHandler.get(p_id);
			if (ref && ref.readyState < ref.CLOSING) {
				const code = p_code;
				const reason = p_reason;
				ref.close(code, reason);
			}
		},

		// Deletes the reference to a C++ object (closing any connected socket if necessary).
		destroy: function (p_id) {
			const ref = IDHandler.get(p_id);
			if (!ref) {
				return;
			}
			NorthstarWebSocket.close(p_id, 3001, 'destroyed');
			IDHandler.remove(p_id);
			ref.onopen = null;
			ref.onmessage = null;
			ref.onerror = null;
			ref.onclose = null;
		},
	},

	northstar_js_websocket_create__proxy: 'sync',
	northstar_js_websocket_create__sig: 'iiiiiiii',
	northstar_js_websocket_create: function (p_ref, p_url, p_proto, p_on_open, p_on_message, p_on_error, p_on_close) {
		const on_open = NorthstarRuntime.get_func(p_on_open).bind(null, p_ref);
		const on_message = NorthstarRuntime.get_func(p_on_message).bind(null, p_ref);
		const on_error = NorthstarRuntime.get_func(p_on_error).bind(null, p_ref);
		const on_close = NorthstarRuntime.get_func(p_on_close).bind(null, p_ref);
		const url = NorthstarRuntime.parseString(p_url);
		const protos = NorthstarRuntime.parseString(p_proto);
		let socket = null;
		try {
			if (protos) {
				socket = new WebSocket(url, protos.split(','));
			} else {
				socket = new WebSocket(url);
			}
		} catch (e) {
			return 0;
		}
		socket.binaryType = 'arraybuffer';
		return NorthstarWebSocket.create(socket, on_open, on_message, on_error, on_close);
	},

	northstar_js_websocket_send__proxy: 'sync',
	northstar_js_websocket_send__sig: 'iiiii',
	northstar_js_websocket_send: function (p_id, p_buf, p_buf_len, p_raw) {
		let out = NorthstarRuntime.heapSlice(HEAPU8, p_buf, p_buf_len);
		if (!p_raw) {
			out = new TextDecoder('utf-8').decode(out);
		}
		return NorthstarWebSocket.send(p_id, out);
	},

	northstar_js_websocket_buffered_amount__proxy: 'sync',
	northstar_js_websocket_buffered_amount__sig: 'ii',
	northstar_js_websocket_buffered_amount: function (p_id) {
		return NorthstarWebSocket.bufferedAmount(p_id);
	},

	northstar_js_websocket_close__proxy: 'sync',
	northstar_js_websocket_close__sig: 'viii',
	northstar_js_websocket_close: function (p_id, p_code, p_reason) {
		const code = p_code;
		const reason = NorthstarRuntime.parseString(p_reason);
		NorthstarWebSocket.close(p_id, code, reason);
	},

	northstar_js_websocket_destroy__proxy: 'sync',
	northstar_js_websocket_destroy__sig: 'vi',
	northstar_js_websocket_destroy: function (p_id) {
		NorthstarWebSocket.destroy(p_id);
	},
};

autoAddDeps(NorthstarWebSocket, '$NorthstarWebSocket');
mergeInto(LibraryManager.library, NorthstarWebSocket);

/**************************************************************************/
/*  library_northstar_editor_debugger.js                                      */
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

const NorthstarEditorDebugger = {
	$NorthstarEditorDebugger__postset: [
		'Module["add_debugger_session"] = NorthstarEditorDebugger.addSession;',
	].join(''),
	$NorthstarEditorDebugger__deps: ['$NorthstarDebugger', '$NorthstarRuntime', '$IDHandler'],
	$NorthstarEditorDebugger: {
		session_callback: null,
		addSession: function (port) {
			if (!NorthstarEditorDebugger.session_callback) {
				NorthstarRuntime.error('Editor debugger not bound.');
				return;
			}
			const id = IDHandler.add({
				port: port,
				active: true,
			});
			NorthstarEditorDebugger.session_callback(id);
		},
	},

	northstar_js_editor_debugger_cb__proxy: 'sync',
	northstar_js_editor_debugger_cb__sig: 'vp',
	northstar_js_editor_debugger_cb: function (p_cb) {
		NorthstarEditorDebugger.session_callback = p_cb ? NorthstarRuntime.get_func(p_cb) : null;
	},

	northstar_js_editor_debugger_active__proxy: 'sync',
	northstar_js_editor_debugger_active__sig: 'i',
	northstar_js_editor_debugger_active: function () {
		return NorthstarEditorDebugger.session_callback ? 1 : 0;
	},
};

autoAddDeps(NorthstarEditorDebugger, '$NorthstarEditorDebugger');
mergeInto(LibraryManager.library, NorthstarEditorDebugger);

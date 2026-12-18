/**************************************************************************/
/*  library_northstar_webmidi.js                                              */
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

const NorthstarWebMidi = {

	$NorthstarWebMidi__deps: ['$NorthstarRuntime'],
	$NorthstarWebMidi: {
		abortControllers: [],
		isListening: false,
	},

	northstar_js_webmidi_open_midi_inputs__deps: ['$NorthstarWebMidi'],
	northstar_js_webmidi_open_midi_inputs__proxy: 'sync',
	northstar_js_webmidi_open_midi_inputs__sig: 'iiii',
	northstar_js_webmidi_open_midi_inputs: function (pSetInputNamesCb, pOnMidiMessageCb, pDataBuffer, dataBufferLen) {
		if (NorthstarWebMidi.is_listening) {
			return 0; // OK
		}
		if (!navigator.requestMIDIAccess) {
			return 2; // ERR_UNAVAILABLE
		}
		const setInputNamesCb = NorthstarRuntime.get_func(pSetInputNamesCb);
		const onMidiMessageCb = NorthstarRuntime.get_func(pOnMidiMessageCb);

		NorthstarWebMidi.isListening = true;
		navigator.requestMIDIAccess().then((midi) => {
			const inputs = [...midi.inputs.values()];
			const inputNames = inputs.map((input) => input.name);

			const c_ptr = NorthstarRuntime.allocStringArray(inputNames);
			setInputNamesCb(inputNames.length, c_ptr);
			NorthstarRuntime.freeStringArray(c_ptr, inputNames.length);

			inputs.forEach((input, i) => {
				const abortController = new AbortController();
				NorthstarWebMidi.abortControllers.push(abortController);
				input.addEventListener('midimessage', (event) => {
					const status = event.data[0];
					const data = event.data.slice(1);
					const size = data.length;

					if (size > dataBufferLen) {
						throw new Error(`data too big ${size} > ${dataBufferLen}`);
					}
					HEAPU8.set(data, pDataBuffer);

					onMidiMessageCb(i, status, pDataBuffer, data.length);
				}, { signal: abortController.signal });
			});
		});

		return 0; // OK
	},

	northstar_js_webmidi_close_midi_inputs__deps: ['$NorthstarWebMidi'],
	northstar_js_webmidi_close_midi_inputs__proxy: 'sync',
	northstar_js_webmidi_close_midi_inputs__sig: 'v',
	northstar_js_webmidi_close_midi_inputs: function () {
		for (const abortController of NorthstarWebMidi.abortControllers) {
			abortController.abort();
		}
		NorthstarWebMidi.abortControllers = [];
		NorthstarWebMidi.isListening = false;
	},
};

mergeInto(LibraryManager.library, NorthstarWebMidi);

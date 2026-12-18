/**************************************************************************/
/*  dom_keys.inc                                                          */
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

#include "core/os/keyboard.h"

// See https://w3c.github.io/uievents-code/#code-value-tables
Key dom_code2northstar_scancode(EM_UTF8 const p_code[32], EM_UTF8 const p_key[32], bool p_physical) {
#define DOM2NORTHSTAR(p_str, p_northstar_code) \
	if (memcmp((const void *)p_str, (void *)(p_physical ? p_code : p_key), strlen(p_str) + 1) == 0) { \
		return Key::p_northstar_code; \
	}

	// Numpad section.
	DOM2NORTHSTAR("NumLock", NUMLOCK);
	DOM2NORTHSTAR("Numpad0", KP_0);
	DOM2NORTHSTAR("Numpad1", KP_1);
	DOM2NORTHSTAR("Numpad2", KP_2);
	DOM2NORTHSTAR("Numpad3", KP_3);
	DOM2NORTHSTAR("Numpad4", KP_4);
	DOM2NORTHSTAR("Numpad5", KP_5);
	DOM2NORTHSTAR("Numpad6", KP_6);
	DOM2NORTHSTAR("Numpad7", KP_7);
	DOM2NORTHSTAR("Numpad8", KP_8);
	DOM2NORTHSTAR("Numpad9", KP_9);
	DOM2NORTHSTAR("NumpadAdd", KP_ADD);
	DOM2NORTHSTAR("NumpadBackspace", BACKSPACE);
	DOM2NORTHSTAR("Clear", CLEAR); // NumLock on macOS.
	DOM2NORTHSTAR("NumpadClear", CLEAR);
	DOM2NORTHSTAR("NumpadClearEntry", CLEAR);
	//DOM2NORTHSTAR("NumpadComma", UNKNOWN);
	DOM2NORTHSTAR("NumpadDecimal", KP_PERIOD);
	DOM2NORTHSTAR("NumpadDivide", KP_DIVIDE);
	DOM2NORTHSTAR("NumpadEnter", KP_ENTER);
	DOM2NORTHSTAR("NumpadEqual", EQUAL);
	//DOM2NORTHSTAR("NumpadHash", UNKNOWN);
	//DOM2NORTHSTAR("NumpadMemoryAdd", UNKNOWN);
	//DOM2NORTHSTAR("NumpadMemoryClear", UNKNOWN);
	//DOM2NORTHSTAR("NumpadMemoryRecall", UNKNOWN);
	//DOM2NORTHSTAR("NumpadMemoryStore", UNKNOWN);
	//DOM2NORTHSTAR("NumpadMemorySubtract", UNKNOWN);
	DOM2NORTHSTAR("NumpadMultiply", KP_MULTIPLY);
	DOM2NORTHSTAR("NumpadParenLeft", PARENLEFT);
	DOM2NORTHSTAR("NumpadParenRight", PARENRIGHT);
	DOM2NORTHSTAR("NumpadStar", KP_MULTIPLY); // or ASTERISK ?
	DOM2NORTHSTAR("NumpadSubtract", KP_SUBTRACT);

	// Alphanumeric section.
	DOM2NORTHSTAR("Backquote", QUOTELEFT);
	DOM2NORTHSTAR("Backslash", BACKSLASH);
	DOM2NORTHSTAR("BracketLeft", BRACKETLEFT);
	DOM2NORTHSTAR("BracketRight", BRACKETRIGHT);
	DOM2NORTHSTAR("Comma", COMMA);
	DOM2NORTHSTAR("Digit0", KEY_0);
	DOM2NORTHSTAR("Digit1", KEY_1);
	DOM2NORTHSTAR("Digit2", KEY_2);
	DOM2NORTHSTAR("Digit3", KEY_3);
	DOM2NORTHSTAR("Digit4", KEY_4);
	DOM2NORTHSTAR("Digit5", KEY_5);
	DOM2NORTHSTAR("Digit6", KEY_6);
	DOM2NORTHSTAR("Digit7", KEY_7);
	DOM2NORTHSTAR("Digit8", KEY_8);
	DOM2NORTHSTAR("Digit9", KEY_9);
	DOM2NORTHSTAR("Equal", EQUAL);
	DOM2NORTHSTAR("IntlBackslash", BACKSLASH);
	//DOM2NORTHSTAR("IntlRo", UNKNOWN);
	DOM2NORTHSTAR("IntlYen", YEN);

	DOM2NORTHSTAR("KeyA", A);
	DOM2NORTHSTAR("KeyB", B);
	DOM2NORTHSTAR("KeyC", C);
	DOM2NORTHSTAR("KeyD", D);
	DOM2NORTHSTAR("KeyE", E);
	DOM2NORTHSTAR("KeyF", F);
	DOM2NORTHSTAR("KeyG", G);
	DOM2NORTHSTAR("KeyH", H);
	DOM2NORTHSTAR("KeyI", I);
	DOM2NORTHSTAR("KeyJ", J);
	DOM2NORTHSTAR("KeyK", K);
	DOM2NORTHSTAR("KeyL", L);
	DOM2NORTHSTAR("KeyM", M);
	DOM2NORTHSTAR("KeyN", N);
	DOM2NORTHSTAR("KeyO", O);
	DOM2NORTHSTAR("KeyP", P);
	DOM2NORTHSTAR("KeyQ", Q);
	DOM2NORTHSTAR("KeyR", R);
	DOM2NORTHSTAR("KeyS", S);
	DOM2NORTHSTAR("KeyT", T);
	DOM2NORTHSTAR("KeyU", U);
	DOM2NORTHSTAR("KeyV", V);
	DOM2NORTHSTAR("KeyW", W);
	DOM2NORTHSTAR("KeyX", X);
	DOM2NORTHSTAR("KeyY", Y);
	DOM2NORTHSTAR("KeyZ", Z);

	DOM2NORTHSTAR("Minus", MINUS);
	DOM2NORTHSTAR("Period", PERIOD);
	DOM2NORTHSTAR("Quote", APOSTROPHE);
	DOM2NORTHSTAR("Semicolon", SEMICOLON);
	DOM2NORTHSTAR("Slash", SLASH);

	// Functional keys in the Alphanumeric section.
	DOM2NORTHSTAR("Alt", ALT);
	DOM2NORTHSTAR("AltLeft", ALT);
	DOM2NORTHSTAR("AltRight", ALT);
	DOM2NORTHSTAR("Backspace", BACKSPACE);
	DOM2NORTHSTAR("CapsLock", CAPSLOCK);
	DOM2NORTHSTAR("ContextMenu", MENU);
	DOM2NORTHSTAR("Control", CTRL);
	DOM2NORTHSTAR("ControlLeft", CTRL);
	DOM2NORTHSTAR("ControlRight", CTRL);
	DOM2NORTHSTAR("Enter", ENTER);
	DOM2NORTHSTAR("Meta", META);
	DOM2NORTHSTAR("MetaLeft", META);
	DOM2NORTHSTAR("MetaRight", META);
	DOM2NORTHSTAR("OSLeft", META); // Command on macOS.
	DOM2NORTHSTAR("OSRight", META); // Command on macOS.
	DOM2NORTHSTAR("Shift", SHIFT);
	DOM2NORTHSTAR("ShiftLeft", SHIFT);
	DOM2NORTHSTAR("ShiftRight", SHIFT);
	DOM2NORTHSTAR("Space", SPACE);
	DOM2NORTHSTAR("Tab", TAB);

	// ControlPad section.
	DOM2NORTHSTAR("Delete", KEY_DELETE);
	DOM2NORTHSTAR("End", END);
	DOM2NORTHSTAR("Help", HELP);
	DOM2NORTHSTAR("Home", HOME);
	DOM2NORTHSTAR("Insert", INSERT);
	DOM2NORTHSTAR("PageDown", PAGEDOWN);
	DOM2NORTHSTAR("PageUp", PAGEUP);

	// ArrowPad section.
	DOM2NORTHSTAR("ArrowDown", DOWN);
	DOM2NORTHSTAR("ArrowLeft", LEFT);
	DOM2NORTHSTAR("ArrowRight", RIGHT);
	DOM2NORTHSTAR("ArrowUp", UP);

	// Function section.
	DOM2NORTHSTAR("Escape", ESCAPE);
	DOM2NORTHSTAR("F1", F1);
	DOM2NORTHSTAR("F2", F2);
	DOM2NORTHSTAR("F3", F3);
	DOM2NORTHSTAR("F4", F4);
	DOM2NORTHSTAR("F5", F5);
	DOM2NORTHSTAR("F6", F6);
	DOM2NORTHSTAR("F7", F7);
	DOM2NORTHSTAR("F8", F8);
	DOM2NORTHSTAR("F9", F9);
	DOM2NORTHSTAR("F10", F10);
	DOM2NORTHSTAR("F11", F11);
	DOM2NORTHSTAR("F12", F12);
	//DOM2NORTHSTAR("Fn", UNKNOWN); // never actually fired, but included in the standard draft.
	//DOM2NORTHSTAR("FnLock", UNKNOWN);
	DOM2NORTHSTAR("PrintScreen", PRINT);
	DOM2NORTHSTAR("ScrollLock", SCROLLLOCK);
	DOM2NORTHSTAR("Pause", PAUSE);

	// Media keys section.
	DOM2NORTHSTAR("BrowserBack", BACK);
	DOM2NORTHSTAR("BrowserFavorites", FAVORITES);
	DOM2NORTHSTAR("BrowserForward", FORWARD);
	DOM2NORTHSTAR("BrowserHome", OPENURL);
	DOM2NORTHSTAR("BrowserRefresh", REFRESH);
	DOM2NORTHSTAR("BrowserSearch", SEARCH);
	DOM2NORTHSTAR("BrowserStop", STOP);
	//DOM2NORTHSTAR("Eject", UNKNOWN);
	DOM2NORTHSTAR("LaunchApp1", LAUNCH0);
	DOM2NORTHSTAR("LaunchApp2", LAUNCH1);
	DOM2NORTHSTAR("LaunchMail", LAUNCHMAIL);
	DOM2NORTHSTAR("MediaPlayPause", MEDIAPLAY);
	DOM2NORTHSTAR("MediaSelect", LAUNCHMEDIA);
	DOM2NORTHSTAR("MediaStop", MEDIASTOP);
	DOM2NORTHSTAR("MediaTrackNext", MEDIANEXT);
	DOM2NORTHSTAR("MediaTrackPrevious", MEDIAPREVIOUS);
	//DOM2NORTHSTAR("Power", UNKNOWN);
	//DOM2NORTHSTAR("Sleep", UNKNOWN);
	DOM2NORTHSTAR("AudioVolumeDown", VOLUMEDOWN);
	DOM2NORTHSTAR("AudioVolumeMute", VOLUMEMUTE);
	DOM2NORTHSTAR("AudioVolumeUp", VOLUMEUP);
	//DOM2NORTHSTAR("WakeUp", UNKNOWN);

	// Printable ASCII.
	uint8_t b0 = (uint8_t)p_key[0];
	uint8_t b1 = (uint8_t)p_key[1];
	if (b0 >= 0x20 && b0 < 0x7F) { // ASCII.
		if (b0 > 0x60 && b0 < 0x7B) { // Lowercase ASCII.
			b0 -= 32;
		}
		return (Key)b0;
	} else if (b0 == 0xC2 && b1 == 0xA5) {
		return Key::YEN;
	} else if (b0 == 0xC2 && b1 == 0xA7) {
		return Key::SECTION;
	}

	return Key::NONE;
#undef DOM2NORTHSTAR
}

KeyLocation dom_code2northstar_key_location(EM_UTF8 const p_code[32]) {
#define DOM2NORTHSTAR(m_str, m_northstar_code) \
	if (memcmp((const void *)m_str, (void *)p_code, strlen(m_str) + 1) == 0) { \
		return KeyLocation::m_northstar_code; \
	}

	DOM2NORTHSTAR("AltLeft", LEFT);
	DOM2NORTHSTAR("AltRight", RIGHT);
	DOM2NORTHSTAR("ControlLeft", LEFT);
	DOM2NORTHSTAR("ControlRight", RIGHT);
	DOM2NORTHSTAR("MetaLeft", LEFT);
	DOM2NORTHSTAR("MetaRight", RIGHT);
	DOM2NORTHSTAR("OSLeft", LEFT);
	DOM2NORTHSTAR("OSRight", RIGHT);
	DOM2NORTHSTAR("ShiftLeft", LEFT);
	DOM2NORTHSTAR("ShiftRight", RIGHT);

	return KeyLocation::UNSPECIFIED;
#undef DOM2NORTHSTAR
}

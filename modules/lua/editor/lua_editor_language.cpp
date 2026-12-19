/**************************************************************************/
/*  lua_editor_language.cpp                                              */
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

#include "lua_editor_language.h"

#include "core/object/class_db.h"

extern "C" {
#include "lua.h"
#include "lauxlib.h"
}

Error LuaEditorLanguage::complete_code(const String &p_code, const String &p_path, Object *p_owner, List<CompletionOption> *r_options, bool &r_force, String &r_call_hint) {
	if (!r_options) {
		return ERR_INVALID_PARAMETER;
	}

	const int cursor = p_code.find(String::chr(0xFFFF));
	const int cursor_position = cursor >= 0 ? cursor : p_code.length();
	int prefix_start = cursor_position;
	while (prefix_start > 0) {
		const char32_t character = p_code[prefix_start - 1];
		if (!is_ascii_identifier_char(character)) {
			break;
		}
		prefix_start--;
	}

	const String prefix = p_code.substr(prefix_start, cursor_position - prefix_start);
	const String context = p_code.substr(0, prefix_start);
	r_force = true;
	r_call_hint.clear();

	HashSet<String> added;
	auto add_option = [&](const String &p_text, CompletionKind p_kind) {
		if (p_text.is_empty() || !p_text.begins_with(prefix) || added.has(p_text)) {
			return;
		}
		added.insert(p_text);
		r_options->push_back(CompletionOption(p_text, p_kind, CompletionLocation::LOCAL));
	};

	if (context.ends_with("self.")) {
		if (p_owner) {
			const StringName owner_class = p_owner->get_class_name();
			List<PropertyInfo> properties;
			ClassDB::get_property_list(owner_class, &properties);
			for (const PropertyInfo &property : properties) {
				if ((property.usage & (PROPERTY_USAGE_CATEGORY | PROPERTY_USAGE_GROUP | PROPERTY_USAGE_SUBGROUP)) == 0 &&
						!property.name.contains_char('/')) {
					add_option(property.name, CompletionKind::MEMBER_VARIABLE);
				}
			}

			List<MethodInfo> methods;
			ClassDB::get_method_list(owner_class, &methods);
			for (const MethodInfo &method : methods) {
				add_option(method.name, CompletionKind::FUNCTION);
			}
		}
		return OK;
	}

	static const char *keywords[] = {
		"and", "break", "do", "else", "elseif", "end", "false", "for", "function",
		"if", "in", "local", "nil", "not", "or", "repeat", "return", "then",
		"true", "until", "while", "self"
	};
	for (const char *keyword : keywords) {
		add_option(keyword, CompletionKind::KEYWORD);
	}

	static const char *globals[] = {
		"assert", "collectgarbage", "error", "getmetatable", "ipairs", "load", "next",
		"pairs", "pcall", "print", "rawequal", "rawget", "rawset", "select",
		"setmetatable", "tonumber", "tostring", "type", "unpack", "xpcall",
		"coroutine", "math", "string", "table", "Vector2", "Vector3", "Color"
	};
	for (const char *global : globals) {
		add_option(global, CompletionKind::FUNCTION);
	}

	const PackedStringArray lines = p_code.split("\n");
	for (const String &line : lines) {
		const String trimmed = line.strip_edges();
		if (!trimmed.begins_with("function ")) {
			continue;
		}
		const int open_parenthesis = trimmed.find("(");
		if (open_parenthesis > 9) {
			const String function_name = trimmed.substr(9, open_parenthesis - 9).strip_edges();
			if (!function_name.contains_char('.') && !function_name.contains_char(':')) {
				add_option(function_name, CompletionKind::FUNCTION);
			}
		}
	}
	return OK;
}

int32_t LuaEditorLanguage::find_function(const String &p_function, const String &p_code) const {
	const PackedStringArray lines = p_code.split("\n");
	for (int i = 0; i < lines.size(); i++) {
		const String line = lines[i].strip_edges();
		if (line.begins_with("function ") && line.find("(") > 0 &&
				line.substr(9, line.find("(") - 9).strip_edges() == p_function) {
			return i;
		}
	}
	return -1;
}

bool LuaEditorLanguage::validate(const String &p_code, const String &p_path, List<ScriptError> *r_errors, List<Warning> *r_warnings, List<String> *r_functions, HashSet<int> *r_safe_lines) const {
	if (r_functions) {
		const PackedStringArray lines = p_code.split("\n");
		for (const String &line : lines) {
			const String trimmed = line.strip_edges();
			if (!trimmed.begins_with("function ")) {
				continue;
			}
			const int open_parenthesis = trimmed.find("(");
			if (open_parenthesis > 0) {
				r_functions->push_back(trimmed.substr(9, open_parenthesis - 9).strip_edges());
			}
		}
	}

	lua_State *state = luaL_newstate();
	if (!state) {
		ERR_PRINT("Unable to allocate a LuaJIT state for syntax validation.");
		if (r_errors) {
			ScriptError error;
			error.path = p_path;
			error.start_line = 1;
			error.start_column = 1;
			error.end_line = 1;
			error.end_column = 1;
			error.message = "Unable to allocate a LuaJIT state for syntax validation.";
			r_errors->push_back(error);
		}
		return false;
	}
	const CharString source = p_code.utf8();
	const CharString path = p_path.utf8();
	const int result = luaL_loadbuffer(state, source.get_data(), source.length(), path.get_data());
	if (result == 0) {
		lua_close(state);
		return true;
	}

	const char *error_text = lua_tostring(state, -1);
	const String message = error_text ? String::utf8(error_text) : "Lua syntax error";
	int line_number = 1;
	int search_from = 0;
	while (search_from < message.length()) {
		const int colon = message.find(":", search_from);
		if (colon < 0) {
			break;
		}
		const int next_colon = message.find(":", colon + 1);
		if (next_colon < 0) {
			break;
		}
		const String candidate = message.substr(colon + 1, next_colon - colon - 1);
		if (candidate.is_valid_int()) {
			line_number = candidate.to_int();
			break;
		}
		search_from = colon + 1;
	}

	if (r_errors) {
		ScriptError error;
		error.path = p_path;
		error.start_line = line_number;
		error.start_column = 1;
		error.end_line = line_number;
		error.end_column = 1;
		error.message = message;
		r_errors->push_back(error);
	}
	lua_close(state);
	return false;
}

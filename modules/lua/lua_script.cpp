/**************************************************************************/
/*  lua_script.cpp                                                        */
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

#include "lua_script.h"

#include "lua_script_instance.h"
#include "lua_script_language.h"

#include "core/object/class_db.h"
#include "core/config/engine.h"

extern "C" {
#include "lua.h"
#include "lauxlib.h"
}

static String _get_function_declaration(const String &p_source, const StringName &p_function, int *r_line = nullptr) {
	const PackedStringArray lines = p_source.split("\n");
	for (int i = 0; i < lines.size(); i++) {
		const String line = lines[i].strip_edges();
		if (!line.begins_with("function ")) {
			continue;
		}

		const int open_parenthesis = line.find("(");
		if (open_parenthesis < 0 || line.substr(9, open_parenthesis - 9).strip_edges() != String(p_function)) {
			continue;
		}
		if (r_line) {
			*r_line = i;
		}
		return line;
	}
	return String();
}

void LuaScript::set_source_code(const String &p_code) {
	source_code = p_code;
	valid = false;
}

bool LuaScript::can_instantiate() const {
#ifdef TOOLS_ENABLED
	return valid && ScriptServer::is_scripting_enabled() && !Engine::get_singleton()->is_recovery_mode_hint();
#else
	return valid;
#endif
}

Error LuaScript::reload(bool p_keep_state) {
	lua_State *state = luaL_newstate();
	if (!state) {
		valid = false;
		ERR_PRINT("Unable to allocate a LuaJIT state for syntax validation.");
		return ERR_OUT_OF_MEMORY;
	}

	const CharString source_utf8 = source_code.utf8();
	const CharString script_path = get_path().utf8();
	const int result = luaL_loadbuffer(state, source_utf8.get_data(), source_utf8.length(), script_path.get_data());
	if (result != 0) {
		const char *error = lua_tostring(state, -1);
		ERR_PRINT(vformat("Lua script parse error in '%s': %s", get_path(), error ? String::utf8(error) : "unknown error"));
		valid = false;
		lua_close(state);
		return ERR_PARSE_ERROR;
	}

	valid = true;
	lua_close(state);
	return OK;
}

ScriptInstance *LuaScript::instance_create(Object *p_this) {
	if (!valid && reload() != OK) {
		return nullptr;
	}

	LuaScriptInstance *instance = memnew(LuaScriptInstance(Ref<LuaScript>(this), p_this));
	if (!instance->is_valid()) {
		memdelete(instance);
		return nullptr;
	}
	return instance;
}

bool LuaScript::has_method(const StringName &p_method) const {
	return !_get_function_declaration(source_code, p_method).is_empty();
}

MethodInfo LuaScript::get_method_info(const StringName &p_method) const {
	MethodInfo method(p_method);
	const String declaration = _get_function_declaration(source_code, p_method);
	if (declaration.is_empty()) {
		return method;
	}

	const int open_parenthesis = declaration.find("(");
	const int close_parenthesis = declaration.find(")", open_parenthesis + 1);
	if (close_parenthesis < 0) {
		return method;
	}

	const String arguments = declaration.substr(open_parenthesis + 1, close_parenthesis - open_parenthesis - 1).strip_edges();
	if (!arguments.is_empty()) {
		const PackedStringArray names = arguments.split(",");
		for (const String &argument_name : names) {
			method.arguments.push_back(PropertyInfo(Variant::NIL, argument_name.strip_edges()));
		}
	}
	return method;
}

int LuaScript::get_script_method_argument_count(const StringName &p_method, bool *r_is_valid) const {
	const bool found = has_method(p_method);
	if (r_is_valid) {
		*r_is_valid = found;
	}
	return found ? get_method_info(p_method).arguments.size() : 0;
}

void LuaScript::get_script_method_list(List<MethodInfo> *r_list) const {
	const PackedStringArray lines = source_code.split("\n");
	for (const String &line : lines) {
		const String trimmed = line.strip_edges();
		if (!trimmed.begins_with("function ")) {
			continue;
		}
		const int open_parenthesis = trimmed.find("(");
		if (open_parenthesis < 0) {
			continue;
		}
		const String method_name = trimmed.substr(9, open_parenthesis - 9).strip_edges();
		if (!method_name.is_empty() && !method_name.contains(":") && !method_name.contains(".")) {
			r_list->push_back(get_method_info(method_name));
		}
	}
}

int LuaScript::get_member_line(const StringName &p_member) const {
	int line = -1;
	(void)_get_function_declaration(source_code, p_member, &line);
	return line;
}

ScriptLanguage *LuaScript::get_language() const {
	return LuaScriptLanguage::get_singleton();
}

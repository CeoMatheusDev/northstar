/**************************************************************************/
/*  lua_script_language.cpp                                               */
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

#include "lua_script_language.h"

#include "lua_script.h"

#include "core/io/resource.h"
#include "core/object/class_db.h"

#ifdef TOOLS_ENABLED
#include "editor/lua_editor_language.h"
#include "editor/script_templates/templates.gen.h"
#endif

LuaScriptLanguage *LuaScriptLanguage::singleton = nullptr;

LuaScriptLanguage::LuaScriptLanguage() {
	ERR_FAIL_COND(singleton != nullptr);
	singleton = this;
#ifdef TOOLS_ENABLED
	editor_language = memnew(LuaEditorLanguage);
#endif
}

LuaScriptLanguage::~LuaScriptLanguage() {
#ifdef TOOLS_ENABLED
	memdelete(editor_language);
#endif
	if (singleton == this) {
		singleton = nullptr;
	}
}

Vector<String> LuaScriptLanguage::get_reserved_words() const {
	static const Vector<String> words = {
		"and", "break", "do", "else", "elseif", "end", "false", "for", "function",
		"if", "in", "local", "nil", "not", "or", "repeat", "return", "then",
		"true", "until", "while"
	};
	return words;
}

bool LuaScriptLanguage::is_control_flow_keyword(const String &p_string) const {
	return p_string == "break" || p_string == "do" || p_string == "else" || p_string == "elseif" ||
			p_string == "end" || p_string == "for" || p_string == "function" || p_string == "if" ||
			p_string == "in" || p_string == "repeat" || p_string == "return" || p_string == "then" ||
			p_string == "until" || p_string == "while";
}

Vector<String> LuaScriptLanguage::get_comment_delimiters() const {
	return Vector<String>{ "--" };
}

Vector<String> LuaScriptLanguage::get_doc_comment_delimiters() const {
	return Vector<String>{ "---" };
}

Vector<String> LuaScriptLanguage::get_string_delimiters() const {
	return Vector<String>{ "\" \"", "' '" };
}

Ref<Script> LuaScriptLanguage::make_template(const String &p_template, const String &p_class_name, const String &p_base_class_name) const {
	Ref<LuaScript> script;
	script.instantiate();
	String source = p_template.replace("_CLASS_", p_class_name).replace("_BASE_", p_base_class_name).replace("_TS_", "\t");
	script->set_source_code(source);
	script->reload();
	return script;
}

Vector<ScriptLanguage::ScriptTemplate> LuaScriptLanguage::get_built_in_templates(const StringName &p_object) {
	Vector<ScriptTemplate> templates;
#ifdef TOOLS_ENABLED
	for (int i = 0; i < TEMPLATES_ARRAY_SIZE; i++) {
		if (TEMPLATES[i].inherit == p_object || ClassDB::is_parent_class(p_object, TEMPLATES[i].inherit)) {
			templates.push_back(TEMPLATES[i]);
		}
	}
#endif
	return templates;
}

String LuaScriptLanguage::make_function(const String &, const String &p_name, const PackedStringArray &p_args) const {
	String function = "function " + p_name + "(";
	for (int i = 0; i < p_args.size(); i++) {
		if (i > 0) {
			function += ", ";
		}
		function += p_args[i];
	}
	function += ")\n\t\nend\n";
	return function;
}

void LuaScriptLanguage::reload_all_scripts() {
	List<Ref<Resource>> resources;
	ResourceCache::get_cached_resources(&resources);
	for (const Ref<Resource> &resource : resources) {
		Ref<LuaScript> script = resource;
		if (script.is_valid()) {
			script->reload();
		}
	}
}

void LuaScriptLanguage::reload_scripts(const Array &p_scripts) {
	for (int i = 0; i < p_scripts.size(); i++) {
		Ref<LuaScript> script = p_scripts[i];
		if (script.is_valid()) {
			script->reload();
		}
	}
}

void LuaScriptLanguage::reload_tool_script(const Ref<Script> &p_script) {
	Ref<LuaScript> script = p_script;
	if (script.is_valid()) {
		script->reload();
	}
}

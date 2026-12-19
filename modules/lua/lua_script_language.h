/**************************************************************************/
/*  lua_script_language.h                                                 */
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

#pragma once

#include "core/object/script_language.h"

#ifdef TOOLS_ENABLED
class EditorLanguage;
#endif

class LuaScriptLanguage : public ScriptLanguage {
	static LuaScriptLanguage *singleton;

#ifdef TOOLS_ENABLED
	EditorLanguage *editor_language = nullptr;
#endif

public:
	static LuaScriptLanguage *get_singleton() { return singleton; }

	String get_name() const override { return "LuaJIT"; }
	void init() override {}
	String get_type() const override { return "LuaScript"; }
	String get_extension() const override { return "lua"; }
	void finish() override {}

#ifdef TOOLS_ENABLED
	EditorLanguage *get_editor_language() override { return editor_language; }
#endif

	Vector<String> get_reserved_words() const override;
	bool is_control_flow_keyword(const String &p_string) const override;
	Vector<String> get_comment_delimiters() const override;
	Vector<String> get_doc_comment_delimiters() const override;
	Vector<String> get_string_delimiters() const override;
	bool is_using_templates() override { return true; }
	Ref<Script> make_template(const String &p_template, const String &p_class_name, const String &p_base_class_name) const override;
	Vector<ScriptTemplate> get_built_in_templates(const StringName &p_object) override;
	bool supports_builtin_mode() const override { return false; }
	String make_function(const String &p_class, const String &p_name, const PackedStringArray &p_args) const override;
	void add_global_constant(const StringName &p_variable, const Variant &p_value) override {}

	String debug_get_error() const override { return String(); }
	int debug_get_stack_level_count() const override { return 0; }
	int debug_get_stack_level_line(int p_level) const override { return -1; }
	String debug_get_stack_level_function(int p_level) const override { return String(); }
	String debug_get_stack_level_source(int p_level) const override { return String(); }
	void debug_get_stack_level_locals(int p_level, List<String> *r_locals, List<Variant> *r_values, int p_max_subitems = -1, int p_max_depth = -1) override {}
	void debug_get_stack_level_members(int p_level, List<String> *r_members, List<Variant> *r_values, int p_max_subitems = -1, int p_max_depth = -1) override {}
	void debug_get_globals(List<String> *r_globals, List<Variant> *r_values, int p_max_subitems = -1, int p_max_depth = -1) override {}
	String debug_parse_stack_level_expression(int p_level, const String &p_expression, int p_max_subitems = -1, int p_max_depth = -1) override { return String(); }

	void reload_all_scripts() override;
	void reload_scripts(const Array &p_scripts) override;
	void reload_tool_script(const Ref<Script> &p_script) override;
	void get_public_functions(List<MethodInfo> *r_functions) const override {}
	void get_public_constants(List<Pair<String, Variant>> *r_constants) const override {}
	void get_public_annotations(List<MethodInfo> *r_annotations) const override {}
	void profiling_start() override {}
	void profiling_stop() override {}
	void profiling_set_save_native_calls(bool p_enable) override {}
	int profiling_get_accumulated_data(ProfilingInfo *r_info_arr, int p_info_max) override { return 0; }
	int profiling_get_frame_data(ProfilingInfo *r_info_arr, int p_info_max) override { return 0; }

	LuaScriptLanguage();
	~LuaScriptLanguage() override;
};

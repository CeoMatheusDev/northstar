/**************************************************************************/
/*  register_types.cpp                                                    */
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

#include "register_types.h"

#include "lua_script.h"
#include "lua_script_language.h"

#include "core/io/file_access.h"
#include "core/io/resource_loader.h"
#include "core/io/resource_saver.h"
#include "core/object/class_db.h"

#ifdef TOOLS_ENABLED
#include "editor/editor_node.h"
#include "editor/script/script_editor_plugin.h"
#include "editor/lua_syntax_highlighter.h"
#endif

class ResourceFormatLoaderLua : public ResourceFormatLoader {
	GDSOFTCLASS(ResourceFormatLoaderLua, ResourceFormatLoader);

public:
	Ref<Resource> load(const String &p_path, const String &p_original_path = "", Error *r_error = nullptr, bool p_use_sub_threads = false, float *r_progress = nullptr, CacheMode p_cache_mode = CACHE_MODE_REUSE) override {
		Error error = OK;
		Ref<FileAccess> file = FileAccess::open(p_path, FileAccess::READ, &error);
		if (file.is_null()) {
			if (r_error) {
				*r_error = error;
			}
			return Ref<Resource>();
		}

		Ref<LuaScript> script;
		script.instantiate();
		script->set_path(p_path, true);
		script->set_source_code(file->get_as_utf8_string());
		script->reload();
		if (r_error) {
			*r_error = OK;
		}
		return script;
	}

	void get_recognized_extensions(List<String> *r_extensions) const override {
		r_extensions->push_back("lua");
	}

	bool handles_type(const String &p_type) const override {
		return p_type == "Script" || p_type == "LuaScript";
	}

	String get_resource_type(const String &p_path) const override {
		return p_path.get_extension().to_lower() == "lua" ? "LuaScript" : String();
	}
};

class ResourceFormatSaverLua : public ResourceFormatSaver {
	GDSOFTCLASS(ResourceFormatSaverLua, ResourceFormatSaver);

public:
	Error save(const Ref<Resource> &p_resource, const String &p_path, uint32_t p_flags = 0) override {
		Ref<LuaScript> script = p_resource;
		ERR_FAIL_COND_V(script.is_null(), ERR_INVALID_PARAMETER);

		Error error = OK;
		Ref<FileAccess> file = FileAccess::open(p_path, FileAccess::WRITE, &error);
		ERR_FAIL_COND_V_MSG(file.is_null(), error, vformat("Cannot save Lua script '%s'.", p_path));
		file->store_string(script->get_source_code());
		if (file->get_error() != OK && file->get_error() != ERR_FILE_EOF) {
			return ERR_CANT_CREATE;
		}
		if (ScriptServer::is_reload_scripts_on_save_enabled()) {
			LuaScriptLanguage::get_singleton()->reload_tool_script(script);
		}
		return OK;
	}

	void get_recognized_extensions(const Ref<Resource> &p_resource, List<String> *r_extensions) const override {
		if (Object::cast_to<LuaScript>(*p_resource)) {
			r_extensions->push_back("lua");
		}
	}

	bool recognize(const Ref<Resource> &p_resource) const override {
		return Object::cast_to<LuaScript>(*p_resource) != nullptr;
	}
};

static Ref<ResourceFormatLoaderLua> resource_loader_lua;
static Ref<ResourceFormatSaverLua> resource_saver_lua;

#ifdef TOOLS_ENABLED
static void _editor_init() {
	Ref<LuaSyntaxHighlighter> highlighter;
	highlighter.instantiate();
	ScriptEditor::get_singleton()->register_syntax_highlighter(highlighter);
}
#endif

void initialize_lua_module(ModuleInitializationLevel p_level) {
	if (p_level == MODULE_INITIALIZATION_LEVEL_SERVERS) {
		GDREGISTER_CLASS(LuaScript);
		ScriptServer::register_language(memnew(LuaScriptLanguage));

		resource_loader_lua.instantiate();
		ResourceLoader::add_resource_format_loader(resource_loader_lua);
		resource_saver_lua.instantiate();
		ResourceSaver::add_resource_format_saver(resource_saver_lua);

#ifdef TOOLS_ENABLED
		EditorNode::add_init_callback(_editor_init);
#endif
	}

#ifdef TOOLS_ENABLED
	if (p_level == MODULE_INITIALIZATION_LEVEL_EDITOR) {
		GDREGISTER_CLASS(LuaSyntaxHighlighter);
	}
#endif
}

void uninitialize_lua_module(ModuleInitializationLevel p_level) {
	if (p_level == MODULE_INITIALIZATION_LEVEL_SERVERS) {
		ScriptServer::unregister_language(LuaScriptLanguage::get_singleton());
		memdelete(LuaScriptLanguage::get_singleton());

		ResourceLoader::remove_resource_format_loader(resource_loader_lua);
		resource_loader_lua.unref();
		ResourceSaver::remove_resource_format_saver(resource_saver_lua);
		resource_saver_lua.unref();
	}
}

/**************************************************************************/
/*  test_lua_editor_language.h                                            */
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

#ifdef TOOLS_ENABLED

#include "../editor/lua_editor_language.h"
#include "../lua_script.h"

#include "scene/main/node.h"
#include "tests/test_macros.h"

TEST_CASE("[Lua] editor completion suggests language keywords") {
	LuaEditorLanguage language;
	List<EditorLanguage::CompletionOption> options;
	bool force = false;
	String call_hint;
	CHECK(language.complete_code(String("fun") + String::chr(0xFFFF), "", nullptr, &options, force, call_hint) == OK);

	bool found_function_keyword = false;
	for (const EditorLanguage::CompletionOption &option : options) {
		found_function_keyword |= option.display == "function";
	}
	CHECK(found_function_keyword);
	CHECK(force);
}

TEST_CASE("[Lua] editor completion suggests reflected self methods") {
	LuaEditorLanguage language;
	Node *owner = memnew(Node);
	List<EditorLanguage::CompletionOption> options;
	bool force = false;
	String call_hint;
	CHECK(language.complete_code(String("self.get_n") + String::chr(0xFFFF), "", owner, &options, force, call_hint) == OK);

	bool found_get_name = false;
	for (const EditorLanguage::CompletionOption &option : options) {
		found_get_name |= option.display == "get_name";
	}
	CHECK(found_get_name);
	memdelete(owner);
}

TEST_CASE("[Lua] script can be attached to a Node") {
	Ref<LuaScript> script;
	script.instantiate();
	script->set_source_code("function _ready() end");
	CHECK(script->reload() == OK);
	CHECK(script->is_class("Script"));
	CHECK(ClassDB::is_parent_class("LuaScript", "Script"));

	List<String> script_extensions;
	ResourceLoader::get_recognized_extensions_for_type("Script", &script_extensions);
	CHECK(script_extensions.find("lua") != nullptr);

	Node *node = memnew(Node);
	node->set_script(script);
	CHECK(node->get_script() == Variant(script));
	CHECK(node->get_script_instance() != nullptr);
	memdelete(node);
}

#endif // TOOLS_ENABLED

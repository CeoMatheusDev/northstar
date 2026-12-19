/**************************************************************************/
/*  lua_script_instance.h                                                 */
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

#include "core/object/script_instance.h"

#include "lua_script.h"

#include <atomic>
#include <mutex>

struct lua_State;

struct LuaScriptState {
	lua_State *state = nullptr;
	std::atomic_uint reference_count{ 1 };
	std::atomic_bool active{ true };
	std::recursive_mutex mutex;

	void ref() { reference_count.fetch_add(1, std::memory_order_relaxed); }
	void unref();
	~LuaScriptState();
};

extern char lua_state_context_registry_key;

class LuaScriptInstance : public ScriptInstance {
	Ref<LuaScript> script;
	ObjectID owner_id;
	lua_State *state = nullptr;
	LuaScriptState *shared_state = nullptr;
	bool valid = false;

public:
	// Lua <-> Variant conversion helpers shared with the module's Lua callbacks.
	static void _push_variant(lua_State *p_state, const Variant &p_value, int p_depth = 0);
	static bool _to_variant(lua_State *p_state, int p_index, Variant &r_value, int p_depth = 0);

	bool is_valid() const { return valid; }
	bool set(const StringName &p_name, const Variant &p_value) override;
	bool get(const StringName &p_name, Variant &r_ret) const override;
	void get_property_list(List<PropertyInfo> *r_properties) const override {}
	Variant::Type get_property_type(const StringName &p_name, bool *r_is_valid = nullptr) const override;
	void validate_property(PropertyInfo &p_property) const override {}
	bool property_can_revert(const StringName &p_name) const override { return false; }
	bool property_get_revert(const StringName &p_name, Variant &r_ret) const override { return false; }
	void get_method_list(List<MethodInfo> *r_list) const override;
	bool has_method(const StringName &p_method) const override;
	int get_method_argument_count(const StringName &p_method, bool *r_is_valid = nullptr) const override;
	Variant callp(const StringName &p_method, const Variant **p_args, int p_argcount, Callable::CallError &r_error) override;
	void notification(int p_notification, bool p_reversed = false) override;
	String to_string(bool *r_valid) override;
	Script *get_script() const override { return script.ptr(); }
	ScriptLanguage *get_language() override;
	Object *get_owner() override;
	const Variant get_rpc_config() const override { return Dictionary(); }

	LuaScriptInstance(const Ref<LuaScript> &p_script, Object *p_owner);
	~LuaScriptInstance() override;
};

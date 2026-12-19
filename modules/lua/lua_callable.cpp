/**************************************************************************/
/*  lua_callable.cpp                                                      */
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

#include "lua_callable.h"

#include "lua_script_instance.h"

#include "core/object/object.h"
#include "core/string/ustring.h"
#include "core/templates/hashfuncs.h"

#include <mutex>

extern "C" {
#include "lauxlib.h"
#include "lua.h"
}

bool LuaCallableCustom::_compare_equal(const CallableCustom *p_a, const CallableCustom *p_b) {
	const LuaCallableCustom *a = static_cast<const LuaCallableCustom *>(p_a);
	const LuaCallableCustom *b = static_cast<const LuaCallableCustom *>(p_b);
	return a->state == b->state && a->function_identity == b->function_identity;
}

bool LuaCallableCustom::_compare_less(const CallableCustom *p_a, const CallableCustom *p_b) {
	const LuaCallableCustom *a = static_cast<const LuaCallableCustom *>(p_a);
	const LuaCallableCustom *b = static_cast<const LuaCallableCustom *>(p_b);
	if (a->state != b->state) {
		return reinterpret_cast<uintptr_t>(a->state) < reinterpret_cast<uintptr_t>(b->state);
	}
	return reinterpret_cast<uintptr_t>(a->function_identity) < reinterpret_cast<uintptr_t>(b->function_identity);
}

uint32_t LuaCallableCustom::hash() const {
	return callable_hash;
}

String LuaCallableCustom::get_as_text() const {
	return vformat("LuaCallable(object=%s)", uitos(owner_id));
}

CallableCustom::CompareEqualFunc LuaCallableCustom::get_compare_equal_func() const {
	return _compare_equal;
}

CallableCustom::CompareLessFunc LuaCallableCustom::get_compare_less_func() const {
	return _compare_less;
}

ObjectID LuaCallableCustom::get_object() const {
	return owner_id;
}

bool LuaCallableCustom::is_valid() const {
	return shared_state != nullptr && shared_state->active.load(std::memory_order_acquire) &&
			state != nullptr && function_reference != LUA_CALLABLE_NOREF;
}

void LuaCallableCustom::call(const Variant **p_arguments, int p_argcount, Variant &r_return_value, Callable::CallError &r_call_error) const {
	r_call_error.error = Callable::CallError::CALL_OK;
	if (!shared_state || !shared_state->active.load(std::memory_order_acquire) || !state || function_reference == LUA_CALLABLE_NOREF) {
		r_call_error.error = Callable::CallError::CALL_ERROR_INSTANCE_IS_NULL;
		r_return_value = Variant();
		return;
	}

	std::lock_guard<std::recursive_mutex> lock(shared_state->mutex);
	if (!shared_state->active.load(std::memory_order_acquire)) {
		r_call_error.error = Callable::CallError::CALL_ERROR_INSTANCE_IS_NULL;
		r_return_value = Variant();
		return;
	}
	const int stack_top = lua_gettop(state);
	lua_rawgeti(state, LUA_REGISTRYINDEX, function_reference);
	if (!lua_isfunction(state, -1)) {
		lua_settop(state, stack_top);
		r_call_error.error = Callable::CallError::CALL_ERROR_INVALID_METHOD;
		r_return_value = Variant();
		return;
	}

	for (int i = 0; i < p_argcount; i++) {
		LuaScriptInstance::_push_variant(state, *p_arguments[i]);
	}

	if (lua_pcall(state, p_argcount, 1, 0) != 0) {
		const char *error = lua_tostring(state, -1);
		ERR_PRINT(vformat("Lua callable failed: %s", error ? String::utf8(error) : "unknown error"));
		lua_settop(state, stack_top);
		r_call_error.error = Callable::CallError::CALL_ERROR_INVALID_METHOD;
		r_return_value = Variant();
		return;
	}

	if (!LuaScriptInstance::_to_variant(state, -1, r_return_value)) {
		ERR_PRINT("Lua callable returned an unsupported value.");
		r_return_value = Variant();
	}
	lua_settop(state, stack_top);
}

LuaCallableCustom::LuaCallableCustom(lua_State *p_state, ObjectID p_owner_id) :
		state(p_state), owner_id(p_owner_id) {
	lua_pushlightuserdata(p_state, &lua_state_context_registry_key);
	lua_rawget(p_state, LUA_REGISTRYINDEX);
	shared_state = static_cast<LuaScriptState *>(lua_touserdata(p_state, -1));
	lua_pop(p_state, 1);
	ERR_FAIL_NULL_MSG(shared_state, "Lua state context is missing while creating Callable.");
	shared_state->ref();
	function_identity = lua_topointer(p_state, -1);
	function_reference = luaL_ref(p_state, LUA_REGISTRYINDEX);
	callable_hash = hash_djb2_one_64(uint64_t(reinterpret_cast<uintptr_t>(p_state))) ^ hash_djb2_one_64(uint64_t(reinterpret_cast<uintptr_t>(function_identity)));
}

LuaCallableCustom::~LuaCallableCustom() {
	if (state && function_reference != LUA_CALLABLE_NOREF) {
		if (shared_state) {
			std::lock_guard<std::recursive_mutex> lock(shared_state->mutex);
			luaL_unref(state, LUA_REGISTRYINDEX, function_reference);
		}
	}
	if (shared_state) {
		shared_state->unref();
	}
}

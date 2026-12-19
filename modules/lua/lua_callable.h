/**************************************************************************/
/*  lua_callable.h                                                        */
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

#include "core/variant/callable.h"

struct lua_State;
struct LuaScriptState;

// LUA_NOREF from lauxlib.h; duplicated here to avoid including Lua headers in this header.
constexpr int LUA_CALLABLE_NOREF = -2;

// Wraps a Lua function value so it can be stored in a Variant and used
// anywhere the engine expects a Callable (signal connections, timers, tweens).
class LuaCallableCustom : public CallableCustom {
	LuaScriptState *shared_state = nullptr;
	lua_State *state = nullptr;
	int function_reference = LUA_CALLABLE_NOREF;
	const void *function_identity = nullptr;
	ObjectID owner_id;
	uint32_t callable_hash = 0;

	static bool _compare_equal(const CallableCustom *p_a, const CallableCustom *p_b);
	static bool _compare_less(const CallableCustom *p_a, const CallableCustom *p_b);

public:
	virtual uint32_t hash() const override;
	virtual String get_as_text() const override;
	virtual CompareEqualFunc get_compare_equal_func() const override;
	virtual CompareLessFunc get_compare_less_func() const override;
	virtual ObjectID get_object() const override;
	virtual bool is_valid() const override;
	virtual void call(const Variant **p_arguments, int p_argcount, Variant &r_return_value, Callable::CallError &r_call_error) const override;

	// Takes ownership of the function on top of the Lua stack.
	LuaCallableCustom(lua_State *p_state, ObjectID p_owner_id);
	~LuaCallableCustom() override;
};

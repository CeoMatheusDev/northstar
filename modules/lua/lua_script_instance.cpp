/**************************************************************************/
/*  lua_script_instance.cpp                                               */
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

#include "lua_script_instance.h"

#include "lua_callable.h"
#include "lua_script_language.h"

#include "core/object/object.h"
#include "core/string/ustring.h"

#include <cmath>
#include <mutex>

extern "C" {
#include "lua.h"
#include "lauxlib.h"
#include "lualib.h"
}

static constexpr const char *LUA_OBJECT_METATABLE = "Northstar.Object";
static constexpr int LUA_VARIANT_MAX_DEPTH = 64;

char lua_state_context_registry_key;

LuaScriptState::~LuaScriptState() {
	if (state) {
		lua_close(state);
	}
}

void LuaScriptState::unref() {
	if (reference_count.fetch_sub(1, std::memory_order_acq_rel) == 1) {
		memdelete(this);
	}
}

static int _absolute_index(lua_State *p_state, int p_index) {
	return p_index > 0 || p_index <= LUA_REGISTRYINDEX ? p_index : lua_gettop(p_state) + p_index + 1;
}

static void _push_object(lua_State *p_state, ObjectID p_id) {
	ObjectID *id = static_cast<ObjectID *>(lua_newuserdata(p_state, sizeof(ObjectID)));
	*id = p_id;
	luaL_getmetatable(p_state, LUA_OBJECT_METATABLE);
	lua_setmetatable(p_state, -2);
}

static void _push_typed_table(lua_State *p_state, const char *p_type, const char **p_keys, const lua_Number *p_values, int p_count) {
	lua_createtable(p_state, 0, p_count + 1);
	lua_pushstring(p_state, p_type);
	lua_setfield(p_state, -2, "__type");
	for (int i = 0; i < p_count; i++) {
		lua_pushnumber(p_state, p_values[i]);
		lua_setfield(p_state, -2, p_keys[i]);
	}
}

static int _lua_vector2(lua_State *p_state) {
	static const char *keys[] = { "x", "y" };
	const lua_Number values[] = { luaL_checknumber(p_state, 1), luaL_checknumber(p_state, 2) };
	_push_typed_table(p_state, "Vector2", keys, values, 2);
	return 1;
}

static int _lua_vector3(lua_State *p_state) {
	static const char *keys[] = { "x", "y", "z" };
	const lua_Number values[] = { luaL_checknumber(p_state, 1), luaL_checknumber(p_state, 2), luaL_checknumber(p_state, 3) };
	_push_typed_table(p_state, "Vector3", keys, values, 3);
	return 1;
}

static int _lua_color(lua_State *p_state) {
	static const char *keys[] = { "r", "g", "b", "a" };
	const lua_Number values[] = {
		luaL_checknumber(p_state, 1),
		luaL_checknumber(p_state, 2),
		luaL_checknumber(p_state, 3),
		lua_gettop(p_state) >= 4 ? luaL_checknumber(p_state, 4) : 1.0
	};
	_push_typed_table(p_state, "Color", keys, values, 4);
	return 1;
}

static Object *_get_object(lua_State *p_state, int p_index) {
	if (!lua_isuserdata(p_state, p_index) || !lua_getmetatable(p_state, p_index)) {
		return nullptr;
	}
	luaL_getmetatable(p_state, LUA_OBJECT_METATABLE);
	const bool is_object = lua_rawequal(p_state, -1, -2) != 0;
	lua_pop(p_state, 2);
	if (!is_object) {
		return nullptr;
	}
	ObjectID *id = static_cast<ObjectID *>(lua_touserdata(p_state, p_index));
	return id ? ObjectDB::get_instance(*id) : nullptr;
}

void LuaScriptInstance::_push_variant(lua_State *p_state, const Variant &p_value, int p_depth) {
	if (p_depth > LUA_VARIANT_MAX_DEPTH) {
		ERR_PRINT("Lua Variant conversion exceeded its maximum nesting depth.");
		lua_pushnil(p_state);
		return;
	}
	switch (p_value.get_type()) {
		case Variant::NIL:
			lua_pushnil(p_state);
			break;
		case Variant::BOOL:
			lua_pushboolean(p_state, (bool)p_value);
			break;
		case Variant::INT:
			lua_pushnumber(p_state, (lua_Number)(int64_t)p_value);
			break;
		case Variant::FLOAT:
			lua_pushnumber(p_state, (lua_Number)(double)p_value);
			break;
		case Variant::STRING: {
			const CharString value = String(p_value).utf8();
			lua_pushlstring(p_state, value.get_data(), value.length());
		} break;
		case Variant::STRING_NAME: {
			const CharString value = String(StringName(p_value)).utf8();
			lua_pushlstring(p_state, value.get_data(), value.length());
		} break;
		case Variant::NODE_PATH: {
			const CharString value = String(NodePath(p_value)).utf8();
			lua_pushlstring(p_state, value.get_data(), value.length());
		} break;
		case Variant::OBJECT: {
			Object *object = p_value;
			if (object) {
				_push_object(p_state, object->get_instance_id());
			} else {
				lua_pushnil(p_state);
			}
		} break;
		case Variant::VECTOR2: {
			const Vector2 value = p_value;
			static const char *keys[] = { "x", "y" };
			const lua_Number values[] = { value.x, value.y };
			_push_typed_table(p_state, "Vector2", keys, values, 2);
		} break;
		case Variant::VECTOR3: {
			const Vector3 value = p_value;
			static const char *keys[] = { "x", "y", "z" };
			const lua_Number values[] = { value.x, value.y, value.z };
			_push_typed_table(p_state, "Vector3", keys, values, 3);
		} break;
		case Variant::COLOR: {
			const Color value = p_value;
			static const char *keys[] = { "r", "g", "b", "a" };
			const lua_Number values[] = { value.r, value.g, value.b, value.a };
			_push_typed_table(p_state, "Color", keys, values, 4);
		} break;
		case Variant::ARRAY: {
			const Array array = p_value;
			lua_createtable(p_state, array.size(), 0);
			for (int i = 0; i < array.size(); i++) {
				const Variant element = array[i];
				if (element.get_type() == Variant::NIL) {
					ERR_PRINT("Lua tables cannot preserve nil Array elements.");
				}
				_push_variant(p_state, element, p_depth + 1);
				lua_rawseti(p_state, -2, i + 1);
			}
		} break;
		case Variant::DICTIONARY: {
			const Dictionary dictionary = p_value;
			lua_createtable(p_state, 0, dictionary.size());
			for (const KeyValue<Variant, Variant> &entry : dictionary) {
				if (entry.key.get_type() == Variant::NIL) {
					ERR_PRINT("Cannot convert a Dictionary with a nil key to a Lua table.");
					continue;
				}
				_push_variant(p_state, entry.key, p_depth + 1);
				if (lua_isnil(p_state, -1)) {
					lua_pop(p_state, 1);
					ERR_PRINT("Cannot convert this Dictionary key to a Lua table.");
					continue;
				}
				_push_variant(p_state, entry.value, p_depth + 1);
				if (entry.value.get_type() == Variant::NIL) {
					lua_pop(p_state, 1);
					ERR_PRINT("Lua tables cannot preserve Dictionary entries with nil values.");
					continue;
				}
				lua_rawset(p_state, -3);
			}
		} break;
		default:
			ERR_PRINT(vformat("Unsupported Variant type '%s' passed to Lua.", Variant::get_type_name(p_value.get_type())));
			lua_pushnil(p_state);
			break;
	}
}

static bool _read_table_number(lua_State *p_state, int p_table, const char *p_key, double &r_value) {
	lua_getfield(p_state, p_table, p_key);
	const bool valid = lua_isnumber(p_state, -1);
	if (valid) {
		r_value = lua_tonumber(p_state, -1);
	}
	lua_pop(p_state, 1);
	return valid;
}

bool LuaScriptInstance::_to_variant(lua_State *p_state, int p_index, Variant &r_value, int p_depth) {
	if (p_depth > LUA_VARIANT_MAX_DEPTH) {
		ERR_PRINT("Lua Variant conversion exceeded its maximum nesting depth.");
		return false;
	}
	switch (lua_type(p_state, p_index)) {
		case LUA_TNIL:
			r_value = Variant();
			return true;
		case LUA_TBOOLEAN:
			r_value = (bool)(lua_toboolean(p_state, p_index) != 0);
			return true;
		case LUA_TNUMBER: {
			const lua_Number number = lua_tonumber(p_state, p_index);
			const lua_Number int64_limit = std::ldexp((lua_Number)1, 63);
			if (std::isfinite(number) && std::floor(number) == number && number >= -int64_limit && number < int64_limit) {
				r_value = (int64_t)number;
			} else {
				r_value = (double)number;
			}
			return true;
		}
		case LUA_TSTRING: {
			size_t length = 0;
			const char *value = lua_tolstring(p_state, p_index, &length);
			r_value = String::utf8(value, length);
			return true;
		}
		case LUA_TUSERDATA: {
			Object *object = _get_object(p_state, p_index);
			if (!object) {
				return false;
			}
			r_value = object;
			return true;
		}
		case LUA_TFUNCTION: {
			// Wrap the function into a Callable so it can be used with signals, timers, etc.
			lua_pushvalue(p_state, _absolute_index(p_state, p_index));
			lua_getglobal(p_state, "self");
			Object *owner = _get_object(p_state, -1);
			lua_pop(p_state, 1);
			LuaCallableCustom *callable = memnew(LuaCallableCustom(p_state, owner ? owner->get_instance_id() : ObjectID()));
			r_value = Callable(callable);
			return true;
		}
		case LUA_TTABLE: {
			const int table = _absolute_index(p_state, p_index);
			lua_getfield(p_state, table, "__type");
			const char *type = lua_tostring(p_state, -1);
			const String type_name = type ? String::utf8(type) : String();
			lua_pop(p_state, 1);

			double x = 0.0;
			double y = 0.0;
			double z = 0.0;
			double w = 1.0;
			if (type_name == "Vector2" && _read_table_number(p_state, table, "x", x) && _read_table_number(p_state, table, "y", y)) {
				r_value = Vector2(x, y);
				return true;
			}
			if (type_name == "Vector3" && _read_table_number(p_state, table, "x", x) && _read_table_number(p_state, table, "y", y) && _read_table_number(p_state, table, "z", z)) {
				r_value = Vector3(x, y, z);
				return true;
			}
			if (type_name == "Color" && _read_table_number(p_state, table, "r", x) && _read_table_number(p_state, table, "g", y) && _read_table_number(p_state, table, "b", z)) {
				_read_table_number(p_state, table, "a", w);
				r_value = Color(x, y, z, w);
				return true;
			}

			// Classify a table by checking whether it contains exactly the dense sequence 1..n.
			const size_t array_length = lua_objlen(p_state, table);
			size_t key_count = 0;
			bool sequential = true;
			lua_pushnil(p_state);
			while (lua_next(p_state, table) != 0) {
				key_count++;
				if (lua_type(p_state, -2) != LUA_TNUMBER) {
					sequential = false;
				} else {
					const lua_Number index = lua_tonumber(p_state, -2);
					if (index < 1 || index > array_length || std::floor(index) != index) {
						sequential = false;
					}
				}
				lua_pop(p_state, 1);
			}
			sequential = sequential && key_count == array_length;
			if (sequential) {
				Array array;
				array.resize(array_length);
				for (size_t i = 0; i < array_length; i++) {
					lua_rawgeti(p_state, table, i + 1);
					Variant element;
					if (!LuaScriptInstance::_to_variant(p_state, -1, element, p_depth + 1)) {
						lua_pop(p_state, 1);
						return false;
					}
					array[i] = element;
					lua_pop(p_state, 1);
				}
				r_value = array;
				return true;
			}

			Dictionary dictionary;
			lua_pushnil(p_state);
			while (lua_next(p_state, table) != 0) {
				Variant dict_key;
				Variant dict_value;
				if (!LuaScriptInstance::_to_variant(p_state, -2, dict_key, p_depth + 1) || !LuaScriptInstance::_to_variant(p_state, -1, dict_value, p_depth + 1)) {
					ERR_PRINT("Unsupported key or value type converting a Lua table to Dictionary.");
					lua_pop(p_state, 1);
					continue;
				}
				dictionary[dict_key] = dict_value;
				lua_pop(p_state, 1);
			}
			r_value = dictionary;
			return true;
		}
		default:
			return false;
	}
}

static int _lua_object_call(lua_State *p_state) {
	Object *object = _get_object(p_state, lua_upvalueindex(1));
	const char *method_name = lua_tostring(p_state, lua_upvalueindex(2));
	if (!object || !method_name) {
		lua_pushnil(p_state);
		return 1;
	}

	const int argument_count = lua_gettop(p_state) - 1;
	Vector<Variant> arguments;
	Vector<const Variant *> argument_pointers;
	arguments.resize(argument_count);
	argument_pointers.resize(argument_count);
	for (int i = 0; i < argument_count; i++) {
		if (!LuaScriptInstance::_to_variant(p_state, i + 2, arguments.write[i])) {
			ERR_PRINT(vformat("Unsupported Lua argument type calling Object.%s().", String::utf8(method_name)));
			lua_pushnil(p_state);
			return 1;
		}
		argument_pointers.write[i] = &arguments[i];
	}

	Callable::CallError error;
	Variant result = object->callp(StringName(String::utf8(method_name)), argument_count ? argument_pointers.ptrw() : nullptr, argument_count, error);
	if (error.error != Callable::CallError::CALL_OK) {
		ERR_PRINT(vformat("Lua call to Object.%s() failed (error %d).", String::utf8(method_name), error.error));
		lua_pushnil(p_state);
		return 1;
	}
	LuaScriptInstance::_push_variant(p_state, result);
	return 1;
}

static int _lua_object_index(lua_State *p_state) {
	Object *object = _get_object(p_state, 1);
	const char *key = lua_tostring(p_state, 2);
	if (!object || !key) {
		lua_pushnil(p_state);
		return 1;
	}

	const StringName name = StringName(String::utf8(key));
	if (object->has_method(name)) {
		lua_pushvalue(p_state, 1);
		lua_pushvalue(p_state, 2);
		lua_pushcclosure(p_state, _lua_object_call, 2);
		return 1;
	}

	bool valid = false;
	const Variant value = object->get(name, &valid);
	if (valid) {
		LuaScriptInstance::_push_variant(p_state, value);
	} else {
		lua_pushnil(p_state);
	}
	return 1;
}

static int _lua_object_newindex(lua_State *p_state) {
	Object *object = _get_object(p_state, 1);
	const char *key = lua_tostring(p_state, 2);
	Variant value;
	if (!object || !key || !LuaScriptInstance::_to_variant(p_state, 3, value)) {
		ERR_PRINT("Unsupported Lua property assignment on an Object.");
		return 0;
	}
	bool valid = false;
	object->set(StringName(String::utf8(key)), value, &valid);
	if (!valid) {
		ERR_PRINT(vformat("Lua assignment to unknown Object property '%s'.", String::utf8(key)));
	}
	return 0;
}

static void _register_object_metatable(lua_State *p_state) {
	if (luaL_newmetatable(p_state, LUA_OBJECT_METATABLE)) {
		lua_pushcfunction(p_state, _lua_object_index);
		lua_setfield(p_state, -2, "__index");
		lua_pushcfunction(p_state, _lua_object_newindex);
		lua_setfield(p_state, -2, "__newindex");
	}
	lua_pop(p_state, 1);
}

static void _remove_global(lua_State *p_state, const char *p_name) {
	lua_pushnil(p_state);
	lua_setglobal(p_state, p_name);
}

LuaScriptInstance::LuaScriptInstance(const Ref<LuaScript> &p_script, Object *p_owner) :
		script(p_script),
		owner_id(p_owner ? p_owner->get_instance_id() : ObjectID()) {
	state = luaL_newstate();
	if (!state) {
		ERR_PRINT("Unable to create a LuaJIT state for a script instance.");
		return;
	}
	shared_state = memnew(LuaScriptState);
	shared_state->state = state;
	lua_pushlightuserdata(state, &lua_state_context_registry_key);
	lua_pushlightuserdata(state, shared_state);
	lua_rawset(state, LUA_REGISTRYINDEX);

	luaL_openlibs(state);
	_remove_global(state, "debug");
	_remove_global(state, "dofile");
	_remove_global(state, "io");
	_remove_global(state, "jit");
	_remove_global(state, "loadfile");
	_remove_global(state, "os");
	_remove_global(state, "package");
	_remove_global(state, "require");
	_register_object_metatable(state);
	lua_pushcfunction(state, _lua_vector2);
	lua_setglobal(state, "Vector2");
	lua_pushcfunction(state, _lua_vector3);
	lua_setglobal(state, "Vector3");
	lua_pushcfunction(state, _lua_color);
	lua_setglobal(state, "Color");

	if (p_owner) {
		_push_object(state, owner_id);
		lua_setglobal(state, "self");
	}

	const CharString source = script->get_source_code().utf8();
	const CharString path = script->get_path().utf8();
	if (luaL_loadbuffer(state, source.get_data(), source.length(), path.get_data()) != 0 || lua_pcall(state, 0, 0, 0) != 0) {
		const char *error = lua_tostring(state, -1);
		ERR_PRINT(vformat("Lua script execution failed in '%s': %s", script->get_path(), error ? String::utf8(error) : "unknown error"));
		return;
	}
	valid = true;
}

LuaScriptInstance::~LuaScriptInstance() {
	if (shared_state) {
		{
			std::lock_guard<std::recursive_mutex> lock(shared_state->mutex);
			shared_state->active.store(false, std::memory_order_release);
		}
		shared_state->unref();
	}
}

bool LuaScriptInstance::set(const StringName &p_name, const Variant &p_value) {
	if (!state) {
		return false;
	}
	std::lock_guard<std::recursive_mutex> lock(shared_state->mutex);
	const CharString name = String(p_name).utf8();
	lua_getglobal(state, name.get_data());
	const bool exists = !lua_isnil(state, -1);
	lua_pop(state, 1);
	if (!exists) {
		return false;
	}
	_push_variant(state, p_value);
	lua_setglobal(state, name.get_data());
	return true;
}

bool LuaScriptInstance::get(const StringName &p_name, Variant &r_ret) const {
	if (!state) {
		return false;
	}
	std::lock_guard<std::recursive_mutex> lock(shared_state->mutex);
	const CharString name = String(p_name).utf8();
	lua_getglobal(state, name.get_data());
	if (lua_isnil(state, -1)) {
		lua_pop(state, 1);
		return false;
	}
	const bool result = _to_variant(state, -1, r_ret);
	lua_pop(state, 1);
	return result;
}

Variant::Type LuaScriptInstance::get_property_type(const StringName &p_name, bool *r_is_valid) const {
	Variant value;
	const bool valid_property = get(p_name, value);
	if (r_is_valid) {
		*r_is_valid = valid_property;
	}
	return valid_property ? value.get_type() : Variant::NIL;
}

void LuaScriptInstance::get_method_list(List<MethodInfo> *r_list) const {
	if (script.is_valid()) {
		script->get_script_method_list(r_list);
	}
}

bool LuaScriptInstance::has_method(const StringName &p_method) const {
	if (!state) {
		return false;
	}
	std::lock_guard<std::recursive_mutex> lock(shared_state->mutex);
	const CharString name = String(p_method).utf8();
	lua_getglobal(state, name.get_data());
	const bool found = lua_isfunction(state, -1);
	lua_pop(state, 1);
	return found;
}

int LuaScriptInstance::get_method_argument_count(const StringName &p_method, bool *r_is_valid) const {
	return script.is_valid() ? script->get_script_method_argument_count(p_method, r_is_valid) : 0;
}

Variant LuaScriptInstance::callp(const StringName &p_method, const Variant **p_args, int p_argcount, Callable::CallError &r_error) {
	r_error.error = Callable::CallError::CALL_OK;
	if (!state) {
		r_error.error = Callable::CallError::CALL_ERROR_INSTANCE_IS_NULL;
		return Variant();
	}
	std::lock_guard<std::recursive_mutex> lock(shared_state->mutex);

	const int stack_top = lua_gettop(state);
	const CharString name = String(p_method).utf8();
	lua_getglobal(state, name.get_data());
	if (!lua_isfunction(state, -1)) {
		lua_settop(state, stack_top);
		r_error.error = Callable::CallError::CALL_ERROR_INVALID_METHOD;
		return Variant();
	}
	for (int i = 0; i < p_argcount; i++) {
		_push_variant(state, *p_args[i]);
	}
	if (lua_pcall(state, p_argcount, 1, 0) != 0) {
		const char *error = lua_tostring(state, -1);
		ERR_PRINT(vformat("Lua method '%s' failed: %s", String(p_method), error ? String::utf8(error) : "unknown error"));
		lua_settop(state, stack_top);
		r_error.error = Callable::CallError::CALL_ERROR_INVALID_METHOD;
		return Variant();
	}

	Variant result;
	if (!_to_variant(state, -1, result)) {
		ERR_PRINT(vformat("Lua method '%s' returned an unsupported value.", String(p_method)));
		result = Variant();
	}
	lua_settop(state, stack_top);
	return result;
}

void LuaScriptInstance::notification(int p_notification, bool p_reversed) {
	if (has_method("_notification")) {
		Variant argument = p_notification;
		const Variant *arguments[] = { &argument };
		Callable::CallError error;
		callp("_notification", arguments, 1, error);
	}
}

String LuaScriptInstance::to_string(bool *r_valid) {
	if (has_method("_to_string")) {
		Callable::CallError error;
		const Variant result = callp("_to_string", nullptr, 0, error);
		if (error.error == Callable::CallError::CALL_OK && result.get_type() == Variant::STRING) {
			if (r_valid) {
				*r_valid = true;
			}
			return result;
		}
	}
	if (r_valid) {
		*r_valid = false;
	}
	return String();
}

ScriptLanguage *LuaScriptInstance::get_language() {
	return LuaScriptLanguage::get_singleton();
}

Object *LuaScriptInstance::get_owner() {
	return ObjectDB::get_instance(owner_id);
}

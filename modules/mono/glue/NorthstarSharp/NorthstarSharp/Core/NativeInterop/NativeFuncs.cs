#pragma warning disable CA1707 // Identifiers should not contain underscores
#pragma warning disable IDE1006 // Naming rule violation
// ReSharper disable InconsistentNaming

using System;
using System.Diagnostics;
using System.Runtime.CompilerServices;
using Northstar.SourceGenerators.Internal;


namespace Northstar.NativeInterop
{
    /*
     * IMPORTANT:
     * The order of the methods defined in NativeFuncs must match the order
     * in the array defined at the bottom of 'glue/runtime_interop.cpp'.
     */

    [GenerateUnmanagedCallbacks(typeof(UnmanagedCallbacks))]
    [StackTraceHidden]
    public static unsafe partial class NativeFuncs
    {
        private static bool initialized;

        // ReSharper disable once ParameterOnlyUsedForPreconditionCheck.Global
        public static void Initialize(IntPtr unmanagedCallbacks, int unmanagedCallbacksSize)
        {
            if (initialized)
                throw new InvalidOperationException("Already initialized.");
            initialized = true;

            if (unmanagedCallbacksSize != sizeof(UnmanagedCallbacks))
                throw new ArgumentException("Unmanaged callbacks size mismatch.", nameof(unmanagedCallbacksSize));

            _unmanagedCallbacks = Unsafe.AsRef<UnmanagedCallbacks>((void*)unmanagedCallbacks);
        }

        private partial struct UnmanagedCallbacks
        {
        }

        // Custom functions

        internal static partial northstar_bool northstarsharp_dotnet_module_is_initialized();

        internal static partial void northstarsharp_initialize_marshaling_information(out ulong r_ref_count_offset, out ulong r_capacity_offset, out ulong r_size_offset, out ulong r_data_offset);

        public static partial IntPtr northstarsharp_method_bind_get_method(in northstar_string_name p_classname,
            in northstar_string_name p_methodname);

        public static partial IntPtr northstarsharp_method_bind_get_method_with_compatibility(
            in northstar_string_name p_classname, in northstar_string_name p_methodname, ulong p_hash);

        public static partial delegate* unmanaged<northstar_bool, IntPtr> northstarsharp_get_class_constructor(
            in northstar_string_name p_classname);

        public static partial IntPtr northstarsharp_engine_get_singleton(in northstar_string p_name);


        internal static partial Error northstarsharp_stack_info_vector_resize(
            ref DebuggingUtils.northstar_stack_info_vector p_stack_info_vector, int p_size);

        internal static partial void northstarsharp_stack_info_vector_destroy(
            ref DebuggingUtils.northstar_stack_info_vector p_stack_info_vector);

        internal static partial void northstarsharp_internal_editor_file_system_update_files(in northstar_packed_string_array p_script_paths);

        internal static partial void northstarsharp_internal_script_debugger_send_error(in northstar_string p_func,
            in northstar_string p_file, int p_line, in northstar_string p_err, in northstar_string p_descr,
            northstar_error_handler_type p_type, in DebuggingUtils.northstar_stack_info_vector p_stack_info_vector);

        internal static partial northstar_bool northstarsharp_internal_script_debugger_is_active();

        internal static partial IntPtr northstarsharp_internal_object_get_associated_gchandle(IntPtr ptr);

        internal static partial void northstarsharp_internal_object_disposed(IntPtr ptr, IntPtr gcHandleToFree);

        internal static partial void northstarsharp_internal_refcounted_disposed(IntPtr ptr, IntPtr gcHandleToFree,
            northstar_bool isFinalizer);

        internal static partial Error northstarsharp_internal_signal_awaiter_connect(IntPtr source,
            in northstar_string_name signal,
            IntPtr target, IntPtr awaiterHandlePtr);

        internal static partial void northstarsharp_internal_tie_native_managed_to_unmanaged(IntPtr gcHandleIntPtr,
            IntPtr unmanaged, in northstar_string_name nativeName, northstar_bool refCounted);

        internal static partial void northstarsharp_internal_tie_user_managed_to_unmanaged(IntPtr gcHandleIntPtr,
            IntPtr unmanaged, northstar_ref* scriptPtr, northstar_bool refCounted);

        internal static partial void northstarsharp_internal_tie_managed_to_unmanaged_with_pre_setup(
            IntPtr gcHandleIntPtr, IntPtr unmanaged);

        internal static partial IntPtr northstarsharp_internal_unmanaged_get_script_instance_managed(IntPtr p_unmanaged,
            out northstar_bool r_has_cs_script_instance);

        internal static partial IntPtr northstarsharp_internal_unmanaged_get_instance_binding_managed(IntPtr p_unmanaged);

        internal static partial IntPtr northstarsharp_internal_unmanaged_instance_binding_create_managed(IntPtr p_unmanaged,
            IntPtr oldGCHandlePtr);

        internal static partial void northstarsharp_internal_new_csharp_script(northstar_ref* r_dest);

        internal static partial northstar_bool northstarsharp_internal_script_load(in northstar_string p_path, northstar_ref* r_dest);

        internal static partial void northstarsharp_internal_reload_registered_script(IntPtr scriptPtr);

        internal static partial void northstarsharp_array_filter_northstar_objects_by_native(scoped in northstar_string_name p_native_name,
            scoped in northstar_array p_input, out northstar_array r_output);

        internal static partial void northstarsharp_array_filter_northstar_objects_by_non_native(scoped in northstar_array p_input,
            out northstar_array r_output);

        public static partial void northstarsharp_ref_new_from_ref_counted_ptr(out northstar_ref r_dest,
            IntPtr p_ref_counted_ptr);

        public static partial void northstarsharp_ref_destroy(ref northstar_ref p_instance);

        public static partial void northstarsharp_string_name_new_from_string(out northstar_string_name r_dest,
            scoped in northstar_string p_name);

        public static partial void northstarsharp_node_path_new_from_string(out northstar_node_path r_dest,
            scoped in northstar_string p_name);

        public static partial void
            northstarsharp_string_name_as_string(out northstar_string r_dest, scoped in northstar_string_name p_name);

        public static partial void northstarsharp_node_path_as_string(out northstar_string r_dest, scoped in northstar_node_path p_np);

        public static partial northstar_packed_byte_array northstarsharp_packed_byte_array_new_mem_copy(byte* p_src,
            int p_length);

        public static partial northstar_packed_int32_array northstarsharp_packed_int32_array_new_mem_copy(int* p_src,
            int p_length);

        public static partial northstar_packed_int64_array northstarsharp_packed_int64_array_new_mem_copy(long* p_src,
            int p_length);

        public static partial northstar_packed_float32_array northstarsharp_packed_float32_array_new_mem_copy(float* p_src,
            int p_length);

        public static partial northstar_packed_float64_array northstarsharp_packed_float64_array_new_mem_copy(double* p_src,
            int p_length);

        public static partial northstar_packed_vector2_array northstarsharp_packed_vector2_array_new_mem_copy(Vector2* p_src,
            int p_length);

        public static partial northstar_packed_vector3_array northstarsharp_packed_vector3_array_new_mem_copy(Vector3* p_src,
            int p_length);

        public static partial northstar_packed_vector4_array northstarsharp_packed_vector4_array_new_mem_copy(Vector4* p_src,
            int p_length);

        public static partial northstar_packed_color_array northstarsharp_packed_color_array_new_mem_copy(Color* p_src,
            int p_length);

        public static partial void northstarsharp_packed_string_array_add(ref northstar_packed_string_array r_dest,
            in northstar_string p_element);

        public static partial void northstarsharp_callable_new_with_delegate(IntPtr p_delegate_handle, IntPtr p_trampoline,
            IntPtr p_object, out northstar_callable r_callable);

        internal static partial northstar_bool northstarsharp_callable_get_data_for_marshalling(scoped in northstar_callable p_callable,
            out IntPtr r_delegate_handle, out IntPtr r_trampoline, out IntPtr r_object, out northstar_string_name r_name);

        internal static partial northstar_variant northstarsharp_callable_call(scoped in northstar_callable p_callable,
            northstar_variant** p_args, int p_arg_count, out northstar_variant_call_error p_call_error);

        internal static partial void northstarsharp_callable_call_deferred(in northstar_callable p_callable,
            northstar_variant** p_args, int p_arg_count);

        internal static partial Color northstarsharp_color_from_ok_hsl(float p_h, float p_s, float p_l, float p_alpha);

        internal static partial float northstarsharp_color_get_ok_hsl_h(in Color p_self);

        internal static partial float northstarsharp_color_get_ok_hsl_s(in Color p_self);

        internal static partial float northstarsharp_color_get_ok_hsl_l(in Color p_self);

        // GDNative functions

        // gdnative.h

        public static partial void northstarsharp_method_bind_ptrcall(IntPtr p_method_bind, IntPtr p_instance, void** p_args,
            void* p_ret);

        public static partial northstar_variant northstarsharp_method_bind_call(IntPtr p_method_bind, IntPtr p_instance,
            northstar_variant** p_args, int p_arg_count, out northstar_variant_call_error p_call_error);

        // variant.h

        public static partial void
            northstarsharp_variant_new_string_name(out northstar_variant r_dest, scoped in northstar_string_name p_s);

        public static partial void northstarsharp_variant_new_copy(out northstar_variant r_dest, scoped in northstar_variant p_src);

        public static partial void northstarsharp_variant_new_node_path(out northstar_variant r_dest, scoped in northstar_node_path p_np);

        public static partial void northstarsharp_variant_new_object(out northstar_variant r_dest, IntPtr p_obj);

        public static partial void northstarsharp_variant_new_transform2d(out northstar_variant r_dest, scoped in Transform2D p_t2d);

        public static partial void northstarsharp_variant_new_basis(out northstar_variant r_dest, scoped in Basis p_basis);

        public static partial void northstarsharp_variant_new_transform3d(out northstar_variant r_dest, scoped in Transform3D p_trans);

        public static partial void northstarsharp_variant_new_projection(out northstar_variant r_dest, scoped in Projection p_proj);

        public static partial void northstarsharp_variant_new_aabb(out northstar_variant r_dest, scoped in Aabb p_aabb);

        public static partial void northstarsharp_variant_new_dictionary(out northstar_variant r_dest,
            scoped in northstar_dictionary p_dict);

        public static partial void northstarsharp_variant_new_array(out northstar_variant r_dest, scoped in northstar_array p_arr);

        public static partial void northstarsharp_variant_new_packed_byte_array(out northstar_variant r_dest,
            scoped in northstar_packed_byte_array p_pba);

        public static partial void northstarsharp_variant_new_packed_int32_array(out northstar_variant r_dest,
            scoped in northstar_packed_int32_array p_pia);

        public static partial void northstarsharp_variant_new_packed_int64_array(out northstar_variant r_dest,
            scoped in northstar_packed_int64_array p_pia);

        public static partial void northstarsharp_variant_new_packed_float32_array(out northstar_variant r_dest,
            scoped in northstar_packed_float32_array p_pra);

        public static partial void northstarsharp_variant_new_packed_float64_array(out northstar_variant r_dest,
            scoped in northstar_packed_float64_array p_pra);

        public static partial void northstarsharp_variant_new_packed_string_array(out northstar_variant r_dest,
            scoped in northstar_packed_string_array p_psa);

        public static partial void northstarsharp_variant_new_packed_vector2_array(out northstar_variant r_dest,
            scoped in northstar_packed_vector2_array p_pv2a);

        public static partial void northstarsharp_variant_new_packed_vector3_array(out northstar_variant r_dest,
            scoped in northstar_packed_vector3_array p_pv3a);

        public static partial void northstarsharp_variant_new_packed_vector4_array(out northstar_variant r_dest,
            scoped in northstar_packed_vector4_array p_pv4a);

        public static partial void northstarsharp_variant_new_packed_color_array(out northstar_variant r_dest,
            scoped in northstar_packed_color_array p_pca);

        public static partial northstar_bool northstarsharp_variant_as_bool(scoped in northstar_variant p_self);

        public static partial Int64 northstarsharp_variant_as_int(scoped in northstar_variant p_self);

        public static partial double northstarsharp_variant_as_float(scoped in northstar_variant p_self);

        public static partial northstar_string northstarsharp_variant_as_string(scoped in northstar_variant p_self);

        public static partial Vector2 northstarsharp_variant_as_vector2(scoped in northstar_variant p_self);

        public static partial Vector2I northstarsharp_variant_as_vector2i(scoped in northstar_variant p_self);

        public static partial Rect2 northstarsharp_variant_as_rect2(scoped in northstar_variant p_self);

        public static partial Rect2I northstarsharp_variant_as_rect2i(scoped in northstar_variant p_self);

        public static partial Vector3 northstarsharp_variant_as_vector3(scoped in northstar_variant p_self);

        public static partial Vector3I northstarsharp_variant_as_vector3i(scoped in northstar_variant p_self);

        public static partial Transform2D northstarsharp_variant_as_transform2d(scoped in northstar_variant p_self);

        public static partial Vector4 northstarsharp_variant_as_vector4(scoped in northstar_variant p_self);

        public static partial Vector4I northstarsharp_variant_as_vector4i(scoped in northstar_variant p_self);

        public static partial Plane northstarsharp_variant_as_plane(scoped in northstar_variant p_self);

        public static partial Quaternion northstarsharp_variant_as_quaternion(scoped in northstar_variant p_self);

        public static partial Aabb northstarsharp_variant_as_aabb(scoped in northstar_variant p_self);

        public static partial Basis northstarsharp_variant_as_basis(scoped in northstar_variant p_self);

        public static partial Transform3D northstarsharp_variant_as_transform3d(scoped in northstar_variant p_self);

        public static partial Projection northstarsharp_variant_as_projection(scoped in northstar_variant p_self);

        public static partial Color northstarsharp_variant_as_color(scoped in northstar_variant p_self);

        public static partial northstar_string_name northstarsharp_variant_as_string_name(scoped in northstar_variant p_self);

        public static partial northstar_node_path northstarsharp_variant_as_node_path(scoped in northstar_variant p_self);

        public static partial Rid northstarsharp_variant_as_rid(scoped in northstar_variant p_self);

        public static partial northstar_callable northstarsharp_variant_as_callable(scoped in northstar_variant p_self);

        public static partial northstar_signal northstarsharp_variant_as_signal(scoped in northstar_variant p_self);

        public static partial northstar_dictionary northstarsharp_variant_as_dictionary(scoped in northstar_variant p_self);

        public static partial northstar_array northstarsharp_variant_as_array(scoped in northstar_variant p_self);

        public static partial northstar_packed_byte_array northstarsharp_variant_as_packed_byte_array(scoped in northstar_variant p_self);

        public static partial northstar_packed_int32_array northstarsharp_variant_as_packed_int32_array(scoped in northstar_variant p_self);

        public static partial northstar_packed_int64_array northstarsharp_variant_as_packed_int64_array(scoped in northstar_variant p_self);

        public static partial northstar_packed_float32_array northstarsharp_variant_as_packed_float32_array(scoped in northstar_variant p_self);

        public static partial northstar_packed_float64_array northstarsharp_variant_as_packed_float64_array(scoped in northstar_variant p_self);

        public static partial northstar_packed_string_array northstarsharp_variant_as_packed_string_array(scoped in northstar_variant p_self);

        public static partial northstar_packed_vector2_array northstarsharp_variant_as_packed_vector2_array(scoped in northstar_variant p_self);

        public static partial northstar_packed_vector3_array northstarsharp_variant_as_packed_vector3_array(scoped in northstar_variant p_self);

        public static partial northstar_packed_vector4_array northstarsharp_variant_as_packed_vector4_array(
            in northstar_variant p_self);

        public static partial northstar_packed_color_array northstarsharp_variant_as_packed_color_array(scoped in northstar_variant p_self);

        public static partial northstar_bool northstarsharp_variant_equals(scoped in northstar_variant p_a, scoped in northstar_variant p_b);

        // string.h

        public static partial void northstarsharp_string_new_with_utf16_chars(out northstar_string r_dest, char* p_contents);

        // string_name.h

        public static partial void northstarsharp_string_name_new_copy(out northstar_string_name r_dest,
            scoped in northstar_string_name p_src);

        // node_path.h

        public static partial void northstarsharp_node_path_new_copy(out northstar_node_path r_dest, scoped in northstar_node_path p_src);

        // array.h

        public static partial void northstarsharp_array_new(out northstar_array r_dest);

        public static partial void northstarsharp_array_new_copy(out northstar_array r_dest, scoped in northstar_array p_src);

        public static partial northstar_variant* northstarsharp_array_ptrw(ref northstar_array p_self);

        // dictionary.h

        public static partial void northstarsharp_dictionary_new(out northstar_dictionary r_dest);

        public static partial void northstarsharp_dictionary_new_copy(out northstar_dictionary r_dest,
            scoped in northstar_dictionary p_src);

        // destroy functions

        public static partial void northstarsharp_packed_byte_array_destroy(ref northstar_packed_byte_array p_self);

        public static partial void northstarsharp_packed_int32_array_destroy(ref northstar_packed_int32_array p_self);

        public static partial void northstarsharp_packed_int64_array_destroy(ref northstar_packed_int64_array p_self);

        public static partial void northstarsharp_packed_float32_array_destroy(ref northstar_packed_float32_array p_self);

        public static partial void northstarsharp_packed_float64_array_destroy(ref northstar_packed_float64_array p_self);

        public static partial void northstarsharp_packed_string_array_destroy(ref northstar_packed_string_array p_self);

        public static partial void northstarsharp_packed_vector2_array_destroy(ref northstar_packed_vector2_array p_self);

        public static partial void northstarsharp_packed_vector3_array_destroy(ref northstar_packed_vector3_array p_self);

        public static partial void northstarsharp_packed_vector4_array_destroy(ref northstar_packed_vector4_array p_self);

        public static partial void northstarsharp_packed_color_array_destroy(ref northstar_packed_color_array p_self);

        public static partial void northstarsharp_variant_destroy(ref northstar_variant p_self);

        public static partial void northstarsharp_string_destroy(ref northstar_string p_self);

        public static partial void northstarsharp_string_name_destroy(ref northstar_string_name p_self);

        public static partial void northstarsharp_node_path_destroy(ref northstar_node_path p_self);

        public static partial void northstarsharp_signal_destroy(ref northstar_signal p_self);

        public static partial void northstarsharp_callable_destroy(ref northstar_callable p_self);

        public static partial void northstarsharp_array_destroy(ref northstar_array p_self);

        public static partial void northstarsharp_dictionary_destroy(ref northstar_dictionary p_self);

        // Array

        public static partial int northstarsharp_array_add(ref northstar_array p_self, in northstar_variant p_item);

        public static partial int northstarsharp_array_add_range(ref northstar_array p_self, in northstar_array p_collection);

        public static partial int northstarsharp_array_binary_search(ref northstar_array p_self, int p_index, int p_count, in northstar_variant p_value);

        public static partial void northstarsharp_array_duplicate(scoped ref northstar_array p_self, northstar_bool p_deep, out northstar_array r_dest);

        public static partial void northstarsharp_array_fill(ref northstar_array p_self, in northstar_variant p_value);

        public static partial int northstarsharp_array_index_of(ref northstar_array p_self, in northstar_variant p_item, int p_index = 0);

        public static partial void northstarsharp_array_insert(ref northstar_array p_self, int p_index, in northstar_variant p_item);

        public static partial int northstarsharp_array_last_index_of(ref northstar_array p_self, in northstar_variant p_item, int p_index);

        public static partial void northstarsharp_array_make_read_only(ref northstar_array p_self);

        public static partial void northstarsharp_array_set_typed(
            ref northstar_array p_self,
            uint p_elem_type,
            in northstar_string_name p_elem_class_name,
            in northstar_ref p_elem_script);

        public static partial northstar_bool northstarsharp_array_is_typed(ref northstar_array p_self);

        public static partial void northstarsharp_array_max(scoped ref northstar_array p_self, out northstar_variant r_value);

        public static partial void northstarsharp_array_min(scoped ref northstar_array p_self, out northstar_variant r_value);

        public static partial void northstarsharp_array_pick_random(scoped ref northstar_array p_self, out northstar_variant r_value);

        public static partial northstar_bool northstarsharp_array_recursive_equal(ref northstar_array p_self, in northstar_array p_other);

        public static partial void northstarsharp_array_remove_at(ref northstar_array p_self, int p_index);

        public static partial Error northstarsharp_array_resize(ref northstar_array p_self, int p_new_size);

        public static partial void northstarsharp_array_reverse(ref northstar_array p_self);

        public static partial void northstarsharp_array_shuffle(ref northstar_array p_self);

        public static partial void northstarsharp_array_slice(scoped ref northstar_array p_self, int p_start, int p_end,
            int p_step, northstar_bool p_deep, out northstar_array r_dest);

        public static partial void northstarsharp_array_sort(ref northstar_array p_self);

        public static partial void northstarsharp_array_to_string(ref northstar_array p_self, out northstar_string r_str);

        public static partial void northstarsharp_packed_byte_array_compress(scoped in northstar_packed_byte_array p_src, int p_mode, out northstar_packed_byte_array r_dst);

        public static partial void northstarsharp_packed_byte_array_decompress(scoped in northstar_packed_byte_array p_src, long p_buffer_size, int p_mode, out northstar_packed_byte_array r_dst);

        public static partial void northstarsharp_packed_byte_array_decompress_dynamic(scoped in northstar_packed_byte_array p_src, long p_buffer_size, int p_mode, out northstar_packed_byte_array r_dst);

        // Dictionary

        public static partial northstar_bool northstarsharp_dictionary_try_get_value(scoped ref northstar_dictionary p_self,
            scoped in northstar_variant p_key,
            out northstar_variant r_value);

        public static partial void northstarsharp_dictionary_set_value(ref northstar_dictionary p_self, in northstar_variant p_key,
            in northstar_variant p_value);

        public static partial void northstarsharp_dictionary_keys(scoped ref northstar_dictionary p_self, out northstar_array r_dest);

        public static partial void northstarsharp_dictionary_values(scoped ref northstar_dictionary p_self, out northstar_array r_dest);

        public static partial int northstarsharp_dictionary_count(ref northstar_dictionary p_self);

        public static partial void northstarsharp_dictionary_key_value_pair_at(scoped ref northstar_dictionary p_self, int p_index,
            out northstar_variant r_key, out northstar_variant r_value);

        public static partial void northstarsharp_dictionary_add(ref northstar_dictionary p_self, in northstar_variant p_key,
            in northstar_variant p_value);

        public static partial void northstarsharp_dictionary_clear(ref northstar_dictionary p_self);

        public static partial northstar_bool northstarsharp_dictionary_contains_key(ref northstar_dictionary p_self,
            in northstar_variant p_key);

        public static partial void northstarsharp_dictionary_duplicate(scoped ref northstar_dictionary p_self, northstar_bool p_deep,
            out northstar_dictionary r_dest);

        public static partial void northstarsharp_dictionary_merge(ref northstar_dictionary p_self, in northstar_dictionary p_dictionary, northstar_bool p_overwrite);

        public static partial northstar_bool northstarsharp_dictionary_recursive_equal(ref northstar_dictionary p_self, in northstar_dictionary p_other);

        public static partial northstar_bool northstarsharp_dictionary_remove_key(ref northstar_dictionary p_self,
            in northstar_variant p_key);

        public static partial void northstarsharp_dictionary_make_read_only(ref northstar_dictionary p_self);

        public static partial void northstarsharp_dictionary_set_typed(
            ref northstar_dictionary p_self,
            uint p_key_type,
            in northstar_string_name p_key_class_name,
            in northstar_ref p_key_script,
            uint p_value_type,
            in northstar_string_name p_value_class_name,
            in northstar_ref p_value_script);

        public static partial northstar_bool northstarsharp_dictionary_is_typed_key(ref northstar_dictionary p_self);

        public static partial northstar_bool northstarsharp_dictionary_is_typed_value(ref northstar_dictionary p_self);

        public static partial uint northstarsharp_dictionary_get_typed_key_builtin(ref northstar_dictionary p_self);

        public static partial uint northstarsharp_dictionary_get_typed_value_builtin(ref northstar_dictionary p_self);

        public static partial void northstarsharp_dictionary_get_typed_key_class_name(ref northstar_dictionary p_self, out northstar_string_name r_dest);

        public static partial void northstarsharp_dictionary_get_typed_value_class_name(ref northstar_dictionary p_self, out northstar_string_name r_dest);

        public static partial void northstarsharp_dictionary_get_typed_key_script(ref northstar_dictionary p_self, out northstar_variant r_dest);

        public static partial void northstarsharp_dictionary_get_typed_value_script(ref northstar_dictionary p_self, out northstar_variant r_dest);

        public static partial void northstarsharp_dictionary_to_string(scoped ref northstar_dictionary p_self, out northstar_string r_str);

        // StringExtensions

        public static partial void northstarsharp_string_simplify_path(scoped in northstar_string p_self,
            out northstar_string r_simplified_path);

        public static partial void northstarsharp_string_capitalize(scoped in northstar_string p_self,
            out northstar_string r_capitalized);

        public static partial void northstarsharp_string_to_camel_case(scoped in northstar_string p_self,
            out northstar_string r_camel_case);

        public static partial void northstarsharp_string_to_pascal_case(scoped in northstar_string p_self,
            out northstar_string r_pascal_case);

        public static partial void northstarsharp_string_to_snake_case(scoped in northstar_string p_self,
            out northstar_string r_snake_case);

        public static partial void northstarsharp_string_to_kebab_case(scoped in northstar_string p_self,
            out northstar_string r_kebab_case);

        // NodePath

        public static partial void northstarsharp_node_path_get_as_property_path(in northstar_node_path p_self,
            ref northstar_node_path r_dest);

        public static partial void northstarsharp_node_path_get_concatenated_names(scoped in northstar_node_path p_self,
            out northstar_string r_names);

        public static partial void northstarsharp_node_path_get_concatenated_subnames(scoped in northstar_node_path p_self,
            out northstar_string r_subnames);

        public static partial void northstarsharp_node_path_get_name(scoped in northstar_node_path p_self, int p_idx,
            out northstar_string r_name);

        public static partial int northstarsharp_node_path_get_name_count(in northstar_node_path p_self);

        public static partial void northstarsharp_node_path_get_subname(scoped in northstar_node_path p_self, int p_idx,
            out northstar_string r_subname);

        public static partial int northstarsharp_node_path_get_subname_count(in northstar_node_path p_self);

        public static partial northstar_bool northstarsharp_node_path_is_absolute(in northstar_node_path p_self);

        public static partial northstar_bool northstarsharp_node_path_equals(in northstar_node_path p_self, in northstar_node_path p_other);

        public static partial int northstarsharp_node_path_hash(in northstar_node_path p_self);

        // GD, etc

        internal static partial void northstarsharp_bytes_to_var(scoped in northstar_packed_byte_array p_bytes,
            northstar_bool p_allow_objects,
            out northstar_variant r_ret);

        internal static partial void northstarsharp_convert(scoped in northstar_variant p_what, int p_type,
            out northstar_variant r_ret);

        internal static partial int northstarsharp_hash(in northstar_variant p_var);

        internal static partial IntPtr northstarsharp_instance_from_id(ulong p_instance_id);

        internal static partial void northstarsharp_print(in northstar_string p_what);

        public static partial void northstarsharp_print_rich(in northstar_string p_what);

        internal static partial void northstarsharp_printerr(in northstar_string p_what);

        internal static partial void northstarsharp_printraw(in northstar_string p_what);

        internal static partial void northstarsharp_prints(in northstar_string p_what);

        internal static partial void northstarsharp_printt(in northstar_string p_what);

        internal static partial float northstarsharp_randf();

        internal static partial uint northstarsharp_randi();

        internal static partial void northstarsharp_randomize();

        internal static partial double northstarsharp_randf_range(double from, double to);

        internal static partial double northstarsharp_randfn(double mean, double deviation);

        internal static partial int northstarsharp_randi_range(int from, int to);

        internal static partial uint northstarsharp_rand_from_seed(ulong seed, out ulong newSeed);

        internal static partial void northstarsharp_seed(ulong seed);

        internal static partial void northstarsharp_weakref(IntPtr p_obj, out northstar_ref r_weak_ref);

        internal static partial void northstarsharp_str_to_var(scoped in northstar_string p_str, out northstar_variant r_ret);

        internal static partial void northstarsharp_var_to_bytes(scoped in northstar_variant p_what, northstar_bool p_full_objects,
            out northstar_packed_byte_array r_bytes);

        internal static partial void northstarsharp_var_to_str(scoped in northstar_variant p_var, out northstar_string r_ret);

        internal static partial void northstarsharp_err_print_error(in northstar_string p_function, in northstar_string p_file, int p_line, in northstar_string p_error, in northstar_string p_message = default, northstar_bool p_editor_notify = northstar_bool.False, northstar_error_handler_type p_type = northstar_error_handler_type.ERR_HANDLER_ERROR);

        // Object

        public static partial void northstarsharp_object_to_string(IntPtr ptr, out northstar_string r_str);
    }
}

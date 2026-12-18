#pragma warning disable CA1707 // Identifiers should not contain underscores
#pragma warning disable IDE1006 // Naming rule violation
// ReSharper disable InconsistentNaming

using System;
using System.Runtime.CompilerServices;
using Northstar.Collections;


#nullable enable

namespace Northstar.NativeInterop
{
    public static partial class VariantUtils
    {
        public static northstar_variant CreateFromRid(Rid from)
            => new() { Type = Variant.Type.Rid, Rid = from };

        public static northstar_variant CreateFromBool(bool from)
            => new() { Type = Variant.Type.Bool, Bool = from.ToNorthstarBool() };

        public static northstar_variant CreateFromInt(long from)
            => new() { Type = Variant.Type.Int, Int = from };

        public static northstar_variant CreateFromInt(ulong from)
            => new() { Type = Variant.Type.Int, Int = (long)from };

        public static northstar_variant CreateFromFloat(double from)
            => new() { Type = Variant.Type.Float, Float = from };

        public static northstar_variant CreateFromVector2(Vector2 from)
            => new() { Type = Variant.Type.Vector2, Vector2 = from };

        public static northstar_variant CreateFromVector2I(Vector2I from)
            => new() { Type = Variant.Type.Vector2I, Vector2I = from };

        public static northstar_variant CreateFromVector3(Vector3 from)
            => new() { Type = Variant.Type.Vector3, Vector3 = from };

        public static northstar_variant CreateFromVector3I(Vector3I from)
            => new() { Type = Variant.Type.Vector3I, Vector3I = from };

        public static northstar_variant CreateFromVector4(Vector4 from)
            => new() { Type = Variant.Type.Vector4, Vector4 = from };

        public static northstar_variant CreateFromVector4I(Vector4I from)
            => new() { Type = Variant.Type.Vector4I, Vector4I = from };

        public static northstar_variant CreateFromRect2(Rect2 from)
            => new() { Type = Variant.Type.Rect2, Rect2 = from };

        public static northstar_variant CreateFromRect2I(Rect2I from)
            => new() { Type = Variant.Type.Rect2I, Rect2I = from };

        public static northstar_variant CreateFromQuaternion(Quaternion from)
            => new() { Type = Variant.Type.Quaternion, Quaternion = from };

        public static northstar_variant CreateFromColor(Color from)
            => new() { Type = Variant.Type.Color, Color = from };

        public static northstar_variant CreateFromPlane(Plane from)
            => new() { Type = Variant.Type.Plane, Plane = from };

        public static northstar_variant CreateFromTransform2D(Transform2D from)
        {
            NativeFuncs.northstarsharp_variant_new_transform2d(out northstar_variant ret, from);
            return ret;
        }

        public static northstar_variant CreateFromBasis(Basis from)
        {
            NativeFuncs.northstarsharp_variant_new_basis(out northstar_variant ret, from);
            return ret;
        }

        public static northstar_variant CreateFromTransform3D(Transform3D from)
        {
            NativeFuncs.northstarsharp_variant_new_transform3d(out northstar_variant ret, from);
            return ret;
        }

        public static northstar_variant CreateFromProjection(Projection from)
        {
            NativeFuncs.northstarsharp_variant_new_projection(out northstar_variant ret, from);
            return ret;
        }

        public static northstar_variant CreateFromAabb(Aabb from)
        {
            NativeFuncs.northstarsharp_variant_new_aabb(out northstar_variant ret, from);
            return ret;
        }

        // Explicit name to make it very clear
        public static northstar_variant CreateFromCallableTakingOwnershipOfDisposableValue(northstar_callable from)
            => new() { Type = Variant.Type.Callable, Callable = from };

        [MethodImpl(MethodImplOptions.AggressiveInlining)]
        public static northstar_variant CreateFromCallable(Callable from)
            => CreateFromCallableTakingOwnershipOfDisposableValue(
                Marshaling.ConvertCallableToNative(from));

        // Explicit name to make it very clear
        public static northstar_variant CreateFromSignalTakingOwnershipOfDisposableValue(northstar_signal from)
            => new() { Type = Variant.Type.Signal, Signal = from };

        [MethodImpl(MethodImplOptions.AggressiveInlining)]
        public static northstar_variant CreateFromSignal(Signal from)
            => CreateFromSignalTakingOwnershipOfDisposableValue(
                Marshaling.ConvertSignalToNative(from));

        // Explicit name to make it very clear
        public static northstar_variant CreateFromStringTakingOwnershipOfDisposableValue(northstar_string from)
            => new() { Type = Variant.Type.String, String = from };

        [MethodImpl(MethodImplOptions.AggressiveInlining)]
        public static northstar_variant CreateFromString(string? from)
            => CreateFromStringTakingOwnershipOfDisposableValue(Marshaling.ConvertStringToNative(from));

        public static northstar_variant CreateFromPackedByteArray(scoped in northstar_packed_byte_array from)
        {
            NativeFuncs.northstarsharp_variant_new_packed_byte_array(out northstar_variant ret, from);
            return ret;
        }

        public static northstar_variant CreateFromPackedInt32Array(scoped in northstar_packed_int32_array from)
        {
            NativeFuncs.northstarsharp_variant_new_packed_int32_array(out northstar_variant ret, from);
            return ret;
        }

        public static northstar_variant CreateFromPackedInt64Array(scoped in northstar_packed_int64_array from)
        {
            NativeFuncs.northstarsharp_variant_new_packed_int64_array(out northstar_variant ret, from);
            return ret;
        }

        public static northstar_variant CreateFromPackedFloat32Array(scoped in northstar_packed_float32_array from)
        {
            NativeFuncs.northstarsharp_variant_new_packed_float32_array(out northstar_variant ret, from);
            return ret;
        }

        public static northstar_variant CreateFromPackedFloat64Array(scoped in northstar_packed_float64_array from)
        {
            NativeFuncs.northstarsharp_variant_new_packed_float64_array(out northstar_variant ret, from);
            return ret;
        }

        public static northstar_variant CreateFromPackedStringArray(scoped in northstar_packed_string_array from)
        {
            NativeFuncs.northstarsharp_variant_new_packed_string_array(out northstar_variant ret, from);
            return ret;
        }

        public static northstar_variant CreateFromPackedVector2Array(scoped in northstar_packed_vector2_array from)
        {
            NativeFuncs.northstarsharp_variant_new_packed_vector2_array(out northstar_variant ret, from);
            return ret;
        }

        public static northstar_variant CreateFromPackedVector3Array(scoped in northstar_packed_vector3_array from)
        {
            NativeFuncs.northstarsharp_variant_new_packed_vector3_array(out northstar_variant ret, from);
            return ret;
        }

        public static northstar_variant CreateFromPackedVector4Array(scoped in northstar_packed_vector4_array from)
        {
            NativeFuncs.northstarsharp_variant_new_packed_vector4_array(out northstar_variant ret, from);
            return ret;
        }

        public static northstar_variant CreateFromPackedColorArray(scoped in northstar_packed_color_array from)
        {
            NativeFuncs.northstarsharp_variant_new_packed_color_array(out northstar_variant ret, from);
            return ret;
        }

        [MethodImpl(MethodImplOptions.AggressiveInlining)]
        public static northstar_variant CreateFromPackedByteArray(scoped Span<byte> from)
        {
            using var nativePackedArray = Marshaling.ConvertSystemArrayToNativePackedByteArray(from);
            return CreateFromPackedByteArray(nativePackedArray);
        }

        [MethodImpl(MethodImplOptions.AggressiveInlining)]
        public static northstar_variant CreateFromPackedInt32Array(scoped Span<int> from)
        {
            using var nativePackedArray = Marshaling.ConvertSystemArrayToNativePackedInt32Array(from);
            return CreateFromPackedInt32Array(nativePackedArray);
        }

        [MethodImpl(MethodImplOptions.AggressiveInlining)]
        public static northstar_variant CreateFromPackedInt64Array(scoped Span<long> from)
        {
            using var nativePackedArray = Marshaling.ConvertSystemArrayToNativePackedInt64Array(from);
            return CreateFromPackedInt64Array(nativePackedArray);
        }

        [MethodImpl(MethodImplOptions.AggressiveInlining)]
        public static northstar_variant CreateFromPackedFloat32Array(scoped Span<float> from)
        {
            using var nativePackedArray = Marshaling.ConvertSystemArrayToNativePackedFloat32Array(from);
            return CreateFromPackedFloat32Array(nativePackedArray);
        }

        [MethodImpl(MethodImplOptions.AggressiveInlining)]
        public static northstar_variant CreateFromPackedFloat64Array(scoped Span<double> from)
        {
            using var nativePackedArray = Marshaling.ConvertSystemArrayToNativePackedFloat64Array(from);
            return CreateFromPackedFloat64Array(nativePackedArray);
        }

        [MethodImpl(MethodImplOptions.AggressiveInlining)]
        public static northstar_variant CreateFromPackedStringArray(scoped Span<string> from)
        {
            using var nativePackedArray = Marshaling.ConvertSystemArrayToNativePackedStringArray(from);
            return CreateFromPackedStringArray(nativePackedArray);
        }

        [MethodImpl(MethodImplOptions.AggressiveInlining)]
        public static northstar_variant CreateFromPackedVector2Array(scoped Span<Vector2> from)
        {
            using var nativePackedArray = Marshaling.ConvertSystemArrayToNativePackedVector2Array(from);
            return CreateFromPackedVector2Array(nativePackedArray);
        }

        [MethodImpl(MethodImplOptions.AggressiveInlining)]
        public static northstar_variant CreateFromPackedVector3Array(scoped Span<Vector3> from)
        {
            using var nativePackedArray = Marshaling.ConvertSystemArrayToNativePackedVector3Array(from);
            return CreateFromPackedVector3Array(nativePackedArray);
        }

        [MethodImpl(MethodImplOptions.AggressiveInlining)]
        public static northstar_variant CreateFromPackedVector4Array(scoped Span<Vector4> from)
        {
            using var nativePackedArray = Marshaling.ConvertSystemArrayToNativePackedVector4Array(from);
            return CreateFromPackedVector4Array(nativePackedArray);
        }

        [MethodImpl(MethodImplOptions.AggressiveInlining)]
        public static northstar_variant CreateFromPackedColorArray(scoped Span<Color> from)
        {
            using var nativePackedArray = Marshaling.ConvertSystemArrayToNativePackedColorArray(from);
            return CreateFromPackedColorArray(nativePackedArray);
        }

        public static northstar_variant CreateFromSystemArrayOfStringName(scoped Span<StringName> from)
        {
#pragma warning disable CA2265 // Comparing a span to 'null' might be redundant.
            if (from == null)
                return default;
#pragma warning restore CA2265
            using var fromNorthstar = new Collections.Array(from);
            return CreateFromArray((northstar_array)fromNorthstar.NativeValue);
        }

        public static northstar_variant CreateFromSystemArrayOfNodePath(scoped Span<NodePath> from)
        {
#pragma warning disable CA2265 // Comparing a span to 'null' might be redundant.
            if (from == null)
                return default;
#pragma warning restore CA2265
            using var fromNorthstar = new Collections.Array(from);
            return CreateFromArray((northstar_array)fromNorthstar.NativeValue);
        }

        public static northstar_variant CreateFromSystemArrayOfRid(scoped Span<Rid> from)
        {
#pragma warning disable CA2265 // Comparing a span to 'null' might be redundant.
            if (from == null)
                return default;
#pragma warning restore CA2265
            using var fromNorthstar = new Collections.Array(from);
            return CreateFromArray((northstar_array)fromNorthstar.NativeValue);
        }

        public static northstar_variant CreateFromSystemArrayOfNorthstarObject(NorthstarObject[]? from)
        {
            if (from == null)
                return default; // Nil
            using var fromNorthstar = new Collections.Array(from);
            return CreateFromArray((northstar_array)fromNorthstar.NativeValue);
        }

        public static northstar_variant CreateFromArray(scoped in northstar_array from)
        {
            NativeFuncs.northstarsharp_variant_new_array(out northstar_variant ret, from);
            return ret;
        }

        [MethodImpl(MethodImplOptions.AggressiveInlining)]
        public static northstar_variant CreateFromArray(Collections.Array? from)
            => from != null ? CreateFromArray((northstar_array)from.NativeValue) : default;

        [MethodImpl(MethodImplOptions.AggressiveInlining)]
        public static northstar_variant CreateFromArray<[MustBeVariant] T>(Array<T>? from)
            => from != null ? CreateFromArray((northstar_array)((Collections.Array)from).NativeValue) : default;

        public static northstar_variant CreateFromDictionary(scoped in northstar_dictionary from)
        {
            NativeFuncs.northstarsharp_variant_new_dictionary(out northstar_variant ret, from);
            return ret;
        }

        [MethodImpl(MethodImplOptions.AggressiveInlining)]
        public static northstar_variant CreateFromDictionary(Dictionary? from)
            => from != null ? CreateFromDictionary((northstar_dictionary)from.NativeValue) : default;

        [MethodImpl(MethodImplOptions.AggressiveInlining)]
        public static northstar_variant CreateFromDictionary<[MustBeVariant] TKey, [MustBeVariant] TValue>(Dictionary<TKey, TValue>? from)
            => from != null ? CreateFromDictionary((northstar_dictionary)((Dictionary)from).NativeValue) : default;

        public static northstar_variant CreateFromStringName(scoped in northstar_string_name from)
        {
            NativeFuncs.northstarsharp_variant_new_string_name(out northstar_variant ret, from);
            return ret;
        }

        [MethodImpl(MethodImplOptions.AggressiveInlining)]
        public static northstar_variant CreateFromStringName(StringName? from)
            => from != null ? CreateFromStringName((northstar_string_name)from.NativeValue) : default;

        public static northstar_variant CreateFromNodePath(scoped in northstar_node_path from)
        {
            NativeFuncs.northstarsharp_variant_new_node_path(out northstar_variant ret, from);
            return ret;
        }

        [MethodImpl(MethodImplOptions.AggressiveInlining)]
        public static northstar_variant CreateFromNodePath(NodePath? from)
            => from != null ? CreateFromNodePath((northstar_node_path)from.NativeValue) : default;

        public static northstar_variant CreateFromNorthstarObjectPtr(IntPtr from)
        {
            if (from == IntPtr.Zero)
                return new northstar_variant();
            NativeFuncs.northstarsharp_variant_new_object(out northstar_variant ret, from);
            return ret;
        }

        [MethodImpl(MethodImplOptions.AggressiveInlining)]
        public static northstar_variant CreateFromNorthstarObject(NorthstarObject? from)
            => from != null ? CreateFromNorthstarObjectPtr(NorthstarObject.GetPtr(from)) : default;

        // We avoid the internal call if the stored type is the same we want.

        public static bool ConvertToBool(in northstar_variant p_var)
            => p_var.Type == Variant.Type.Bool ?
                p_var.Bool.ToBool() :
                NativeFuncs.northstarsharp_variant_as_bool(p_var).ToBool();

        public static char ConvertToChar(in northstar_variant p_var)
            => (char)(p_var.Type == Variant.Type.Int ?
                p_var.Int :
                NativeFuncs.northstarsharp_variant_as_int(p_var));

        public static sbyte ConvertToInt8(in northstar_variant p_var)
            => (sbyte)(p_var.Type == Variant.Type.Int ?
                p_var.Int :
                NativeFuncs.northstarsharp_variant_as_int(p_var));

        public static short ConvertToInt16(in northstar_variant p_var)
            => (short)(p_var.Type == Variant.Type.Int ?
                p_var.Int :
                NativeFuncs.northstarsharp_variant_as_int(p_var));

        public static int ConvertToInt32(in northstar_variant p_var)
            => (int)(p_var.Type == Variant.Type.Int ?
                p_var.Int :
                NativeFuncs.northstarsharp_variant_as_int(p_var));

        public static long ConvertToInt64(in northstar_variant p_var)
            => p_var.Type == Variant.Type.Int ? p_var.Int : NativeFuncs.northstarsharp_variant_as_int(p_var);

        public static byte ConvertToUInt8(in northstar_variant p_var)
            => (byte)(p_var.Type == Variant.Type.Int ?
                p_var.Int :
                NativeFuncs.northstarsharp_variant_as_int(p_var));

        public static ushort ConvertToUInt16(in northstar_variant p_var)
            => (ushort)(p_var.Type == Variant.Type.Int ?
                p_var.Int :
                NativeFuncs.northstarsharp_variant_as_int(p_var));

        public static uint ConvertToUInt32(in northstar_variant p_var)
            => (uint)(p_var.Type == Variant.Type.Int ?
                p_var.Int :
                NativeFuncs.northstarsharp_variant_as_int(p_var));

        public static ulong ConvertToUInt64(in northstar_variant p_var)
            => (ulong)(p_var.Type == Variant.Type.Int ?
                p_var.Int :
                NativeFuncs.northstarsharp_variant_as_int(p_var));

        public static float ConvertToFloat32(in northstar_variant p_var)
            => (float)(p_var.Type == Variant.Type.Float ?
                p_var.Float :
                NativeFuncs.northstarsharp_variant_as_float(p_var));

        public static double ConvertToFloat64(in northstar_variant p_var)
            => p_var.Type == Variant.Type.Float ?
                p_var.Float :
                NativeFuncs.northstarsharp_variant_as_float(p_var);

        public static Vector2 ConvertToVector2(in northstar_variant p_var)
            => p_var.Type == Variant.Type.Vector2 ?
                p_var.Vector2 :
                NativeFuncs.northstarsharp_variant_as_vector2(p_var);

        public static Vector2I ConvertToVector2I(in northstar_variant p_var)
            => p_var.Type == Variant.Type.Vector2I ?
                p_var.Vector2I :
                NativeFuncs.northstarsharp_variant_as_vector2i(p_var);

        public static Rect2 ConvertToRect2(in northstar_variant p_var)
            => p_var.Type == Variant.Type.Rect2 ?
                p_var.Rect2 :
                NativeFuncs.northstarsharp_variant_as_rect2(p_var);

        public static Rect2I ConvertToRect2I(in northstar_variant p_var)
            => p_var.Type == Variant.Type.Rect2I ?
                p_var.Rect2I :
                NativeFuncs.northstarsharp_variant_as_rect2i(p_var);

        public static unsafe Transform2D ConvertToTransform2D(in northstar_variant p_var)
            => p_var.Type == Variant.Type.Transform2D ?
                *p_var.Transform2D :
                NativeFuncs.northstarsharp_variant_as_transform2d(p_var);

        public static Vector3 ConvertToVector3(in northstar_variant p_var)
            => p_var.Type == Variant.Type.Vector3 ?
                p_var.Vector3 :
                NativeFuncs.northstarsharp_variant_as_vector3(p_var);

        public static Vector3I ConvertToVector3I(in northstar_variant p_var)
            => p_var.Type == Variant.Type.Vector3I ?
                p_var.Vector3I :
                NativeFuncs.northstarsharp_variant_as_vector3i(p_var);

        public static unsafe Vector4 ConvertToVector4(in northstar_variant p_var)
            => p_var.Type == Variant.Type.Vector4 ?
                p_var.Vector4 :
                NativeFuncs.northstarsharp_variant_as_vector4(p_var);

        public static unsafe Vector4I ConvertToVector4I(in northstar_variant p_var)
            => p_var.Type == Variant.Type.Vector4I ?
                p_var.Vector4I :
                NativeFuncs.northstarsharp_variant_as_vector4i(p_var);

        public static unsafe Basis ConvertToBasis(in northstar_variant p_var)
            => p_var.Type == Variant.Type.Basis ?
                *p_var.Basis :
                NativeFuncs.northstarsharp_variant_as_basis(p_var);

        public static Quaternion ConvertToQuaternion(in northstar_variant p_var)
            => p_var.Type == Variant.Type.Quaternion ?
                p_var.Quaternion :
                NativeFuncs.northstarsharp_variant_as_quaternion(p_var);

        public static unsafe Transform3D ConvertToTransform3D(in northstar_variant p_var)
            => p_var.Type == Variant.Type.Transform3D ?
                *p_var.Transform3D :
                NativeFuncs.northstarsharp_variant_as_transform3d(p_var);

        public static unsafe Projection ConvertToProjection(in northstar_variant p_var)
            => p_var.Type == Variant.Type.Projection ?
                *p_var.Projection :
                NativeFuncs.northstarsharp_variant_as_projection(p_var);

        public static unsafe Aabb ConvertToAabb(in northstar_variant p_var)
            => p_var.Type == Variant.Type.Aabb ?
                *p_var.Aabb :
                NativeFuncs.northstarsharp_variant_as_aabb(p_var);

        public static Color ConvertToColor(in northstar_variant p_var)
            => p_var.Type == Variant.Type.Color ?
                p_var.Color :
                NativeFuncs.northstarsharp_variant_as_color(p_var);

        public static Plane ConvertToPlane(in northstar_variant p_var)
            => p_var.Type == Variant.Type.Plane ?
                p_var.Plane :
                NativeFuncs.northstarsharp_variant_as_plane(p_var);

        public static Rid ConvertToRid(in northstar_variant p_var)
            => p_var.Type == Variant.Type.Rid ?
                p_var.Rid :
                NativeFuncs.northstarsharp_variant_as_rid(p_var);

        public static IntPtr ConvertToNorthstarObjectPtr(in northstar_variant p_var)
        {
            if (p_var.Type != Variant.Type.Object || p_var.ObjectId == 0)
            {
                return IntPtr.Zero;
            }

            return NativeFuncs.northstarsharp_instance_from_id(p_var.ObjectId);
        }

        [MethodImpl(MethodImplOptions.AggressiveInlining)]
        public static NorthstarObject ConvertToNorthstarObject(in northstar_variant p_var)
            => InteropUtils.UnmanagedGetManaged(ConvertToNorthstarObjectPtr(p_var));

        public static string ConvertToString(in northstar_variant p_var)
        {
            switch (p_var.Type)
            {
                case Variant.Type.Nil:
                    return ""; // Otherwise, Variant -> String would return the string "Null"
                case Variant.Type.String:
                {
                    // We avoid the internal call if the stored type is the same we want.
                    return Marshaling.ConvertStringToManaged(p_var.String);
                }
                default:
                {
                    using northstar_string northstarString = NativeFuncs.northstarsharp_variant_as_string(p_var);
                    return Marshaling.ConvertStringToManaged(northstarString);
                }
            }
        }

        public static northstar_string_name ConvertToNativeStringName(scoped in northstar_variant p_var)
            => p_var.Type == Variant.Type.StringName ?
                NativeFuncs.northstarsharp_string_name_new_copy(p_var.StringName) :
                NativeFuncs.northstarsharp_variant_as_string_name(p_var);

        [MethodImpl(MethodImplOptions.AggressiveInlining)]
        public static StringName ConvertToStringName(in northstar_variant p_var)
            => StringName.CreateTakingOwnershipOfDisposableValue(ConvertToNativeStringName(p_var));

        public static northstar_node_path ConvertToNativeNodePath(scoped in northstar_variant p_var)
            => p_var.Type == Variant.Type.NodePath ?
                NativeFuncs.northstarsharp_node_path_new_copy(p_var.NodePath) :
                NativeFuncs.northstarsharp_variant_as_node_path(p_var);

        [MethodImpl(MethodImplOptions.AggressiveInlining)]
        public static NodePath ConvertToNodePath(in northstar_variant p_var)
            => NodePath.CreateTakingOwnershipOfDisposableValue(ConvertToNativeNodePath(p_var));

        [MethodImpl(MethodImplOptions.AggressiveInlining)]
        public static northstar_callable ConvertToNativeCallable(scoped in northstar_variant p_var)
            => NativeFuncs.northstarsharp_variant_as_callable(p_var);

        [MethodImpl(MethodImplOptions.AggressiveInlining)]
        public static Callable ConvertToCallable(in northstar_variant p_var)
        {
            using var callable = ConvertToNativeCallable(p_var);
            return Marshaling.ConvertCallableToManaged(callable);
        }

        [MethodImpl(MethodImplOptions.AggressiveInlining)]
        public static northstar_signal ConvertToNativeSignal(scoped in northstar_variant p_var)
            => NativeFuncs.northstarsharp_variant_as_signal(p_var);

        [MethodImpl(MethodImplOptions.AggressiveInlining)]
        public static Signal ConvertToSignal(in northstar_variant p_var)
        {
            using var signal = ConvertToNativeSignal(p_var);
            return Marshaling.ConvertSignalToManaged(signal);
        }

        public static northstar_array ConvertToNativeArray(scoped in northstar_variant p_var)
            => p_var.Type == Variant.Type.Array ?
                NativeFuncs.northstarsharp_array_new_copy(p_var.Array) :
                NativeFuncs.northstarsharp_variant_as_array(p_var);

        [MethodImpl(MethodImplOptions.AggressiveInlining)]
        public static Collections.Array ConvertToArray(in northstar_variant p_var)
            => Collections.Array.CreateTakingOwnershipOfDisposableValue(ConvertToNativeArray(p_var));

        [MethodImpl(MethodImplOptions.AggressiveInlining)]
        public static Array<T> ConvertToArray<[MustBeVariant] T>(in northstar_variant p_var)
            => Array<T>.CreateTakingOwnershipOfDisposableValue(ConvertToNativeArray(p_var));

        public static northstar_dictionary ConvertToNativeDictionary(scoped in northstar_variant p_var)
            => p_var.Type == Variant.Type.Dictionary ?
                NativeFuncs.northstarsharp_dictionary_new_copy(p_var.Dictionary) :
                NativeFuncs.northstarsharp_variant_as_dictionary(p_var);

        [MethodImpl(MethodImplOptions.AggressiveInlining)]
        public static Dictionary ConvertToDictionary(in northstar_variant p_var)
            => Dictionary.CreateTakingOwnershipOfDisposableValue(ConvertToNativeDictionary(p_var));

        [MethodImpl(MethodImplOptions.AggressiveInlining)]
        public static Dictionary<TKey, TValue> ConvertToDictionary<[MustBeVariant] TKey, [MustBeVariant] TValue>(in northstar_variant p_var)
            => Dictionary<TKey, TValue>.CreateTakingOwnershipOfDisposableValue(ConvertToNativeDictionary(p_var));

        public static byte[] ConvertAsPackedByteArrayToSystemArray(in northstar_variant p_var)
        {
            using var packedArray = NativeFuncs.northstarsharp_variant_as_packed_byte_array(p_var);
            return Marshaling.ConvertNativePackedByteArrayToSystemArray(packedArray);
        }

        public static int[] ConvertAsPackedInt32ArrayToSystemArray(in northstar_variant p_var)
        {
            using var packedArray = NativeFuncs.northstarsharp_variant_as_packed_int32_array(p_var);
            return Marshaling.ConvertNativePackedInt32ArrayToSystemArray(packedArray);
        }

        public static long[] ConvertAsPackedInt64ArrayToSystemArray(in northstar_variant p_var)
        {
            using var packedArray = NativeFuncs.northstarsharp_variant_as_packed_int64_array(p_var);
            return Marshaling.ConvertNativePackedInt64ArrayToSystemArray(packedArray);
        }

        public static float[] ConvertAsPackedFloat32ArrayToSystemArray(in northstar_variant p_var)
        {
            using var packedArray = NativeFuncs.northstarsharp_variant_as_packed_float32_array(p_var);
            return Marshaling.ConvertNativePackedFloat32ArrayToSystemArray(packedArray);
        }

        public static double[] ConvertAsPackedFloat64ArrayToSystemArray(in northstar_variant p_var)
        {
            using var packedArray = NativeFuncs.northstarsharp_variant_as_packed_float64_array(p_var);
            return Marshaling.ConvertNativePackedFloat64ArrayToSystemArray(packedArray);
        }

        public static string[] ConvertAsPackedStringArrayToSystemArray(in northstar_variant p_var)
        {
            using var packedArray = NativeFuncs.northstarsharp_variant_as_packed_string_array(p_var);
            return Marshaling.ConvertNativePackedStringArrayToSystemArray(packedArray);
        }

        public static Vector2[] ConvertAsPackedVector2ArrayToSystemArray(in northstar_variant p_var)
        {
            using var packedArray = NativeFuncs.northstarsharp_variant_as_packed_vector2_array(p_var);
            return Marshaling.ConvertNativePackedVector2ArrayToSystemArray(packedArray);
        }

        public static Vector3[] ConvertAsPackedVector3ArrayToSystemArray(in northstar_variant p_var)
        {
            using var packedArray = NativeFuncs.northstarsharp_variant_as_packed_vector3_array(p_var);
            return Marshaling.ConvertNativePackedVector3ArrayToSystemArray(packedArray);
        }

        public static Vector4[] ConvertAsPackedVector4ArrayToSystemArray(in northstar_variant p_var)
        {
            using var packedArray = NativeFuncs.northstarsharp_variant_as_packed_vector4_array(p_var);
            return Marshaling.ConvertNativePackedVector4ArrayToSystemArray(packedArray);
        }

        public static Color[] ConvertAsPackedColorArrayToSystemArray(in northstar_variant p_var)
        {
            using var packedArray = NativeFuncs.northstarsharp_variant_as_packed_color_array(p_var);
            return Marshaling.ConvertNativePackedColorArrayToSystemArray(packedArray);
        }

        public static StringName[] ConvertToSystemArrayOfStringName(in northstar_variant p_var)
        {
            using var northstarArray = NativeFuncs.northstarsharp_variant_as_array(p_var);
            return Marshaling.ConvertNativeNorthstarArrayToSystemArrayOfStringName(northstarArray);
        }

        public static NodePath[] ConvertToSystemArrayOfNodePath(in northstar_variant p_var)
        {
            using var northstarArray = NativeFuncs.northstarsharp_variant_as_array(p_var);
            return Marshaling.ConvertNativeNorthstarArrayToSystemArrayOfNodePath(northstarArray);
        }

        public static Rid[] ConvertToSystemArrayOfRid(in northstar_variant p_var)
        {
            using var northstarArray = NativeFuncs.northstarsharp_variant_as_array(p_var);
            return Marshaling.ConvertNativeNorthstarArrayToSystemArrayOfRid(northstarArray);
        }

        public static T[] ConvertToSystemArrayOfNorthstarObject<T>(in northstar_variant p_var)
            where T : NorthstarObject
        {
            using var northstarArray = NativeFuncs.northstarsharp_variant_as_array(p_var);
            return Marshaling.ConvertNativeNorthstarArrayToSystemArrayOfNorthstarObjectType<T>(northstarArray);
        }
    }
}

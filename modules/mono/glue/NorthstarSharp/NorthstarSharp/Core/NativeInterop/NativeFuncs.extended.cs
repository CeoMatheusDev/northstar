#pragma warning disable CA1707 // Identifiers should not contain underscores
#pragma warning disable IDE1006 // Naming rule violation
// ReSharper disable InconsistentNaming

namespace Northstar.NativeInterop
{
    public static partial class NativeFuncs
    {
        public static northstar_variant northstarsharp_variant_new_copy(scoped in northstar_variant src)
        {
            switch (src.Type)
            {
                case Variant.Type.Nil:
                    return default;
                case Variant.Type.Bool:
                    return new northstar_variant() { Bool = src.Bool, Type = Variant.Type.Bool };
                case Variant.Type.Int:
                    return new northstar_variant() { Int = src.Int, Type = Variant.Type.Int };
                case Variant.Type.Float:
                    return new northstar_variant() { Float = src.Float, Type = Variant.Type.Float };
                case Variant.Type.Vector2:
                    return new northstar_variant() { Vector2 = src.Vector2, Type = Variant.Type.Vector2 };
                case Variant.Type.Vector2I:
                    return new northstar_variant() { Vector2I = src.Vector2I, Type = Variant.Type.Vector2I };
                case Variant.Type.Rect2:
                    return new northstar_variant() { Rect2 = src.Rect2, Type = Variant.Type.Rect2 };
                case Variant.Type.Rect2I:
                    return new northstar_variant() { Rect2I = src.Rect2I, Type = Variant.Type.Rect2I };
                case Variant.Type.Vector3:
                    return new northstar_variant() { Vector3 = src.Vector3, Type = Variant.Type.Vector3 };
                case Variant.Type.Vector3I:
                    return new northstar_variant() { Vector3I = src.Vector3I, Type = Variant.Type.Vector3I };
                case Variant.Type.Vector4:
                    return new northstar_variant() { Vector4 = src.Vector4, Type = Variant.Type.Vector4 };
                case Variant.Type.Vector4I:
                    return new northstar_variant() { Vector4I = src.Vector4I, Type = Variant.Type.Vector4I };
                case Variant.Type.Plane:
                    return new northstar_variant() { Plane = src.Plane, Type = Variant.Type.Plane };
                case Variant.Type.Quaternion:
                    return new northstar_variant() { Quaternion = src.Quaternion, Type = Variant.Type.Quaternion };
                case Variant.Type.Color:
                    return new northstar_variant() { Color = src.Color, Type = Variant.Type.Color };
                case Variant.Type.Rid:
                    return new northstar_variant() { Rid = src.Rid, Type = Variant.Type.Rid };
            }

            northstarsharp_variant_new_copy(out northstar_variant ret, src);
            return ret;
        }

        public static northstar_string_name northstarsharp_string_name_new_copy(scoped in northstar_string_name src)
        {
            if (src.IsEmpty)
                return default;
            northstarsharp_string_name_new_copy(out northstar_string_name ret, src);
            return ret;
        }

        public static northstar_node_path northstarsharp_node_path_new_copy(scoped in northstar_node_path src)
        {
            if (src.IsEmpty)
                return default;
            northstarsharp_node_path_new_copy(out northstar_node_path ret, src);
            return ret;
        }

        public static northstar_array northstarsharp_array_new()
        {
            northstarsharp_array_new(out northstar_array ret);
            return ret;
        }

        public static northstar_array northstarsharp_array_new_copy(scoped in northstar_array src)
        {
            northstarsharp_array_new_copy(out northstar_array ret, src);
            return ret;
        }

        public static northstar_dictionary northstarsharp_dictionary_new()
        {
            northstarsharp_dictionary_new(out northstar_dictionary ret);
            return ret;
        }

        public static northstar_dictionary northstarsharp_dictionary_new_copy(scoped in northstar_dictionary src)
        {
            northstarsharp_dictionary_new_copy(out northstar_dictionary ret, src);
            return ret;
        }

        public static northstar_string_name northstarsharp_string_name_new_from_string(string name)
        {
            using northstar_string src = Marshaling.ConvertStringToNative(name);
            northstarsharp_string_name_new_from_string(out northstar_string_name ret, src);
            return ret;
        }

        public static northstar_node_path northstarsharp_node_path_new_from_string(string name)
        {
            using northstar_string src = Marshaling.ConvertStringToNative(name);
            northstarsharp_node_path_new_from_string(out northstar_node_path ret, src);
            return ret;
        }
    }
}

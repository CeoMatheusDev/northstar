partial class ExportedFields
{
#pragma warning disable CS0109 // Disable warning about redundant 'new' keyword
#if TOOLS
    /// <summary>
    /// Get the default values for all properties declared in this class.
    /// This method is used by Northstar to determine the value that will be
    /// used by the inspector when resetting properties.
    /// Do not call this method.
    /// </summary>
    [global::System.ComponentModel.EditorBrowsable(global::System.ComponentModel.EditorBrowsableState.Never)]
    internal new static global::System.Collections.Generic.Dictionary<global::Northstar.StringName, global::Northstar.Variant> GetNorthstarPropertyDefaultValues()
    {
        var values = new global::System.Collections.Generic.Dictionary<global::Northstar.StringName, global::Northstar.Variant>(62);
        bool ___fieldBoolean_default_value = true;
        values.Add(PropertyName.@_fieldBoolean, global::Northstar.Variant.From<bool>(___fieldBoolean_default_value));
        char ___fieldChar_default_value = 'f';
        values.Add(PropertyName.@_fieldChar, global::Northstar.Variant.From<char>(___fieldChar_default_value));
        sbyte ___fieldSByte_default_value = 10;
        values.Add(PropertyName.@_fieldSByte, global::Northstar.Variant.From<sbyte>(___fieldSByte_default_value));
        short ___fieldInt16_default_value = 10;
        values.Add(PropertyName.@_fieldInt16, global::Northstar.Variant.From<short>(___fieldInt16_default_value));
        int ___fieldInt32_default_value = 10;
        values.Add(PropertyName.@_fieldInt32, global::Northstar.Variant.From<int>(___fieldInt32_default_value));
        long ___fieldInt64_default_value = -10_000;
        values.Add(PropertyName.@_fieldInt64, global::Northstar.Variant.From<long>(___fieldInt64_default_value));
        byte ___fieldByte_default_value = 10;
        values.Add(PropertyName.@_fieldByte, global::Northstar.Variant.From<byte>(___fieldByte_default_value));
        ushort ___fieldUInt16_default_value = 10;
        values.Add(PropertyName.@_fieldUInt16, global::Northstar.Variant.From<ushort>(___fieldUInt16_default_value));
        uint ___fieldUInt32_default_value = 10;
        values.Add(PropertyName.@_fieldUInt32, global::Northstar.Variant.From<uint>(___fieldUInt32_default_value));
        ulong ___fieldUInt64_default_value = 10;
        values.Add(PropertyName.@_fieldUInt64, global::Northstar.Variant.From<ulong>(___fieldUInt64_default_value));
        float ___fieldSingle_default_value = 10;
        values.Add(PropertyName.@_fieldSingle, global::Northstar.Variant.From<float>(___fieldSingle_default_value));
        double ___fieldDouble_default_value = 10;
        values.Add(PropertyName.@_fieldDouble, global::Northstar.Variant.From<double>(___fieldDouble_default_value));
        string ___fieldString_default_value = "foo";
        values.Add(PropertyName.@_fieldString, global::Northstar.Variant.From<string>(___fieldString_default_value));
        float ___fieldStaticImport_default_value = global::Northstar.Mathf.RadToDeg(2  * global::Northstar.Mathf.Pi);
        values.Add(PropertyName.@_fieldStaticImport, global::Northstar.Variant.From<float>(___fieldStaticImport_default_value));
        global::Northstar.Vector2 ___fieldVector2_default_value = new(10f, 10f);
        values.Add(PropertyName.@_fieldVector2, global::Northstar.Variant.From<global::Northstar.Vector2>(___fieldVector2_default_value));
        global::Northstar.Vector2I ___fieldVector2I_default_value = global::Northstar.Vector2I.Up;
        values.Add(PropertyName.@_fieldVector2I, global::Northstar.Variant.From<global::Northstar.Vector2I>(___fieldVector2I_default_value));
        global::Northstar.Rect2 ___fieldRect2_default_value = new(new global::Northstar.Vector2(10f, 10f), new global::Northstar.Vector2(10f, 10f));
        values.Add(PropertyName.@_fieldRect2, global::Northstar.Variant.From<global::Northstar.Rect2>(___fieldRect2_default_value));
        global::Northstar.Rect2I ___fieldRect2I_default_value = new(new global::Northstar.Vector2I(10, 10), new global::Northstar.Vector2I(10, 10));
        values.Add(PropertyName.@_fieldRect2I, global::Northstar.Variant.From<global::Northstar.Rect2I>(___fieldRect2I_default_value));
        global::Northstar.Transform2D ___fieldTransform2D_default_value = global::Northstar.Transform2D.Identity;
        values.Add(PropertyName.@_fieldTransform2D, global::Northstar.Variant.From<global::Northstar.Transform2D>(___fieldTransform2D_default_value));
        global::Northstar.Vector3 ___fieldVector3_default_value = new(10f, 10f, 10f);
        values.Add(PropertyName.@_fieldVector3, global::Northstar.Variant.From<global::Northstar.Vector3>(___fieldVector3_default_value));
        global::Northstar.Vector3I ___fieldVector3I_default_value = global::Northstar.Vector3I.Back;
        values.Add(PropertyName.@_fieldVector3I, global::Northstar.Variant.From<global::Northstar.Vector3I>(___fieldVector3I_default_value));
        global::Northstar.Basis ___fieldBasis_default_value = new global::Northstar.Basis(global::Northstar.Quaternion.Identity);
        values.Add(PropertyName.@_fieldBasis, global::Northstar.Variant.From<global::Northstar.Basis>(___fieldBasis_default_value));
        global::Northstar.Quaternion ___fieldQuaternion_default_value = new global::Northstar.Quaternion(global::Northstar.Basis.Identity);
        values.Add(PropertyName.@_fieldQuaternion, global::Northstar.Variant.From<global::Northstar.Quaternion>(___fieldQuaternion_default_value));
        global::Northstar.Transform3D ___fieldTransform3D_default_value = global::Northstar.Transform3D.Identity;
        values.Add(PropertyName.@_fieldTransform3D, global::Northstar.Variant.From<global::Northstar.Transform3D>(___fieldTransform3D_default_value));
        global::Northstar.Vector4 ___fieldVector4_default_value = new(10f, 10f, 10f, 10f);
        values.Add(PropertyName.@_fieldVector4, global::Northstar.Variant.From<global::Northstar.Vector4>(___fieldVector4_default_value));
        global::Northstar.Vector4I ___fieldVector4I_default_value = global::Northstar.Vector4I.One;
        values.Add(PropertyName.@_fieldVector4I, global::Northstar.Variant.From<global::Northstar.Vector4I>(___fieldVector4I_default_value));
        global::Northstar.Projection ___fieldProjection_default_value = global::Northstar.Projection.Identity;
        values.Add(PropertyName.@_fieldProjection, global::Northstar.Variant.From<global::Northstar.Projection>(___fieldProjection_default_value));
        global::Northstar.Aabb ___fieldAabb_default_value = new global::Northstar.Aabb(10f, 10f, 10f, new global::Northstar.Vector3(1f, 1f, 1f));
        values.Add(PropertyName.@_fieldAabb, global::Northstar.Variant.From<global::Northstar.Aabb>(___fieldAabb_default_value));
        global::Northstar.Color ___fieldColor_default_value = global::Northstar.Colors.Aquamarine;
        values.Add(PropertyName.@_fieldColor, global::Northstar.Variant.From<global::Northstar.Color>(___fieldColor_default_value));
        global::Northstar.Plane ___fieldPlane_default_value = global::Northstar.Plane.PlaneXZ;
        values.Add(PropertyName.@_fieldPlane, global::Northstar.Variant.From<global::Northstar.Plane>(___fieldPlane_default_value));
        global::Northstar.Callable ___fieldCallable_default_value = new global::Northstar.Callable(global::Northstar.Engine.GetMainLoop(), "_process");
        values.Add(PropertyName.@_fieldCallable, global::Northstar.Variant.From<global::Northstar.Callable>(___fieldCallable_default_value));
        global::Northstar.Signal ___fieldSignal_default_value = new global::Northstar.Signal(global::Northstar.Engine.GetMainLoop(), "property_list_changed");
        values.Add(PropertyName.@_fieldSignal, global::Northstar.Variant.From<global::Northstar.Signal>(___fieldSignal_default_value));
        global::ExportedFields.MyEnum ___fieldEnum_default_value = global::ExportedFields.MyEnum.C;
        values.Add(PropertyName.@_fieldEnum, global::Northstar.Variant.From<global::ExportedFields.MyEnum>(___fieldEnum_default_value));
        global::ExportedFields.MyFlagsEnum ___fieldFlagsEnum_default_value = global::ExportedFields.MyFlagsEnum.C;
        values.Add(PropertyName.@_fieldFlagsEnum, global::Northstar.Variant.From<global::ExportedFields.MyFlagsEnum>(___fieldFlagsEnum_default_value));
        byte[] ___fieldByteArray_default_value = { 0, 1, 2, 3, 4, 5, 6  };
        values.Add(PropertyName.@_fieldByteArray, global::Northstar.Variant.From<byte[]>(___fieldByteArray_default_value));
        int[] ___fieldInt32Array_default_value = { 0, 1, 2, 3, 4, 5, 6  };
        values.Add(PropertyName.@_fieldInt32Array, global::Northstar.Variant.From<int[]>(___fieldInt32Array_default_value));
        long[] ___fieldInt64Array_default_value = { 0, 1, 2, 3, 4, 5, 6  };
        values.Add(PropertyName.@_fieldInt64Array, global::Northstar.Variant.From<long[]>(___fieldInt64Array_default_value));
        float[] ___fieldSingleArray_default_value = { 0f, 1f, 2f, 3f, 4f, 5f, 6f  };
        values.Add(PropertyName.@_fieldSingleArray, global::Northstar.Variant.From<float[]>(___fieldSingleArray_default_value));
        double[] ___fieldDoubleArray_default_value = { 0d, 1d, 2d, 3d, 4d, 5d, 6d  };
        values.Add(PropertyName.@_fieldDoubleArray, global::Northstar.Variant.From<double[]>(___fieldDoubleArray_default_value));
        string[] ___fieldStringArray_default_value = { "foo", "bar"  };
        values.Add(PropertyName.@_fieldStringArray, global::Northstar.Variant.From<string[]>(___fieldStringArray_default_value));
        string[] ___fieldStringArrayEnum_default_value = { "foo", "bar"  };
        values.Add(PropertyName.@_fieldStringArrayEnum, global::Northstar.Variant.From<string[]>(___fieldStringArrayEnum_default_value));
        global::Northstar.Vector2[] ___fieldVector2Array_default_value = { global::Northstar.Vector2.Up, global::Northstar.Vector2.Down, global::Northstar.Vector2.Left, global::Northstar.Vector2.Right   };
        values.Add(PropertyName.@_fieldVector2Array, global::Northstar.Variant.From<global::Northstar.Vector2[]>(___fieldVector2Array_default_value));
        global::Northstar.Vector3[] ___fieldVector3Array_default_value = { global::Northstar.Vector3.Up, global::Northstar.Vector3.Down, global::Northstar.Vector3.Left, global::Northstar.Vector3.Right   };
        values.Add(PropertyName.@_fieldVector3Array, global::Northstar.Variant.From<global::Northstar.Vector3[]>(___fieldVector3Array_default_value));
        global::Northstar.Color[] ___fieldColorArray_default_value = { global::Northstar.Colors.Aqua, global::Northstar.Colors.Aquamarine, global::Northstar.Colors.Azure, global::Northstar.Colors.Beige   };
        values.Add(PropertyName.@_fieldColorArray, global::Northstar.Variant.From<global::Northstar.Color[]>(___fieldColorArray_default_value));
        global::Northstar.NorthstarObject[] ___fieldNorthstarObjectOrDerivedArray_default_value = { null  };
        values.Add(PropertyName.@_fieldNorthstarObjectOrDerivedArray, global::Northstar.Variant.CreateFrom(___fieldNorthstarObjectOrDerivedArray_default_value));
        global::Northstar.StringName[] ___fieldStringNameArray_default_value = { "foo", "bar"  };
        values.Add(PropertyName.@_fieldStringNameArray, global::Northstar.Variant.From<global::Northstar.StringName[]>(___fieldStringNameArray_default_value));
        global::Northstar.NodePath[] ___fieldNodePathArray_default_value = { "foo", "bar"  };
        values.Add(PropertyName.@_fieldNodePathArray, global::Northstar.Variant.From<global::Northstar.NodePath[]>(___fieldNodePathArray_default_value));
        global::Northstar.Rid[] ___fieldRidArray_default_value = { default, default, default  };
        values.Add(PropertyName.@_fieldRidArray, global::Northstar.Variant.From<global::Northstar.Rid[]>(___fieldRidArray_default_value));
        int[] ___fieldEmptyInt32Array_default_value = global::System.Array.Empty<int>();
        values.Add(PropertyName.@_fieldEmptyInt32Array, global::Northstar.Variant.From<int[]>(___fieldEmptyInt32Array_default_value));
        int[] ___fieldArrayFromList_default_value = new global::System.Collections.Generic.List<int>(global::System.Array.Empty<int>()).ToArray();
        values.Add(PropertyName.@_fieldArrayFromList, global::Northstar.Variant.From<int[]>(___fieldArrayFromList_default_value));
        global::Northstar.Variant ___fieldVariant_default_value = "foo";
        values.Add(PropertyName.@_fieldVariant, global::Northstar.Variant.From<global::Northstar.Variant>(___fieldVariant_default_value));
        global::Northstar.NorthstarObject ___fieldNorthstarObjectOrDerived_default_value = default;
        values.Add(PropertyName.@_fieldNorthstarObjectOrDerived, global::Northstar.Variant.From<global::Northstar.NorthstarObject>(___fieldNorthstarObjectOrDerived_default_value));
        global::Northstar.Texture ___fieldNorthstarResourceTexture_default_value = default;
        values.Add(PropertyName.@_fieldNorthstarResourceTexture, global::Northstar.Variant.From<global::Northstar.Texture>(___fieldNorthstarResourceTexture_default_value));
        global::Northstar.Texture ___fieldNorthstarResourceTextureWithInitializer_default_value = new()  { ResourceName  = ""   };
        values.Add(PropertyName.@_fieldNorthstarResourceTextureWithInitializer, global::Northstar.Variant.From<global::Northstar.Texture>(___fieldNorthstarResourceTextureWithInitializer_default_value));
        global::Northstar.StringName ___fieldStringName_default_value = new global::Northstar.StringName("foo");
        values.Add(PropertyName.@_fieldStringName, global::Northstar.Variant.From<global::Northstar.StringName>(___fieldStringName_default_value));
        global::Northstar.NodePath ___fieldNodePath_default_value = new global::Northstar.NodePath("foo");
        values.Add(PropertyName.@_fieldNodePath, global::Northstar.Variant.From<global::Northstar.NodePath>(___fieldNodePath_default_value));
        global::Northstar.Rid ___fieldRid_default_value = default;
        values.Add(PropertyName.@_fieldRid, global::Northstar.Variant.From<global::Northstar.Rid>(___fieldRid_default_value));
        global::Northstar.Collections.Dictionary ___fieldNorthstarDictionary_default_value = new()  { { "foo", 10  }, { global::Northstar.Vector2.Up, global::Northstar.Colors.Chocolate   }  };
        values.Add(PropertyName.@_fieldNorthstarDictionary, global::Northstar.Variant.From<global::Northstar.Collections.Dictionary>(___fieldNorthstarDictionary_default_value));
        global::Northstar.Collections.Array ___fieldNorthstarArray_default_value = new()  { "foo", 10, global::Northstar.Vector2.Up, global::Northstar.Colors.Chocolate   };
        values.Add(PropertyName.@_fieldNorthstarArray, global::Northstar.Variant.From<global::Northstar.Collections.Array>(___fieldNorthstarArray_default_value));
        global::Northstar.Collections.Dictionary<string, bool> ___fieldNorthstarGenericDictionary_default_value = new()  { { "foo", true  }, { "bar", false  }  };
        values.Add(PropertyName.@_fieldNorthstarGenericDictionary, global::Northstar.Variant.CreateFrom(___fieldNorthstarGenericDictionary_default_value));
        global::Northstar.Collections.Array<int> ___fieldNorthstarGenericArray_default_value = new()  { 0, 1, 2, 3, 4, 5, 6  };
        values.Add(PropertyName.@_fieldNorthstarGenericArray, global::Northstar.Variant.CreateFrom(___fieldNorthstarGenericArray_default_value));
        long[] ___fieldEmptyInt64Array_default_value = global::System.Array.Empty<long>();
        values.Add(PropertyName.@_fieldEmptyInt64Array, global::Northstar.Variant.From<long[]>(___fieldEmptyInt64Array_default_value));
        return values;
    }
#endif // TOOLS
#pragma warning restore CS0109
}

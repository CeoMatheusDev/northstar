partial class ExportedProperties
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
        var values = new global::System.Collections.Generic.Dictionary<global::Northstar.StringName, global::Northstar.Variant>(71);
        string __NotGenerateComplexLamdaProperty_default_value = default;
        values.Add(PropertyName.@NotGenerateComplexLamdaProperty, global::Northstar.Variant.From<string>(__NotGenerateComplexLamdaProperty_default_value));
        string __NotGenerateLamdaNoFieldProperty_default_value = default;
        values.Add(PropertyName.@NotGenerateLamdaNoFieldProperty, global::Northstar.Variant.From<string>(__NotGenerateLamdaNoFieldProperty_default_value));
        string __NotGenerateComplexReturnProperty_default_value = default;
        values.Add(PropertyName.@NotGenerateComplexReturnProperty, global::Northstar.Variant.From<string>(__NotGenerateComplexReturnProperty_default_value));
        string __NotGenerateReturnsProperty_default_value = default;
        values.Add(PropertyName.@NotGenerateReturnsProperty, global::Northstar.Variant.From<string>(__NotGenerateReturnsProperty_default_value));
        string __FullPropertyString_default_value = "FullPropertyString";
        values.Add(PropertyName.@FullPropertyString, global::Northstar.Variant.From<string>(__FullPropertyString_default_value));
        string __FullPropertyString_Complex_default_value = new string("FullPropertyString_Complex")   + global::System.Convert.ToInt32("1");
        values.Add(PropertyName.@FullPropertyString_Complex, global::Northstar.Variant.From<string>(__FullPropertyString_Complex_default_value));
        float __FullPropertyStaticImport_default_value = global::Northstar.Mathf.Pi;
        values.Add(PropertyName.@FullPropertyStaticImport, global::Northstar.Variant.From<float>(__FullPropertyStaticImport_default_value));
        string __LamdaPropertyString_default_value = "LamdaPropertyString";
        values.Add(PropertyName.@LamdaPropertyString, global::Northstar.Variant.From<string>(__LamdaPropertyString_default_value));
        float __LambdaPropertyStaticImport_default_value = global::Northstar.Mathf.Tau;
        values.Add(PropertyName.@LambdaPropertyStaticImport, global::Northstar.Variant.From<float>(__LambdaPropertyStaticImport_default_value));
        string __PrimaryCtorParameter_default_value = default;
        values.Add(PropertyName.@PrimaryCtorParameter, global::Northstar.Variant.From<string>(__PrimaryCtorParameter_default_value));
        float __ConstantMath_default_value = 2  * global::Northstar.Mathf.Pi;
        values.Add(PropertyName.@ConstantMath, global::Northstar.Variant.From<float>(__ConstantMath_default_value));
        float __ConstantMathStaticImport_default_value = global::Northstar.Mathf.RadToDeg(2  * global::Northstar.Mathf.Pi);
        values.Add(PropertyName.@ConstantMathStaticImport, global::Northstar.Variant.From<float>(__ConstantMathStaticImport_default_value));
        string __StaticStringAddition_default_value = string.Empty   + string.Empty;
        values.Add(PropertyName.@StaticStringAddition, global::Northstar.Variant.From<string>(__StaticStringAddition_default_value));
        bool __PropertyBoolean_default_value = true;
        values.Add(PropertyName.@PropertyBoolean, global::Northstar.Variant.From<bool>(__PropertyBoolean_default_value));
        char __PropertyChar_default_value = 'f';
        values.Add(PropertyName.@PropertyChar, global::Northstar.Variant.From<char>(__PropertyChar_default_value));
        sbyte __PropertySByte_default_value = 10;
        values.Add(PropertyName.@PropertySByte, global::Northstar.Variant.From<sbyte>(__PropertySByte_default_value));
        short __PropertyInt16_default_value = 10;
        values.Add(PropertyName.@PropertyInt16, global::Northstar.Variant.From<short>(__PropertyInt16_default_value));
        int __PropertyInt32_default_value = 10;
        values.Add(PropertyName.@PropertyInt32, global::Northstar.Variant.From<int>(__PropertyInt32_default_value));
        long __PropertyInt64_default_value = -10_000;
        values.Add(PropertyName.@PropertyInt64, global::Northstar.Variant.From<long>(__PropertyInt64_default_value));
        byte __PropertyByte_default_value = 10;
        values.Add(PropertyName.@PropertyByte, global::Northstar.Variant.From<byte>(__PropertyByte_default_value));
        ushort __PropertyUInt16_default_value = 10;
        values.Add(PropertyName.@PropertyUInt16, global::Northstar.Variant.From<ushort>(__PropertyUInt16_default_value));
        uint __PropertyUInt32_default_value = 10;
        values.Add(PropertyName.@PropertyUInt32, global::Northstar.Variant.From<uint>(__PropertyUInt32_default_value));
        ulong __PropertyUInt64_default_value = 10;
        values.Add(PropertyName.@PropertyUInt64, global::Northstar.Variant.From<ulong>(__PropertyUInt64_default_value));
        float __PropertySingle_default_value = 10;
        values.Add(PropertyName.@PropertySingle, global::Northstar.Variant.From<float>(__PropertySingle_default_value));
        double __PropertyDouble_default_value = 10;
        values.Add(PropertyName.@PropertyDouble, global::Northstar.Variant.From<double>(__PropertyDouble_default_value));
        string __PropertyString_default_value = "foo";
        values.Add(PropertyName.@PropertyString, global::Northstar.Variant.From<string>(__PropertyString_default_value));
        global::Northstar.Vector2 __PropertyVector2_default_value = new(10f, 10f);
        values.Add(PropertyName.@PropertyVector2, global::Northstar.Variant.From<global::Northstar.Vector2>(__PropertyVector2_default_value));
        global::Northstar.Vector2I __PropertyVector2I_default_value = global::Northstar.Vector2I.Up;
        values.Add(PropertyName.@PropertyVector2I, global::Northstar.Variant.From<global::Northstar.Vector2I>(__PropertyVector2I_default_value));
        global::Northstar.Rect2 __PropertyRect2_default_value = new(new global::Northstar.Vector2(10f, 10f), new global::Northstar.Vector2(10f, 10f));
        values.Add(PropertyName.@PropertyRect2, global::Northstar.Variant.From<global::Northstar.Rect2>(__PropertyRect2_default_value));
        global::Northstar.Rect2I __PropertyRect2I_default_value = new(new global::Northstar.Vector2I(10, 10), new global::Northstar.Vector2I(10, 10));
        values.Add(PropertyName.@PropertyRect2I, global::Northstar.Variant.From<global::Northstar.Rect2I>(__PropertyRect2I_default_value));
        global::Northstar.Transform2D __PropertyTransform2D_default_value = global::Northstar.Transform2D.Identity;
        values.Add(PropertyName.@PropertyTransform2D, global::Northstar.Variant.From<global::Northstar.Transform2D>(__PropertyTransform2D_default_value));
        global::Northstar.Vector3 __PropertyVector3_default_value = new(10f, 10f, 10f);
        values.Add(PropertyName.@PropertyVector3, global::Northstar.Variant.From<global::Northstar.Vector3>(__PropertyVector3_default_value));
        global::Northstar.Vector3I __PropertyVector3I_default_value = global::Northstar.Vector3I.Back;
        values.Add(PropertyName.@PropertyVector3I, global::Northstar.Variant.From<global::Northstar.Vector3I>(__PropertyVector3I_default_value));
        global::Northstar.Basis __PropertyBasis_default_value = new global::Northstar.Basis(global::Northstar.Quaternion.Identity);
        values.Add(PropertyName.@PropertyBasis, global::Northstar.Variant.From<global::Northstar.Basis>(__PropertyBasis_default_value));
        global::Northstar.Quaternion __PropertyQuaternion_default_value = new global::Northstar.Quaternion(global::Northstar.Basis.Identity);
        values.Add(PropertyName.@PropertyQuaternion, global::Northstar.Variant.From<global::Northstar.Quaternion>(__PropertyQuaternion_default_value));
        global::Northstar.Transform3D __PropertyTransform3D_default_value = global::Northstar.Transform3D.Identity;
        values.Add(PropertyName.@PropertyTransform3D, global::Northstar.Variant.From<global::Northstar.Transform3D>(__PropertyTransform3D_default_value));
        global::Northstar.Vector4 __PropertyVector4_default_value = new(10f, 10f, 10f, 10f);
        values.Add(PropertyName.@PropertyVector4, global::Northstar.Variant.From<global::Northstar.Vector4>(__PropertyVector4_default_value));
        global::Northstar.Vector4I __PropertyVector4I_default_value = global::Northstar.Vector4I.One;
        values.Add(PropertyName.@PropertyVector4I, global::Northstar.Variant.From<global::Northstar.Vector4I>(__PropertyVector4I_default_value));
        global::Northstar.Projection __PropertyProjection_default_value = global::Northstar.Projection.Identity;
        values.Add(PropertyName.@PropertyProjection, global::Northstar.Variant.From<global::Northstar.Projection>(__PropertyProjection_default_value));
        global::Northstar.Aabb __PropertyAabb_default_value = new global::Northstar.Aabb(10f, 10f, 10f, new global::Northstar.Vector3(1f, 1f, 1f));
        values.Add(PropertyName.@PropertyAabb, global::Northstar.Variant.From<global::Northstar.Aabb>(__PropertyAabb_default_value));
        global::Northstar.Color __PropertyColor_default_value = global::Northstar.Colors.Aquamarine;
        values.Add(PropertyName.@PropertyColor, global::Northstar.Variant.From<global::Northstar.Color>(__PropertyColor_default_value));
        global::Northstar.Plane __PropertyPlane_default_value = global::Northstar.Plane.PlaneXZ;
        values.Add(PropertyName.@PropertyPlane, global::Northstar.Variant.From<global::Northstar.Plane>(__PropertyPlane_default_value));
        global::Northstar.Callable __PropertyCallable_default_value = new global::Northstar.Callable(global::Northstar.Engine.GetMainLoop(), "_process");
        values.Add(PropertyName.@PropertyCallable, global::Northstar.Variant.From<global::Northstar.Callable>(__PropertyCallable_default_value));
        global::Northstar.Signal __PropertySignal_default_value = new global::Northstar.Signal(global::Northstar.Engine.GetMainLoop(), "Propertylist_changed");
        values.Add(PropertyName.@PropertySignal, global::Northstar.Variant.From<global::Northstar.Signal>(__PropertySignal_default_value));
        global::ExportedProperties.MyEnum __PropertyEnum_default_value = global::ExportedProperties.MyEnum.C;
        values.Add(PropertyName.@PropertyEnum, global::Northstar.Variant.From<global::ExportedProperties.MyEnum>(__PropertyEnum_default_value));
        global::ExportedProperties.MyFlagsEnum __PropertyFlagsEnum_default_value = global::ExportedProperties.MyFlagsEnum.C;
        values.Add(PropertyName.@PropertyFlagsEnum, global::Northstar.Variant.From<global::ExportedProperties.MyFlagsEnum>(__PropertyFlagsEnum_default_value));
        byte[] __PropertyByteArray_default_value = { 0, 1, 2, 3, 4, 5, 6  };
        values.Add(PropertyName.@PropertyByteArray, global::Northstar.Variant.From<byte[]>(__PropertyByteArray_default_value));
        int[] __PropertyInt32Array_default_value = { 0, 1, 2, 3, 4, 5, 6  };
        values.Add(PropertyName.@PropertyInt32Array, global::Northstar.Variant.From<int[]>(__PropertyInt32Array_default_value));
        long[] __PropertyInt64Array_default_value = { 0, 1, 2, 3, 4, 5, 6  };
        values.Add(PropertyName.@PropertyInt64Array, global::Northstar.Variant.From<long[]>(__PropertyInt64Array_default_value));
        float[] __PropertySingleArray_default_value = { 0f, 1f, 2f, 3f, 4f, 5f, 6f  };
        values.Add(PropertyName.@PropertySingleArray, global::Northstar.Variant.From<float[]>(__PropertySingleArray_default_value));
        double[] __PropertyDoubleArray_default_value = { 0d, 1d, 2d, 3d, 4d, 5d, 6d  };
        values.Add(PropertyName.@PropertyDoubleArray, global::Northstar.Variant.From<double[]>(__PropertyDoubleArray_default_value));
        string[] __PropertyStringArray_default_value = { "foo", "bar"  };
        values.Add(PropertyName.@PropertyStringArray, global::Northstar.Variant.From<string[]>(__PropertyStringArray_default_value));
        string[] __PropertyStringArrayEnum_default_value = { "foo", "bar"  };
        values.Add(PropertyName.@PropertyStringArrayEnum, global::Northstar.Variant.From<string[]>(__PropertyStringArrayEnum_default_value));
        global::Northstar.Vector2[] __PropertyVector2Array_default_value = { global::Northstar.Vector2.Up, global::Northstar.Vector2.Down, global::Northstar.Vector2.Left, global::Northstar.Vector2.Right   };
        values.Add(PropertyName.@PropertyVector2Array, global::Northstar.Variant.From<global::Northstar.Vector2[]>(__PropertyVector2Array_default_value));
        global::Northstar.Vector3[] __PropertyVector3Array_default_value = { global::Northstar.Vector3.Up, global::Northstar.Vector3.Down, global::Northstar.Vector3.Left, global::Northstar.Vector3.Right   };
        values.Add(PropertyName.@PropertyVector3Array, global::Northstar.Variant.From<global::Northstar.Vector3[]>(__PropertyVector3Array_default_value));
        global::Northstar.Color[] __PropertyColorArray_default_value = { global::Northstar.Colors.Aqua, global::Northstar.Colors.Aquamarine, global::Northstar.Colors.Azure, global::Northstar.Colors.Beige   };
        values.Add(PropertyName.@PropertyColorArray, global::Northstar.Variant.From<global::Northstar.Color[]>(__PropertyColorArray_default_value));
        global::Northstar.NorthstarObject[] __PropertyNorthstarObjectOrDerivedArray_default_value = { null  };
        values.Add(PropertyName.@PropertyNorthstarObjectOrDerivedArray, global::Northstar.Variant.CreateFrom(__PropertyNorthstarObjectOrDerivedArray_default_value));
        global::Northstar.StringName[] __field_StringNameArray_default_value = { "foo", "bar"  };
        values.Add(PropertyName.@field_StringNameArray, global::Northstar.Variant.From<global::Northstar.StringName[]>(__field_StringNameArray_default_value));
        global::Northstar.NodePath[] __field_NodePathArray_default_value = { "foo", "bar"  };
        values.Add(PropertyName.@field_NodePathArray, global::Northstar.Variant.From<global::Northstar.NodePath[]>(__field_NodePathArray_default_value));
        global::Northstar.Rid[] __field_RidArray_default_value = { default, default, default  };
        values.Add(PropertyName.@field_RidArray, global::Northstar.Variant.From<global::Northstar.Rid[]>(__field_RidArray_default_value));
        global::Northstar.Variant __PropertyVariant_default_value = "foo";
        values.Add(PropertyName.@PropertyVariant, global::Northstar.Variant.From<global::Northstar.Variant>(__PropertyVariant_default_value));
        global::Northstar.NorthstarObject __PropertyNorthstarObjectOrDerived_default_value = default;
        values.Add(PropertyName.@PropertyNorthstarObjectOrDerived, global::Northstar.Variant.From<global::Northstar.NorthstarObject>(__PropertyNorthstarObjectOrDerived_default_value));
        global::Northstar.Texture __PropertyNorthstarResourceTexture_default_value = default;
        values.Add(PropertyName.@PropertyNorthstarResourceTexture, global::Northstar.Variant.From<global::Northstar.Texture>(__PropertyNorthstarResourceTexture_default_value));
        global::Northstar.Texture __PropertyNorthstarResourceTextureWithInitializer_default_value = new()  { ResourceName  = ""   };
        values.Add(PropertyName.@PropertyNorthstarResourceTextureWithInitializer, global::Northstar.Variant.From<global::Northstar.Texture>(__PropertyNorthstarResourceTextureWithInitializer_default_value));
        global::Northstar.StringName __PropertyStringName_default_value = new global::Northstar.StringName("foo");
        values.Add(PropertyName.@PropertyStringName, global::Northstar.Variant.From<global::Northstar.StringName>(__PropertyStringName_default_value));
        global::Northstar.NodePath __PropertyNodePath_default_value = new global::Northstar.NodePath("foo");
        values.Add(PropertyName.@PropertyNodePath, global::Northstar.Variant.From<global::Northstar.NodePath>(__PropertyNodePath_default_value));
        global::Northstar.Rid __PropertyRid_default_value = default;
        values.Add(PropertyName.@PropertyRid, global::Northstar.Variant.From<global::Northstar.Rid>(__PropertyRid_default_value));
        global::Northstar.Collections.Dictionary __PropertyNorthstarDictionary_default_value = new()  { { "foo", 10  }, { global::Northstar.Vector2.Up, global::Northstar.Colors.Chocolate   }  };
        values.Add(PropertyName.@PropertyNorthstarDictionary, global::Northstar.Variant.From<global::Northstar.Collections.Dictionary>(__PropertyNorthstarDictionary_default_value));
        global::Northstar.Collections.Array __PropertyNorthstarArray_default_value = new()  { "foo", 10, global::Northstar.Vector2.Up, global::Northstar.Colors.Chocolate   };
        values.Add(PropertyName.@PropertyNorthstarArray, global::Northstar.Variant.From<global::Northstar.Collections.Array>(__PropertyNorthstarArray_default_value));
        global::Northstar.Collections.Dictionary<string, bool> __PropertyNorthstarGenericDictionary_default_value = new()  { { "foo", true  }, { "bar", false  }  };
        values.Add(PropertyName.@PropertyNorthstarGenericDictionary, global::Northstar.Variant.CreateFrom(__PropertyNorthstarGenericDictionary_default_value));
        global::Northstar.Collections.Array<int> __PropertyNorthstarGenericArray_default_value = new()  { 0, 1, 2, 3, 4, 5, 6  };
        values.Add(PropertyName.@PropertyNorthstarGenericArray, global::Northstar.Variant.CreateFrom(__PropertyNorthstarGenericArray_default_value));
        return values;
    }
#endif // TOOLS
#pragma warning restore CS0109
}

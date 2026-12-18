using Northstar;
using Northstar.NativeInterop;

partial class MixedReadOnlyWriteOnly
{
#pragma warning disable CS0109 // Disable warning about redundant 'new' keyword
    /// <summary>
    /// Cached StringNames for the properties and fields contained in this class, for fast lookup.
    /// </summary>
    public new class PropertyName : global::Northstar.NorthstarObject.PropertyName {
        /// <summary>
        /// Cached name for the 'ReadOnlyAutoProperty' property.
        /// </summary>
        public new static readonly global::Northstar.StringName @ReadOnlyAutoProperty = "ReadOnlyAutoProperty";
        /// <summary>
        /// Cached name for the 'ReadOnlyProperty' property.
        /// </summary>
        public new static readonly global::Northstar.StringName @ReadOnlyProperty = "ReadOnlyProperty";
        /// <summary>
        /// Cached name for the 'InitOnlyAutoProperty' property.
        /// </summary>
        public new static readonly global::Northstar.StringName @InitOnlyAutoProperty = "InitOnlyAutoProperty";
        /// <summary>
        /// Cached name for the 'WriteOnlyProperty' property.
        /// </summary>
        public new static readonly global::Northstar.StringName @WriteOnlyProperty = "WriteOnlyProperty";
        /// <summary>
        /// Cached name for the 'ReadOnlyField' field.
        /// </summary>
        public new static readonly global::Northstar.StringName @ReadOnlyField = "ReadOnlyField";
        /// <summary>
        /// Cached name for the '_writeOnlyBackingField' field.
        /// </summary>
        public new static readonly global::Northstar.StringName @_writeOnlyBackingField = "_writeOnlyBackingField";
    }
    protected internal new static partial class NorthstarInternal
    {
        public static void GetNorthstarPropertyTrampolines(global::Northstar.Bridge.PropertyTrampolineCollector collector)
        {
            static northstar_variant trampoline_get_ReadOnlyAutoProperty(object northstarObject)
            {
                var ret = ((global::MixedReadOnlyWriteOnly)northstarObject).@ReadOnlyAutoProperty;
                return global::Northstar.NativeInterop.VariantUtils.CreateFrom<string>(ret);
            }
            static northstar_variant trampoline_get_ReadOnlyProperty(object northstarObject)
            {
                var ret = ((global::MixedReadOnlyWriteOnly)northstarObject).@ReadOnlyProperty;
                return global::Northstar.NativeInterop.VariantUtils.CreateFrom<string>(ret);
            }
            static northstar_variant trampoline_get_InitOnlyAutoProperty(object northstarObject)
            {
                var ret = ((global::MixedReadOnlyWriteOnly)northstarObject).@InitOnlyAutoProperty;
                return global::Northstar.NativeInterop.VariantUtils.CreateFrom<string>(ret);
            }
            static void trampoline_set_WriteOnlyProperty(object northstarObject, in northstar_variant value)
            {
                ((global::MixedReadOnlyWriteOnly)northstarObject).@WriteOnlyProperty = global::Northstar.NativeInterop.VariantUtils.ConvertTo<bool>(value);
            }
            static northstar_variant trampoline_get_ReadOnlyField(object northstarObject)
            {
                var ret = ((global::MixedReadOnlyWriteOnly)northstarObject).@ReadOnlyField;
                return global::Northstar.NativeInterop.VariantUtils.CreateFrom<string>(ret);
            }
            static northstar_variant trampoline_get__writeOnlyBackingField(object northstarObject)
            {
                var ret = ((global::MixedReadOnlyWriteOnly)northstarObject).@_writeOnlyBackingField;
                return global::Northstar.NativeInterop.VariantUtils.CreateFrom<bool>(ret);
            }
            static void trampoline_set__writeOnlyBackingField(object northstarObject, in northstar_variant value)
            {
                ((global::MixedReadOnlyWriteOnly)northstarObject).@_writeOnlyBackingField = global::Northstar.NativeInterop.VariantUtils.ConvertTo<bool>(value);
            }
            var aux_delegate_get_ReadOnlyAutoProperty = trampoline_get_ReadOnlyAutoProperty;
            collector.TryAdd(PropertyName.@ReadOnlyAutoProperty, new(aux_delegate_get_ReadOnlyAutoProperty.Method.MethodHandle.GetFunctionPointer()), new(global::System.IntPtr.Zero));
            var aux_delegate_get_ReadOnlyProperty = trampoline_get_ReadOnlyProperty;
            collector.TryAdd(PropertyName.@ReadOnlyProperty, new(aux_delegate_get_ReadOnlyProperty.Method.MethodHandle.GetFunctionPointer()), new(global::System.IntPtr.Zero));
            var aux_delegate_get_InitOnlyAutoProperty = trampoline_get_InitOnlyAutoProperty;
            collector.TryAdd(PropertyName.@InitOnlyAutoProperty, new(aux_delegate_get_InitOnlyAutoProperty.Method.MethodHandle.GetFunctionPointer()), new(global::System.IntPtr.Zero));
            var aux_delegate_set_WriteOnlyProperty = trampoline_set_WriteOnlyProperty;
            collector.TryAdd(PropertyName.@WriteOnlyProperty, new(global::System.IntPtr.Zero), new(aux_delegate_set_WriteOnlyProperty.Method.MethodHandle.GetFunctionPointer()));
            var aux_delegate_get_ReadOnlyField = trampoline_get_ReadOnlyField;
            collector.TryAdd(PropertyName.@ReadOnlyField, new(aux_delegate_get_ReadOnlyField.Method.MethodHandle.GetFunctionPointer()), new(global::System.IntPtr.Zero));
            var aux_delegate_get__writeOnlyBackingField = trampoline_get__writeOnlyBackingField;
            var aux_delegate_set__writeOnlyBackingField = trampoline_set__writeOnlyBackingField;
            collector.TryAdd(PropertyName.@_writeOnlyBackingField, new(aux_delegate_get__writeOnlyBackingField.Method.MethodHandle.GetFunctionPointer()), new(aux_delegate_set__writeOnlyBackingField.Method.MethodHandle.GetFunctionPointer()));
        }
    }
    /// <summary>
    /// Get the property information for all the properties declared in this class.
    /// This method is used by Northstar to register the available properties in the editor.
    /// Do not call this method.
    /// </summary>
    [global::System.ComponentModel.EditorBrowsable(global::System.ComponentModel.EditorBrowsableState.Never)]
    internal new static global::System.Collections.Generic.List<global::Northstar.Bridge.PropertyInfo> GetNorthstarPropertyList()
    {
        var properties = new global::System.Collections.Generic.List<global::Northstar.Bridge.PropertyInfo>();
        properties.Add(new(type: (global::Northstar.Variant.Type)4, name: PropertyName.@ReadOnlyField, hint: (global::Northstar.PropertyHint)0, hintString: "", usage: (global::Northstar.PropertyUsageFlags)4096, exported: false));
        properties.Add(new(type: (global::Northstar.Variant.Type)4, name: PropertyName.@ReadOnlyAutoProperty, hint: (global::Northstar.PropertyHint)0, hintString: "", usage: (global::Northstar.PropertyUsageFlags)4096, exported: false));
        properties.Add(new(type: (global::Northstar.Variant.Type)4, name: PropertyName.@ReadOnlyProperty, hint: (global::Northstar.PropertyHint)0, hintString: "", usage: (global::Northstar.PropertyUsageFlags)4096, exported: false));
        properties.Add(new(type: (global::Northstar.Variant.Type)4, name: PropertyName.@InitOnlyAutoProperty, hint: (global::Northstar.PropertyHint)0, hintString: "", usage: (global::Northstar.PropertyUsageFlags)4096, exported: false));
        properties.Add(new(type: (global::Northstar.Variant.Type)1, name: PropertyName.@_writeOnlyBackingField, hint: (global::Northstar.PropertyHint)0, hintString: "", usage: (global::Northstar.PropertyUsageFlags)4096, exported: false));
        properties.Add(new(type: (global::Northstar.Variant.Type)1, name: PropertyName.@WriteOnlyProperty, hint: (global::Northstar.PropertyHint)0, hintString: "", usage: (global::Northstar.PropertyUsageFlags)4096, exported: false));
        return properties;
    }
#pragma warning restore CS0109
}

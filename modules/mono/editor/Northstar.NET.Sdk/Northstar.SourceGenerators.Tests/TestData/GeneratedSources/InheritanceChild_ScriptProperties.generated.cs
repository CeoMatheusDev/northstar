using Northstar;
using Northstar.NativeInterop;

partial class InheritanceChild
{
#pragma warning disable CS0109 // Disable warning about redundant 'new' keyword
    /// <summary>
    /// Cached StringNames for the properties and fields contained in this class, for fast lookup.
    /// </summary>
    public new class PropertyName : global::InheritanceBase.PropertyName {
        /// <summary>
        /// Cached name for the 'MyString' property.
        /// </summary>
        public new static readonly global::Northstar.StringName @MyString = "MyString";
        /// <summary>
        /// Cached name for the 'MyInteger' property.
        /// </summary>
        public new static readonly global::Northstar.StringName @MyInteger = "MyInteger";
    }
    protected internal new static partial class NorthstarInternal
    {
        public static void GetNorthstarPropertyTrampolines(global::Northstar.Bridge.PropertyTrampolineCollector collector)
        {
            static northstar_variant trampoline_get_MyString(object northstarObject)
            {
                var ret = ((global::InheritanceChild)northstarObject).@MyString;
                return global::Northstar.NativeInterop.VariantUtils.CreateFrom<string>(ret);
            }
            static void trampoline_set_MyString(object northstarObject, in northstar_variant value)
            {
                ((global::InheritanceChild)northstarObject).@MyString = global::Northstar.NativeInterop.VariantUtils.ConvertTo<string>(value);
            }
            static northstar_variant trampoline_get_MyInteger(object northstarObject)
            {
                var ret = ((global::InheritanceChild)northstarObject).@MyInteger;
                return global::Northstar.NativeInterop.VariantUtils.CreateFrom<int>(ret);
            }
            static void trampoline_set_MyInteger(object northstarObject, in northstar_variant value)
            {
                ((global::InheritanceChild)northstarObject).@MyInteger = global::Northstar.NativeInterop.VariantUtils.ConvertTo<int>(value);
            }
            var aux_delegate_get_MyString = trampoline_get_MyString;
            var aux_delegate_set_MyString = trampoline_set_MyString;
            collector.TryAdd(PropertyName.@MyString, new(aux_delegate_get_MyString.Method.MethodHandle.GetFunctionPointer()), new(aux_delegate_set_MyString.Method.MethodHandle.GetFunctionPointer()));
            var aux_delegate_get_MyInteger = trampoline_get_MyInteger;
            var aux_delegate_set_MyInteger = trampoline_set_MyInteger;
            collector.TryAdd(PropertyName.@MyInteger, new(aux_delegate_get_MyInteger.Method.MethodHandle.GetFunctionPointer()), new(aux_delegate_set_MyInteger.Method.MethodHandle.GetFunctionPointer()));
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
        properties.Add(new(type: (global::Northstar.Variant.Type)4, name: PropertyName.@MyString, hint: (global::Northstar.PropertyHint)0, hintString: "", usage: (global::Northstar.PropertyUsageFlags)4096, exported: false));
        properties.Add(new(type: (global::Northstar.Variant.Type)2, name: PropertyName.@MyInteger, hint: (global::Northstar.PropertyHint)0, hintString: "", usage: (global::Northstar.PropertyUsageFlags)4102, exported: true));
        return properties;
    }
#pragma warning restore CS0109
}

using Northstar;
using Northstar.NativeInterop;

partial class AbstractGenericNode<T>
{
#pragma warning disable CS0109 // Disable warning about redundant 'new' keyword
    /// <summary>
    /// Cached StringNames for the properties and fields contained in this class, for fast lookup.
    /// </summary>
    public new class PropertyName : global::Northstar.Node.PropertyName {
        /// <summary>
        /// Cached name for the 'MyArray' property.
        /// </summary>
        public new static readonly global::Northstar.StringName @MyArray = "MyArray";
    }
    protected internal new static partial class NorthstarInternal
    {
        public static void GetNorthstarPropertyTrampolines(global::Northstar.Bridge.PropertyTrampolineCollector collector)
        {
            static northstar_variant trampoline_get_MyArray(object northstarObject)
            {
                var ret = ((global::AbstractGenericNode<T>)northstarObject).@MyArray;
                return global::Northstar.NativeInterop.VariantUtils.CreateFromArray(ret);
            }
            static void trampoline_set_MyArray(object northstarObject, in northstar_variant value)
            {
                ((global::AbstractGenericNode<T>)northstarObject).@MyArray = global::Northstar.NativeInterop.VariantUtils.ConvertToArray<T>(value);
            }
            var aux_delegate_get_MyArray = trampoline_get_MyArray;
            var aux_delegate_set_MyArray = trampoline_set_MyArray;
            collector.TryAdd(PropertyName.@MyArray, new(aux_delegate_get_MyArray.Method.MethodHandle.GetFunctionPointer()), new(aux_delegate_set_MyArray.Method.MethodHandle.GetFunctionPointer()));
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
        properties.Add(new(type: (global::Northstar.Variant.Type)28, name: PropertyName.@MyArray, hint: (global::Northstar.PropertyHint)0, hintString: "", usage: (global::Northstar.PropertyUsageFlags)4102, exported: true));
        return properties;
    }
#pragma warning restore CS0109
}

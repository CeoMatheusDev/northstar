using Northstar;
using Northstar.NativeInterop;

partial class GenericClass<T>
{
partial class NestedClass
{
#pragma warning disable CS0109 // Disable warning about redundant 'new' keyword
    /// <summary>
    /// Cached StringNames for the methods contained in this class, for fast lookup.
    /// </summary>
    public new class MethodName : global::Northstar.NorthstarObject.MethodName {
    }
    protected internal new static partial class NorthstarInternal
    {
        public static void GetNorthstarMethodTrampolines(global::Northstar.Bridge.MethodTrampolineCollector collector)
        {
        }
    }
#pragma warning restore CS0109
}
}

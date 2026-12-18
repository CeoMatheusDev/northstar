using Northstar;
using Northstar.NativeInterop;

partial class Methods
{
#pragma warning disable CS0109 // Disable warning about redundant 'new' keyword
    /// <summary>
    /// Cached StringNames for the methods contained in this class, for fast lookup.
    /// </summary>
    public new class MethodName : global::Northstar.NorthstarObject.MethodName {
        /// <summary>
        /// Cached name for the 'MethodWithOverload' method.
        /// </summary>
        public new static readonly global::Northstar.StringName @MethodWithOverload = "MethodWithOverload";
    }
    /// <summary>
    /// Get the method information for all the methods declared in this class.
    /// This method is used by Northstar to register the available methods in the editor.
    /// Do not call this method.
    /// </summary>
    [global::System.ComponentModel.EditorBrowsable(global::System.ComponentModel.EditorBrowsableState.Never)]
    internal new static global::System.Collections.Generic.List<global::Northstar.Bridge.MethodInfo> GetNorthstarMethodList()
    {
        var methods = new global::System.Collections.Generic.List<global::Northstar.Bridge.MethodInfo>(3);
        methods.Add(new(name: MethodName.@MethodWithOverload, returnVal: new(type: (global::Northstar.Variant.Type)0, name: "", hint: (global::Northstar.PropertyHint)0, hintString: "", usage: (global::Northstar.PropertyUsageFlags)6, exported: false), flags: (global::Northstar.MethodFlags)1, arguments: null, defaultArguments: null));
        methods.Add(new(name: MethodName.@MethodWithOverload, returnVal: new(type: (global::Northstar.Variant.Type)0, name: "", hint: (global::Northstar.PropertyHint)0, hintString: "", usage: (global::Northstar.PropertyUsageFlags)6, exported: false), flags: (global::Northstar.MethodFlags)1, arguments: new() { new(type: (global::Northstar.Variant.Type)2, name: "a", hint: (global::Northstar.PropertyHint)0, hintString: "", usage: (global::Northstar.PropertyUsageFlags)6, exported: false),  }, defaultArguments: null));
        methods.Add(new(name: MethodName.@MethodWithOverload, returnVal: new(type: (global::Northstar.Variant.Type)0, name: "", hint: (global::Northstar.PropertyHint)0, hintString: "", usage: (global::Northstar.PropertyUsageFlags)6, exported: false), flags: (global::Northstar.MethodFlags)1, arguments: new() { new(type: (global::Northstar.Variant.Type)2, name: "a", hint: (global::Northstar.PropertyHint)0, hintString: "", usage: (global::Northstar.PropertyUsageFlags)6, exported: false), new(type: (global::Northstar.Variant.Type)2, name: "b", hint: (global::Northstar.PropertyHint)0, hintString: "", usage: (global::Northstar.PropertyUsageFlags)6, exported: false),  }, defaultArguments: null));
        return methods;
    }
    protected internal new static partial class NorthstarInternal
    {
        public static void GetNorthstarMethodTrampolines(global::Northstar.Bridge.MethodTrampolineCollector collector)
        {
            static northstar_variant trampoline_0_MethodWithOverload(object northstarObject, NativeVariantPtrArgs args, ref northstar_variant_call_error callError)
            {
                if (args.Count != 0) {
                    callError = northstar_variant_call_error.CreateInvalidArgumentCountError(expected: 0, provided: args.Count);
                    return default;
                }
                ((global::Methods)northstarObject).@MethodWithOverload();
                return default;
            }
            var aux_delegate_0_MethodWithOverload = trampoline_0_MethodWithOverload;
            collector.TryAdd(new(MethodName.@MethodWithOverload, 0), new(aux_delegate_0_MethodWithOverload.Method.MethodHandle.GetFunctionPointer(), isStatic: false));
            static northstar_variant trampoline_1_MethodWithOverload(object northstarObject, NativeVariantPtrArgs args, ref northstar_variant_call_error callError)
            {
                if (args.Count != 1) {
                    callError = northstar_variant_call_error.CreateInvalidArgumentCountError(expected: 1, provided: args.Count);
                    return default;
                }
                ((global::Methods)northstarObject).@MethodWithOverload(global::Northstar.NativeInterop.VariantUtils.ConvertTo<int>(args[0]));
                return default;
            }
            var aux_delegate_1_MethodWithOverload = trampoline_1_MethodWithOverload;
            collector.TryAdd(new(MethodName.@MethodWithOverload, 1), new(aux_delegate_1_MethodWithOverload.Method.MethodHandle.GetFunctionPointer(), isStatic: false));
            static northstar_variant trampoline_2_MethodWithOverload(object northstarObject, NativeVariantPtrArgs args, ref northstar_variant_call_error callError)
            {
                if (args.Count != 2) {
                    callError = northstar_variant_call_error.CreateInvalidArgumentCountError(expected: 2, provided: args.Count);
                    return default;
                }
                ((global::Methods)northstarObject).@MethodWithOverload(global::Northstar.NativeInterop.VariantUtils.ConvertTo<int>(args[0]), global::Northstar.NativeInterop.VariantUtils.ConvertTo<int>(args[1]));
                return default;
            }
            var aux_delegate_2_MethodWithOverload = trampoline_2_MethodWithOverload;
            collector.TryAdd(new(MethodName.@MethodWithOverload, 2), new(aux_delegate_2_MethodWithOverload.Method.MethodHandle.GetFunctionPointer(), isStatic: false));
        }
    }
#pragma warning restore CS0109
}

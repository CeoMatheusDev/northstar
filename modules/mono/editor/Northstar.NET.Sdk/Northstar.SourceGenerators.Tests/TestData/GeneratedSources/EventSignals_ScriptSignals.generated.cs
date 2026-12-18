using Northstar;
using Northstar.NativeInterop;

partial class EventSignals
{
#pragma warning disable CS0109 // Disable warning about redundant 'new' keyword
    /// <summary>
    /// Cached StringNames for the signals contained in this class, for fast lookup.
    /// </summary>
    public new class SignalName : global::Northstar.NorthstarObject.SignalName {
        /// <summary>
        /// Cached name for the 'MySignal' signal.
        /// </summary>
        public new static readonly global::Northstar.StringName @MySignal = "MySignal";
    }
    /// <summary>
    /// Get the signal information for all the signals declared in this class.
    /// This method is used by Northstar to register the available signals in the editor.
    /// Do not call this method.
    /// </summary>
    [global::System.ComponentModel.EditorBrowsable(global::System.ComponentModel.EditorBrowsableState.Never)]
    internal new static global::System.Collections.Generic.List<global::Northstar.Bridge.MethodInfo> GetNorthstarSignalList()
    {
        var signals = new global::System.Collections.Generic.List<global::Northstar.Bridge.MethodInfo>(1);
        signals.Add(new(name: SignalName.@MySignal, returnVal: new(type: (global::Northstar.Variant.Type)0, name: "", hint: (global::Northstar.PropertyHint)0, hintString: "", usage: (global::Northstar.PropertyUsageFlags)6, exported: false), flags: (global::Northstar.MethodFlags)1, arguments: new() { new(type: (global::Northstar.Variant.Type)4, name: "str", hint: (global::Northstar.PropertyHint)0, hintString: "", usage: (global::Northstar.PropertyUsageFlags)6, exported: false), new(type: (global::Northstar.Variant.Type)2, name: "num", hint: (global::Northstar.PropertyHint)0, hintString: "", usage: (global::Northstar.PropertyUsageFlags)6, exported: false),  }, defaultArguments: null));
        return signals;
    }
    protected internal new static partial class NorthstarInternal
    {
        public static void GetNorthstarRaiseSignalTrampolines(global::Northstar.Bridge.RaiseSignalTrampolineCollector collector)
        {
            static void trampoline_2_MySignal(object northstarObject, NativeVariantPtrArgs args, ref northstar_variant_call_error callError)
            {
                if (args.Count != 2) {
                    callError = northstar_variant_call_error.CreateInvalidArgumentCountError(expected: 2, provided: args.Count);
                    return;
                }
                ((global::EventSignals)northstarObject).backing_MySignal?.Invoke(global::Northstar.NativeInterop.VariantUtils.ConvertTo<string>(args[0]), global::Northstar.NativeInterop.VariantUtils.ConvertTo<int>(args[1]));
            }
            var aux_delegate_2_MySignal = trampoline_2_MySignal;
            collector.TryAdd(new(SignalName.@MySignal, 2), new(aux_delegate_2_MySignal.Method.MethodHandle.GetFunctionPointer()));
        }
    }
#pragma warning restore CS0109
    private global::EventSignals.MySignalEventHandler backing_MySignal;
    /// <inheritdoc cref="global::EventSignals.MySignalEventHandler"/>
    public event global::EventSignals.MySignalEventHandler @MySignal {
        add => backing_MySignal += value;
        remove => backing_MySignal -= value;
    }
    protected void EmitSignalMySignal(string @str, int @num)
    {
        EmitSignal(SignalName.MySignal, [@str, @num]);
    }
}

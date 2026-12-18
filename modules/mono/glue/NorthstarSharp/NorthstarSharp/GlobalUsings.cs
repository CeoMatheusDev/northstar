#if REAL_T_IS_DOUBLE
global using real_t = System.Double;
#else
global using real_t = System.Single;
#endif

global using unsafe MethodTrampolineDelegate = delegate* managed<
    /* northstarObject: */ object,
    /* args: */ Northstar.NativeInterop.NativeVariantPtrArgs,
    /* callError: */ ref Northstar.NativeInterop.northstar_variant_call_error,
    /* return (value): */ Northstar.NativeInterop.northstar_variant>;
global using unsafe PropertyGetterTrampolineDelegate = delegate* managed<
    /* northstarObject: */ object,
    /* return (value): */ Northstar.NativeInterop.northstar_variant>;
global using unsafe PropertySetterTrampolineDelegate = delegate* managed<
    /* northstarObject: */ object,
    /* value: */ in Northstar.NativeInterop.northstar_variant,
    /* return: */ void>;
global using unsafe RaiseSignalTrampolineDelegate = delegate* managed<
    /* northstarObject: */ object,
    /* args: */ Northstar.NativeInterop.NativeVariantPtrArgs,
    /* callError: */ ref Northstar.NativeInterop.northstar_variant_call_error,
    /* return */ void>;

global using unsafe TryAddMethodTrampolineDelegate = delegate* unmanaged<
    /* scriptPtr: */ System.IntPtr,
    /* name: */ Northstar.NativeInterop.northstar_string_name*,
    /* argCount: */ int,
    /* trampolineDelegate: */ void*,
    /* isStatic: */ Northstar.NativeInterop.northstar_bool,
    /* return */ void>;
global using unsafe TryAddPropertyTrampolineDelegate = delegate* unmanaged<
    /* scriptPtr: */ System.IntPtr,
    /* name: */ Northstar.NativeInterop.northstar_string_name*,
    /* getterTrampolineDelegate: */ void*,
    /* setterTrampolineDelegate: */ void*,
    /* return */ void>;
global using unsafe TryAddRaiseSignalTrampolineDelegate = delegate* unmanaged<
    /* scriptPtr: */ System.IntPtr,
    /* name: */ Northstar.NativeInterop.northstar_string_name*,
    /* argCount: */ int,
    /* trampolineDelegate: */ void*,
    /* return */ void>;

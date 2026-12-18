using System;
using System.Runtime.InteropServices;
using Northstar.NativeInterop;

namespace Northstar.Bridge
{
    internal static class CSharpInstanceBridge
    {
        [UnmanagedCallersOnly]
        internal static unsafe northstar_bool Call(IntPtr northstarObjectGCHandle, northstar_string_name* method,
            northstar_variant** args, int argCount, northstar_variant_call_error* refCallError, northstar_variant* outRet)
        {
            try
            {
                var northstarObject = (NorthstarObject)GCHandle.FromIntPtr(northstarObjectGCHandle).Target;

                if (northstarObject == null)
                {
                    *outRet = default;
                    (*refCallError).Error = northstar_variant_call_error_error.NORTHSTAR_CALL_ERROR_CALL_ERROR_INSTANCE_IS_NULL;
                    return northstar_bool.False;
                }

                bool methodInvoked = northstarObject.InvokeNorthstarClassMethod(CustomUnsafe.AsRef(method),
                    new NativeVariantPtrArgs(args, argCount), out northstar_variant retValue);

                if (!methodInvoked)
                {
                    *outRet = default;
                    // This is important, as it tells Object::call that no method was called.
                    // Otherwise, it would prevent Object::call from calling native methods.
                    (*refCallError).Error = northstar_variant_call_error_error.NORTHSTAR_CALL_ERROR_CALL_ERROR_INVALID_METHOD;
                    return northstar_bool.False;
                }

                *outRet = retValue;
                return northstar_bool.True;
            }
            catch (Exception e)
            {
                ExceptionUtils.LogException(e);
                *outRet = default;
                return northstar_bool.False;
            }
        }

        [UnmanagedCallersOnly]
        internal static unsafe northstar_bool Set(IntPtr northstarObjectGCHandle, northstar_string_name* name, northstar_variant* value)
        {
            try
            {
                var northstarObject = (NorthstarObject)GCHandle.FromIntPtr(northstarObjectGCHandle).Target;

                if (northstarObject == null)
                    throw new InvalidOperationException("Northstar Object instance is null.");

                if (northstarObject.SetNorthstarClassPropertyValue(CustomUnsafe.AsRef(name), CustomUnsafe.AsRef(value)))
                {
                    return northstar_bool.True;
                }

                if (!northstarObject.HasNorthstarClassMethod(NorthstarObject.MethodName._Set.NativeValue.DangerousSelfRef))
                {
                    return northstar_bool.False;
                }

                var nameManaged = StringName.CreateTakingOwnershipOfDisposableValue(
                    NativeFuncs.northstarsharp_string_name_new_copy(CustomUnsafe.AsRef(name)));

                Variant valueManaged = Variant.CreateCopyingBorrowed(*value);

                return northstarObject._Set(nameManaged, valueManaged).ToNorthstarBool();
            }
            catch (Exception e)
            {
                ExceptionUtils.LogException(e);
                return northstar_bool.False;
            }
        }

        [UnmanagedCallersOnly]
        internal static unsafe northstar_bool Get(IntPtr northstarObjectGCHandle, northstar_string_name* name,
            northstar_variant* outRet)
        {
            try
            {
                var northstarObject = (NorthstarObject)GCHandle.FromIntPtr(northstarObjectGCHandle).Target;

                if (northstarObject == null)
                    throw new InvalidOperationException("Northstar Object instance is null.");

                // Properties
                if (northstarObject.GetNorthstarClassPropertyValue(CustomUnsafe.AsRef(name), out northstar_variant outRetValue))
                {
                    *outRet = outRetValue;
                    return northstar_bool.True;
                }

                // Signals
                if (northstarObject.HasNorthstarClassSignal(CustomUnsafe.AsRef(name)))
                {
                    northstar_signal signal = new northstar_signal(NativeFuncs.northstarsharp_string_name_new_copy(*name),
                        northstarObject.GetInstanceId());
                    *outRet = VariantUtils.CreateFromSignalTakingOwnershipOfDisposableValue(signal);
                    return northstar_bool.True;
                }

                // Methods
                if (northstarObject.HasNorthstarClassMethod(CustomUnsafe.AsRef(name)))
                {
                    northstar_callable method = new northstar_callable(NativeFuncs.northstarsharp_string_name_new_copy(*name),
                        northstarObject.GetInstanceId());
                    *outRet = VariantUtils.CreateFromCallableTakingOwnershipOfDisposableValue(method);
                    return northstar_bool.True;
                }

                if (!northstarObject.HasNorthstarClassMethod(NorthstarObject.MethodName._Get.NativeValue.DangerousSelfRef))
                {
                    return northstar_bool.False;
                }

                var nameManaged = StringName.CreateTakingOwnershipOfDisposableValue(
                    NativeFuncs.northstarsharp_string_name_new_copy(CustomUnsafe.AsRef(name)));

                Variant ret = northstarObject._Get(nameManaged);

                if (ret.VariantType == Variant.Type.Nil)
                {
                    *outRet = default;
                    return northstar_bool.False;
                }

                *outRet = ret.CopyNativeVariant();
                return northstar_bool.True;
            }
            catch (Exception e)
            {
                ExceptionUtils.LogException(e);
                *outRet = default;
                return northstar_bool.False;
            }
        }

        [UnmanagedCallersOnly]
        internal static unsafe northstar_bool CallViaTrampoline(
            MethodTrampolineDelegate methodTrampoline,
            IntPtr northstarObjectGCHandle, northstar_variant** args, int argCount,
            northstar_variant_call_error* refCallError, northstar_variant* outRet)
        {
            try
            {
                object northstarObject = GCHandle.FromIntPtr(northstarObjectGCHandle).Target;

                if (northstarObject == null)
                {
                    *outRet = default;
                    (*refCallError).Error = northstar_variant_call_error_error.NORTHSTAR_CALL_ERROR_CALL_ERROR_INSTANCE_IS_NULL;
                    return northstar_bool.False;
                }

                *outRet = methodTrampoline(northstarObject, new NativeVariantPtrArgs(args, argCount), ref *refCallError);
                return northstar_bool.True;
            }
            catch (Exception e)
            {
                ExceptionUtils.LogException(e);
                *outRet = default;
                return northstar_bool.False;
            }
        }

        [UnmanagedCallersOnly]
        internal static unsafe northstar_bool SetViaTrampoline(
            PropertySetterTrampolineDelegate setterTrampoline,
            IntPtr northstarObjectGCHandle, northstar_variant* value)
        {
            try
            {
                object northstarObject = GCHandle.FromIntPtr(northstarObjectGCHandle).Target;

                if (northstarObject == null)
                    throw new InvalidOperationException("Northstar Object instance is null.");

                setterTrampoline(northstarObject, *value);
                return northstar_bool.True;
            }
            catch (Exception e)
            {
                ExceptionUtils.LogException(e);
                return northstar_bool.False;
            }
        }

        [UnmanagedCallersOnly]
        internal static unsafe northstar_bool GetViaTrampoline(
            PropertyGetterTrampolineDelegate getterTrampoline,
            IntPtr northstarObjectGCHandle, northstar_variant* outRet)
        {
            try
            {
                object northstarObject = GCHandle.FromIntPtr(northstarObjectGCHandle).Target;

                if (northstarObject == null)
                    throw new InvalidOperationException("Northstar Object instance is null.");

                *outRet = getterTrampoline(northstarObject);
                return northstar_bool.True;
            }
            catch (Exception e)
            {
                ExceptionUtils.LogException(e);
                *outRet = default;
                return northstar_bool.False;
            }
        }

        [UnmanagedCallersOnly]
        internal static void CallDispose(IntPtr northstarObjectGCHandle, northstar_bool okIfNull)
        {
            try
            {
                var northstarObject = (NorthstarObject)GCHandle.FromIntPtr(northstarObjectGCHandle).Target;

                if (okIfNull.ToBool())
                    northstarObject?.Dispose();
                else
                    northstarObject!.Dispose();
            }
            catch (Exception e)
            {
                ExceptionUtils.LogException(e);
            }
        }

        [UnmanagedCallersOnly]
        internal static unsafe void CallToString(IntPtr northstarObjectGCHandle, northstar_string* outRes, northstar_bool* outValid)
        {
            try
            {
                var self = (NorthstarObject)GCHandle.FromIntPtr(northstarObjectGCHandle).Target;

                if (self == null)
                {
                    *outRes = default;
                    *outValid = northstar_bool.False;
                    return;
                }

                var resultStr = self.ToString();

                if (resultStr == null)
                {
                    *outRes = default;
                    *outValid = northstar_bool.False;
                    return;
                }

                *outRes = Marshaling.ConvertStringToNative(resultStr);
                *outValid = northstar_bool.True;
            }
            catch (Exception e)
            {
                ExceptionUtils.LogException(e);
                *outRes = default;
                *outValid = northstar_bool.False;
            }
        }

        [UnmanagedCallersOnly]
        internal static unsafe northstar_bool HasMethodUnknownParams(IntPtr northstarObjectGCHandle, northstar_string_name* method)
        {
            try
            {
                var northstarObject = (NorthstarObject)GCHandle.FromIntPtr(northstarObjectGCHandle).Target;

                if (northstarObject == null)
                    return northstar_bool.False;

                return northstarObject.HasNorthstarClassMethod(CustomUnsafe.AsRef(method)).ToNorthstarBool();
            }
            catch (Exception e)
            {
                ExceptionUtils.LogException(e);
                return northstar_bool.False;
            }
        }

        [UnmanagedCallersOnly]
        internal static unsafe void SerializeState(
            IntPtr northstarObjectGCHandle,
            northstar_dictionary* propertiesState,
            northstar_dictionary* signalEventsState
        )
        {
            try
            {
                var northstarObject = (NorthstarObject)GCHandle.FromIntPtr(northstarObjectGCHandle).Target;

                if (northstarObject == null)
                    return;

                // Call OnBeforeSerialize

                // ReSharper disable once SuspiciousTypeConversion.Global
                if (northstarObject is ISerializationListener serializationListener)
                    serializationListener.OnBeforeSerialize();

                // Save instance state

                using var info = NorthstarSerializationInfo.CreateCopyingBorrowed(
                    *propertiesState, *signalEventsState);

                northstarObject.SaveNorthstarObjectData(info);
            }
            catch (Exception e)
            {
                ExceptionUtils.LogException(e);
            }
        }

        [UnmanagedCallersOnly]
        internal static unsafe void DeserializeState(
            IntPtr northstarObjectGCHandle,
            northstar_dictionary* propertiesState,
            northstar_dictionary* signalEventsState
        )
        {
            try
            {
                var northstarObject = (NorthstarObject)GCHandle.FromIntPtr(northstarObjectGCHandle).Target;

                if (northstarObject == null)
                    return;

                // Restore instance state

                using var info = NorthstarSerializationInfo.CreateCopyingBorrowed(
                    *propertiesState, *signalEventsState);

                northstarObject.RestoreNorthstarObjectData(info);

                // Call OnAfterDeserialize

                // ReSharper disable once SuspiciousTypeConversion.Global
                if (northstarObject is ISerializationListener serializationListener)
                    serializationListener.OnAfterDeserialize();
            }
            catch (Exception e)
            {
                ExceptionUtils.LogException(e);
            }
        }
    }
}

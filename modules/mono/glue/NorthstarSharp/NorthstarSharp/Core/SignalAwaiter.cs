using System;
using System.Runtime.InteropServices;
using Northstar.NativeInterop;

namespace Northstar
{
    public class SignalAwaiter : IAwaiter<Variant[]>, IAwaitable<Variant[]>
    {
        private bool _completed;
        private Variant[] _result;
        private Action _continuation;

        public SignalAwaiter(NorthstarObject source, StringName signal, NorthstarObject target)
        {
            var awaiterGcHandle = CustomGCHandle.AllocStrong(this);
            using northstar_string_name signalSrc = NativeFuncs.northstarsharp_string_name_new_copy(
                (northstar_string_name)(signal?.NativeValue ?? default));
            NativeFuncs.northstarsharp_internal_signal_awaiter_connect(NorthstarObject.GetPtr(source), in signalSrc,
                NorthstarObject.GetPtr(target), GCHandle.ToIntPtr(awaiterGcHandle));
        }

        public bool IsCompleted => _completed;

        public void OnCompleted(Action continuation)
        {
            _continuation = continuation;
        }

        public Variant[] GetResult() => _result;

        public IAwaiter<Variant[]> GetAwaiter() => this;

        [UnmanagedCallersOnly]
        internal static unsafe void SignalCallback(IntPtr awaiterGCHandlePtr, northstar_variant** args, int argCount,
            northstar_bool* outAwaiterIsNull)
        {
            try
            {
                var awaiter = (SignalAwaiter)GCHandle.FromIntPtr(awaiterGCHandlePtr).Target;

                if (awaiter == null)
                {
                    *outAwaiterIsNull = northstar_bool.True;
                    return;
                }

                *outAwaiterIsNull = northstar_bool.False;

                awaiter._completed = true;

                if (argCount > 0)
                {
                    Variant[] signalArgs = new Variant[argCount];

                    for (int i = 0; i < argCount; i++)
                        signalArgs[i] = Variant.CreateCopyingBorrowed(*args[i]);

                    awaiter._result = signalArgs;
                }
                else
                {
                    awaiter._result = [];
                }

                awaiter._continuation?.Invoke();
            }
            catch (Exception e)
            {
                ExceptionUtils.LogException(e);
                *outAwaiterIsNull = northstar_bool.False;
            }
        }
    }
}

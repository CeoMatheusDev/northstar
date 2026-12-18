using System;
using System.Collections.Concurrent;
using System.Runtime.InteropServices;
using Northstar.NativeInterop;

#nullable enable

namespace Northstar
{
    internal static class DisposablesTracker
    {
        [UnmanagedCallersOnly]
        internal static void OnNorthstarShuttingDown()
        {
            try
            {
                OnNorthstarShuttingDownImpl();
            }
            catch (Exception e)
            {
                ExceptionUtils.LogException(e);
            }
        }

        private static void OnNorthstarShuttingDownImpl()
        {
            bool isStdoutVerbose;

            try
            {
                isStdoutVerbose = OS.IsStdOutVerbose();
            }
            catch (ObjectDisposedException)
            {
                // OS singleton already disposed. Maybe OnUnloading was called twice.
                isStdoutVerbose = false;
            }

            if (isStdoutVerbose)
                GD.Print("Unloading: Disposing tracked instances...");

            // Dispose Northstar Objects first, and only then dispose other disposables
            // like StringName, NodePath, Northstar.Collections.Array/Dictionary, etc.
            // The Northstar Object Dispose() method may need any of the later instances.

            foreach (WeakReference<NorthstarObject> item in NorthstarObjectInstances.Keys)
            {
                if (item.TryGetTarget(out NorthstarObject? self))
                    self.Dispose();
            }

            foreach (WeakReference<IDisposable> item in OtherInstances.Keys)
            {
                if (item.TryGetTarget(out IDisposable? self))
                    self.Dispose();
            }

            if (isStdoutVerbose)
                GD.Print("Unloading: Finished disposing tracked instances.");
        }

        private static ConcurrentDictionary<WeakReference<NorthstarObject>, byte> NorthstarObjectInstances { get; } =
            new();

        private static ConcurrentDictionary<WeakReference<IDisposable>, byte> OtherInstances { get; } =
            new();

        public static WeakReference<NorthstarObject> RegisterNorthstarObject(NorthstarObject northstarObject)
        {
            var weakReferenceToSelf = new WeakReference<NorthstarObject>(northstarObject);
            NorthstarObjectInstances.TryAdd(weakReferenceToSelf, 0);
            return weakReferenceToSelf;
        }

        public static WeakReference<IDisposable> RegisterDisposable(IDisposable disposable)
        {
            var weakReferenceToSelf = new WeakReference<IDisposable>(disposable);
            OtherInstances.TryAdd(weakReferenceToSelf, 0);
            return weakReferenceToSelf;
        }

        public static void UnregisterNorthstarObject(NorthstarObject northstarObject, WeakReference<NorthstarObject> weakReferenceToSelf)
        {
            if (!NorthstarObjectInstances.TryRemove(weakReferenceToSelf, out _))
                throw new ArgumentException("Northstar Object not registered.", nameof(weakReferenceToSelf));
        }

        public static void UnregisterDisposable(WeakReference<IDisposable> weakReference)
        {
            if (!OtherInstances.TryRemove(weakReference, out _))
                throw new ArgumentException("Disposable not registered.", nameof(weakReference));
        }
    }
}

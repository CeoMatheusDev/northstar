using System;
using System.Runtime.InteropServices;
using Northstar.NativeInterop;

namespace Northstar
{
    public static class Dispatcher
    {
        internal static NorthstarTaskScheduler DefaultNorthstarTaskScheduler;

        internal static void InitializeDefaultNorthstarTaskScheduler()
        {
            DefaultNorthstarTaskScheduler?.Dispose();
            DefaultNorthstarTaskScheduler = new NorthstarTaskScheduler();
        }

        public static NorthstarSynchronizationContext SynchronizationContext => DefaultNorthstarTaskScheduler.Context;
    }
}

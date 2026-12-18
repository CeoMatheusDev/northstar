using System;

#nullable enable

namespace Northstar
{
    /// <summary>
    /// Exposes the target class as a global script class to Northstar Engine.
    /// </summary>
    [AttributeUsage(AttributeTargets.Class)]
    public sealed class GlobalClassAttribute : Attribute { }
}

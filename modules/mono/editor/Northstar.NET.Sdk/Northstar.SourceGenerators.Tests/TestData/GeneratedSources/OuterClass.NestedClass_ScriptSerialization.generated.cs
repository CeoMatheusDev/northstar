using Northstar;
using Northstar.NativeInterop;

partial struct OuterClass
{
partial class NestedClass
{
    /// <inheritdoc/>
    [global::System.ComponentModel.EditorBrowsable(global::System.ComponentModel.EditorBrowsableState.Never)]
    protected override void SaveNorthstarObjectData(global::Northstar.Bridge.NorthstarSerializationInfo info)
    {
        base.SaveNorthstarObjectData(info);
    }
    /// <inheritdoc/>
    [global::System.ComponentModel.EditorBrowsable(global::System.ComponentModel.EditorBrowsableState.Never)]
    protected override void RestoreNorthstarObjectData(global::Northstar.Bridge.NorthstarSerializationInfo info)
    {
        base.RestoreNorthstarObjectData(info);
    }
}
}

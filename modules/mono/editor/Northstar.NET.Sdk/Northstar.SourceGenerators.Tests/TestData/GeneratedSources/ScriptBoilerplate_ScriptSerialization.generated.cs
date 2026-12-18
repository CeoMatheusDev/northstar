using Northstar;
using Northstar.NativeInterop;

partial class ScriptBoilerplate
{
    /// <inheritdoc/>
    [global::System.ComponentModel.EditorBrowsable(global::System.ComponentModel.EditorBrowsableState.Never)]
    protected override void SaveNorthstarObjectData(global::Northstar.Bridge.NorthstarSerializationInfo info)
    {
        base.SaveNorthstarObjectData(info);
        info.AddProperty(PropertyName.@_nodePath, global::Northstar.Variant.From<global::Northstar.NodePath>(this.@_nodePath));
        info.AddProperty(PropertyName.@_velocity, global::Northstar.Variant.From<int>(this.@_velocity));
    }
    /// <inheritdoc/>
    [global::System.ComponentModel.EditorBrowsable(global::System.ComponentModel.EditorBrowsableState.Never)]
    protected override void RestoreNorthstarObjectData(global::Northstar.Bridge.NorthstarSerializationInfo info)
    {
        base.RestoreNorthstarObjectData(info);
        if (info.TryGetProperty(PropertyName.@_nodePath, out var _value__nodePath))
            this.@_nodePath = _value__nodePath.As<global::Northstar.NodePath>();
        if (info.TryGetProperty(PropertyName.@_velocity, out var _value__velocity))
            this.@_velocity = _value__velocity.As<int>();
    }
}

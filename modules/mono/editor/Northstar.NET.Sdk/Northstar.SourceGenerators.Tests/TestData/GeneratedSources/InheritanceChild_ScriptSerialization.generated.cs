using Northstar;
using Northstar.NativeInterop;

partial class InheritanceChild
{
    /// <inheritdoc/>
    [global::System.ComponentModel.EditorBrowsable(global::System.ComponentModel.EditorBrowsableState.Never)]
    protected override void SaveNorthstarObjectData(global::Northstar.Bridge.NorthstarSerializationInfo info)
    {
        base.SaveNorthstarObjectData(info);
        info.AddProperty(PropertyName.@MyString, global::Northstar.Variant.From<string>(this.@MyString));
        info.AddProperty(PropertyName.@MyInteger, global::Northstar.Variant.From<int>(this.@MyInteger));
    }
    /// <inheritdoc/>
    [global::System.ComponentModel.EditorBrowsable(global::System.ComponentModel.EditorBrowsableState.Never)]
    protected override void RestoreNorthstarObjectData(global::Northstar.Bridge.NorthstarSerializationInfo info)
    {
        base.RestoreNorthstarObjectData(info);
        if (info.TryGetProperty(PropertyName.@MyString, out var _value_MyString))
            this.@MyString = _value_MyString.As<string>();
        if (info.TryGetProperty(PropertyName.@MyInteger, out var _value_MyInteger))
            this.@MyInteger = _value_MyInteger.As<int>();
    }
}

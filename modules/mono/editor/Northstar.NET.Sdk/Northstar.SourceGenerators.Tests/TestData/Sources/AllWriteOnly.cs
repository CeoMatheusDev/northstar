using Northstar;

public partial class AllWriteOnly : NorthstarObject
{
    private bool _writeOnlyBackingField = false;
    public bool WriteOnlyProperty { set => _writeOnlyBackingField = value; }
}

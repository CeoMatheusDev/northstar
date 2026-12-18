using Northstar;

public partial class Generic<T> : NorthstarObject
{
    private int _field;
}

// Generic again but different generic parameters
public partial class {|GD0003:Generic|}<T, R> : NorthstarObject
{
    private int _field;
}

// Generic again but without generic parameters
public partial class {|GD0003:Generic|} : NorthstarObject
{
    private int _field;
}

using Northstar;

public abstract partial class AbstractGenericNode<[MustBeVariant] T> : Node
{
    [Export] // This should be included, but without type hints.
    public Northstar.Collections.Array<T> MyArray { get; set; } = new();
}

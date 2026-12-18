using Northstar;

namespace NamespaceA
{
    partial class SameName : NorthstarObject
    {
        private int _field;
    }
}

// SameName again but different namespace
namespace NamespaceB
{
    partial class {|GD0003:SameName|} : NorthstarObject
    {
        private int _field;
    }
}

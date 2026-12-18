using Northstar;

// This works because it inherits from NorthstarObject.
[GlobalClass]
public partial class CustomGlobalClass1 : NorthstarObject
{

}

// This works because it inherits from an object that inherits from NorthstarObject
[GlobalClass]
public partial class CustomGlobalClass2 : Node
{

}

// This raises a GD0401 diagnostic error: global classes must inherit from NorthstarObject
[GlobalClass]
public partial class {|GD0401:CustomGlobalClass3|}
{

}

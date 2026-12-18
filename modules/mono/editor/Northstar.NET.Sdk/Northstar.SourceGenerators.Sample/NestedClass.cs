using System;

namespace Northstar.SourceGenerators.Sample;

public partial class NestedClass : NorthstarObject
{
    public partial class NestedClass2 : NorthstarObject
    {
        public partial class NestedClass3 : NorthstarObject
        {
            [Signal]
            public delegate void MySignalEventHandler(string str, int num);

            [Export] private String _fieldString = "foo";
            [Export] private String PropertyString { get; set; } = "foo";

            private void Method()
            {
            }
        }
    }
}

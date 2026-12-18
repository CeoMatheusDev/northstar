using Northstar;
using Northstar.Collections;

public partial class ExportDiagnostics_GD0107_OK : Node
{
    [Export]
    public Node NodeField;

    [Export]
    public Node[] SystemArrayOfNodesField;

    [Export]
    public Array<Node> NorthstarArrayOfNodesField;

    [Export]
    public Dictionary<Node, string> NorthstarDictionaryWithNodeAsKeyField;

    [Export]
    public Dictionary<string, Node> NorthstarDictionaryWithNodeAsValueField;

    [Export]
    public Node NodeProperty { get; set; }

    [Export]
    public Node[] SystemArrayOfNodesProperty { get; set; }

    [Export]
    public Array<Node> NorthstarArrayOfNodesProperty { get; set; }

    [Export]
    public Dictionary<Node, string> NorthstarDictionaryWithNodeAsKeyProperty { get; set; }

    [Export]
    public Dictionary<string, Node> NorthstarDictionaryWithNodeAsValueProperty { get; set; }
}

public partial class ExportDiagnostics_GD0107_KO : Resource
{
    [Export]
    public Node {|GD0107:NodeField|};

    [Export]
    public Node[] {|GD0107:SystemArrayOfNodesField|};

    [Export]
    public Array<Node> {|GD0107:NorthstarArrayOfNodesField|};

    [Export]
    public Dictionary<Node, string> {|GD0107:NorthstarDictionaryWithNodeAsKeyField|};

    [Export]
    public Dictionary<string, Node> {|GD0107:NorthstarDictionaryWithNodeAsValueField|};

    [Export]
    public Node {|GD0107:NodeProperty|} { get; set; }

    [Export]
    public Node[] {|GD0107:SystemArrayOfNodesProperty|} { get; set; }

    [Export]
    public Array<Node> {|GD0107:NorthstarArrayOfNodesProperty|} { get; set; }

    [Export]
    public Dictionary<Node, string> {|GD0107:NorthstarDictionaryWithNodeAsKeyProperty|} { get; set; }

    [Export]
    public Dictionary<string, Node> {|GD0107:NorthstarDictionaryWithNodeAsValueProperty|} { get; set; }
}

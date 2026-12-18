namespace Northstar.SourceGenerators.Sample;

public partial class EventSignals : NorthstarObject
{
    [Signal]
    public delegate void MySignalEventHandler(string str, int num);
}

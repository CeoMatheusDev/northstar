using System;

namespace Northstar.SourceGenerators.Sample
{
    public partial class AllWriteOnly : NorthstarObject
    {
        private bool _writeOnlyBackingField = false;
        public bool WriteOnlyProperty { set => _writeOnlyBackingField = value; }
    }
}

using System.Collections.Immutable;
using Microsoft.CodeAnalysis;

namespace Northstar.SourceGenerators
{
    public readonly struct NorthstarMethodData
    {
        public NorthstarMethodData(IMethodSymbol method, ImmutableArray<MarshalType> paramTypes,
            ImmutableArray<ITypeSymbol> paramTypeSymbols, (MarshalType MarshalType, ITypeSymbol TypeSymbol)? retType)
        {
            Method = method;
            ParamTypes = paramTypes;
            ParamTypeSymbols = paramTypeSymbols;
            RetType = retType;
        }

        public IMethodSymbol Method { get; }
        public ImmutableArray<MarshalType> ParamTypes { get; }
        public ImmutableArray<ITypeSymbol> ParamTypeSymbols { get; }
        public (MarshalType MarshalType, ITypeSymbol TypeSymbol)? RetType { get; }
    }

    public readonly struct NorthstarSignalDelegateData
    {
        public NorthstarSignalDelegateData(string name, INamedTypeSymbol delegateSymbol, NorthstarMethodData invokeMethodData)
        {
            Name = name;
            DelegateSymbol = delegateSymbol;
            InvokeMethodData = invokeMethodData;
        }

        public string Name { get; }
        public INamedTypeSymbol DelegateSymbol { get; }
        public NorthstarMethodData InvokeMethodData { get; }
    }

    public readonly struct NorthstarPropertyData
    {
        public NorthstarPropertyData(IPropertySymbol propertySymbol, MarshalType type)
        {
            PropertySymbol = propertySymbol;
            Type = type;
        }

        public IPropertySymbol PropertySymbol { get; }
        public MarshalType Type { get; }

        public bool IsReadOnly => PropertySymbol.IsReadOnly ||
                                  PropertySymbol.SetMethodOrBaseSetMethod() is { IsInitOnly: true };
        public bool IsWriteOnly => PropertySymbol.IsWriteOnly;
    }

    public readonly struct NorthstarFieldData
    {
        public NorthstarFieldData(IFieldSymbol fieldSymbol, MarshalType type)
        {
            FieldSymbol = fieldSymbol;
            Type = type;
        }

        public IFieldSymbol FieldSymbol { get; }
        public MarshalType Type { get; }

        public bool IsReadOnly => FieldSymbol.IsReadOnly;
    }

    public struct NorthstarPropertyOrFieldData
    {
        public NorthstarPropertyOrFieldData(ISymbol symbol, MarshalType type)
        {
            Symbol = symbol;
            Type = type;
        }

        public NorthstarPropertyOrFieldData(NorthstarPropertyData propertyData)
            : this(propertyData.PropertySymbol, propertyData.Type)
        {
        }

        public NorthstarPropertyOrFieldData(NorthstarFieldData fieldData)
            : this(fieldData.FieldSymbol, fieldData.Type)
        {
        }

        public ISymbol Symbol { get; }
        public MarshalType Type { get; }
    }
}

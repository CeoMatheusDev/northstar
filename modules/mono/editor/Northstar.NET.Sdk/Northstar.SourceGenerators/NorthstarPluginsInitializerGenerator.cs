using System.Text;
using Microsoft.CodeAnalysis;
using Microsoft.CodeAnalysis.Text;

namespace Northstar.SourceGenerators
{
    [Generator]
    public class NorthstarPluginsInitializerGenerator : ISourceGenerator
    {
        public void Initialize(GeneratorInitializationContext context)
        {
        }

        public void Execute(GeneratorExecutionContext context)
        {
            if (context.IsNorthstarToolsProject() || context.IsNorthstarSourceGeneratorDisabled("NorthstarPluginsInitializer"))
                return;

            string source =
                @"using System;
using System.Runtime.InteropServices;
using Northstar.Bridge;
using Northstar.NativeInterop;

namespace NorthstarPlugins.Game
{
    internal static partial class Main
    {
        [UnmanagedCallersOnly(EntryPoint = ""northstarsharp_game_main_init"")]
        private static northstar_bool InitializeFromGameProject(IntPtr northstarDllHandle, IntPtr outManagedCallbacks,
            IntPtr unmanagedCallbacks, int unmanagedCallbacksSize)
        {
            try
            {
                NativeFuncs.Initialize(unmanagedCallbacks, unmanagedCallbacksSize);

                Marshaling.Initialize();

                DllImportResolver dllImportResolver = new NorthstarDllImportResolver(northstarDllHandle).OnResolveDllImport;

                var coreApiAssembly = typeof(global::Northstar.NorthstarObject).Assembly;

                NativeLibrary.SetDllImportResolver(coreApiAssembly, dllImportResolver);

                ManagedCallbacks.Create(outManagedCallbacks);

                ScriptManagerBridge.LookupScriptsInAssembly(typeof(global::NorthstarPlugins.Game.Main).Assembly);

                return northstar_bool.True;
            }
            catch (Exception e)
            {
                global::System.Console.Error.WriteLine(e);
                return false.ToNorthstarBool();
            }
        }
    }
}
";

            context.AddSource("NorthstarPlugins.Game.generated",
                SourceText.From(source, Encoding.UTF8));
        }
    }
}

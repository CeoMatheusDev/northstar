#pragma warning disable IDE1006 // Naming rule violation
// ReSharper disable InconsistentNaming

using System;
using System.Diagnostics.CodeAnalysis;
using System.Runtime.CompilerServices;
using Northstar;
using Northstar.NativeInterop;
using Northstar.SourceGenerators.Internal;
using NorthstarTools.IdeMessaging.Requests;

namespace NorthstarTools.Internals
{
    [GenerateUnmanagedCallbacks(typeof(InternalUnmanagedCallbacks))]
    internal static partial class Internal
    {
        public const string CSharpLanguageType = "CSharpScript";
        public const string CSharpLanguageExtension = ".cs";

        public static string FullExportTemplatesDir
        {
            get
            {
                northstar_icall_Internal_FullExportTemplatesDir(out northstar_string dest);
                using (dest)
                    return Marshaling.ConvertStringToManaged(dest);
            }
        }

        public static string SimplifyNorthstarPath(this string path) => Northstar.StringExtensions.SimplifyPath(path);

        public static bool IsMacOSAppBundleInstalled(string bundleId)
        {
            using northstar_string bundleIdIn = Marshaling.ConvertStringToNative(bundleId);
            return northstar_icall_Internal_IsMacOSAppBundleInstalled(bundleIdIn);
        }

        public static bool LipOCreateFile(string outputPath, string[] files)
        {
            using northstar_string outputPathIn = Marshaling.ConvertStringToNative(outputPath);
            using northstar_packed_string_array filesIn = Marshaling.ConvertSystemArrayToNativePackedStringArray(files);
            return northstar_icall_Internal_LipOCreateFile(outputPathIn, filesIn);
        }

        public static bool NorthstarIs32Bits() => northstar_icall_Internal_NorthstarIs32Bits();

        public static bool NorthstarIsRealTDouble() => northstar_icall_Internal_NorthstarIsRealTDouble();

        public static void NorthstarMainIteration() => northstar_icall_Internal_NorthstarMainIteration();

        public static bool IsAssembliesReloadingNeeded() => northstar_icall_Internal_IsAssembliesReloadingNeeded();

        public static void ReloadAssemblies() => northstar_icall_Internal_ReloadAssemblies();

        public static void EditorDebuggerNodeReloadScripts() => northstar_icall_Internal_EditorDebuggerNodeReloadScripts();

        public static void EditorTranslationParserAddParser(EditorTranslationParserPlugin translationParserPlugin) =>
            northstar_icall_EditorTranslationParser_AddParser(translationParserPlugin.NativeInstance);

        public static bool ScriptEditorEdit(Resource resource, int line, int col, bool grabFocus = true) =>
            northstar_icall_Internal_ScriptEditorEdit(resource.NativeInstance, line, col, grabFocus);

        public static void EditorNodeShowScriptScreen() => northstar_icall_Internal_EditorNodeShowScriptScreen();

        public static void EditorRunPlay() => northstar_icall_Internal_EditorRunPlay();

        public static void EditorRunStop() => northstar_icall_Internal_EditorRunStop();

        public static void EditorPlugin_AddControlToEditorRunBar(Control control) =>
            northstar_icall_Internal_EditorPlugin_AddControlToEditorRunBar(control.NativeInstance);

        public static void ScriptEditorDebugger_ReloadScripts() =>
            northstar_icall_Internal_ScriptEditorDebugger_ReloadScripts();

        public static string[] CodeCompletionRequest(CodeCompletionRequest.CompletionKind kind,
            string scriptFile)
        {
            using northstar_string scriptFileIn = Marshaling.ConvertStringToNative(scriptFile);
            northstar_icall_Internal_CodeCompletionRequest((int)kind, scriptFileIn, out northstar_packed_string_array res);
            using (res)
                return Marshaling.ConvertNativePackedStringArrayToSystemArray(res);
        }

        #region Internal

        private static bool initialized = false;

        // ReSharper disable once ParameterOnlyUsedForPreconditionCheck.Global
        internal static unsafe void Initialize(IntPtr unmanagedCallbacks, int unmanagedCallbacksSize)
        {
            if (initialized)
                throw new InvalidOperationException("Already initialized.");
            initialized = true;

            if (unmanagedCallbacksSize != sizeof(InternalUnmanagedCallbacks))
                throw new ArgumentException("Unmanaged callbacks size mismatch.", nameof(unmanagedCallbacksSize));

            _unmanagedCallbacks = Unsafe.AsRef<InternalUnmanagedCallbacks>((void*)unmanagedCallbacks);
        }

        private partial struct InternalUnmanagedCallbacks
        {
        }

        /*
         * IMPORTANT:
         * The order of the methods defined in NativeFuncs must match the order
         * in the array defined at the bottom of 'editor/editor_internal_calls.cpp'.
         */

        public static partial void northstar_icall_NorthstarSharpDirs_ResMetadataDir(out northstar_string r_dest);

        public static partial void northstar_icall_NorthstarSharpDirs_MonoUserDir(out northstar_string r_dest);

        public static partial void northstar_icall_NorthstarSharpDirs_BuildLogsDirs(out northstar_string r_dest);

        public static partial void northstar_icall_NorthstarSharpDirs_DataEditorToolsDir(out northstar_string r_dest);

        public static partial void northstar_icall_NorthstarSharpDirs_CSharpProjectName(out northstar_string r_dest);

        public static partial void northstar_icall_EditorProgress_Create(in northstar_string task, in northstar_string label,
            int amount, bool canCancel);

        public static partial void northstar_icall_EditorProgress_Dispose(in northstar_string task);

        public static partial bool northstar_icall_EditorProgress_Step(in northstar_string task, in northstar_string state,
            int step,
            bool forceRefresh);

        public static partial void northstar_icall_EditorTranslationParser_AddParser(IntPtr translationParserPlugin);

        private static partial void northstar_icall_Internal_FullExportTemplatesDir(out northstar_string dest);

        private static partial bool northstar_icall_Internal_IsMacOSAppBundleInstalled(in northstar_string bundleId);

        private static partial bool northstar_icall_Internal_LipOCreateFile(in northstar_string outputPath, in northstar_packed_string_array files);

        private static partial bool northstar_icall_Internal_NorthstarIs32Bits();

        private static partial bool northstar_icall_Internal_NorthstarIsRealTDouble();

        private static partial void northstar_icall_Internal_NorthstarMainIteration();

        private static partial bool northstar_icall_Internal_IsAssembliesReloadingNeeded();

        private static partial void northstar_icall_Internal_ReloadAssemblies();

        private static partial void northstar_icall_Internal_EditorDebuggerNodeReloadScripts();

        private static partial bool northstar_icall_Internal_ScriptEditorEdit(IntPtr resource, int line, int col,
            bool grabFocus);

        private static partial void northstar_icall_Internal_EditorNodeShowScriptScreen();

        private static partial void northstar_icall_Internal_EditorRunPlay();

        private static partial void northstar_icall_Internal_EditorRunStop();

        private static partial void northstar_icall_Internal_EditorPlugin_AddControlToEditorRunBar(IntPtr p_control);

        private static partial void northstar_icall_Internal_ScriptEditorDebugger_ReloadScripts();

        private static partial void northstar_icall_Internal_CodeCompletionRequest(int kind, in northstar_string scriptFile,
            out northstar_packed_string_array res);

        public static partial float northstar_icall_Globals_EditorScale();

        public static partial void northstar_icall_Globals_GlobalDef(in northstar_string setting, in northstar_variant defaultValue,
            bool restartIfChanged, out northstar_variant result);

        public static partial void northstar_icall_Globals_EditorDef(in northstar_string setting, in northstar_variant defaultValue,
            bool restartIfChanged, out northstar_variant result);

        public static partial void
            northstar_icall_Globals_EditorDefShortcut(in northstar_string setting, in northstar_string name, Key keycode, northstar_bool physical, out northstar_variant result);

        public static partial void
            northstar_icall_Globals_EditorGetShortcut(in northstar_string setting, out northstar_variant result);

        public static partial void
            northstar_icall_Globals_EditorShortcutOverride(in northstar_string setting, in northstar_string feature, Key keycode, northstar_bool physical);

        public static partial void northstar_icall_Globals_TTR(in northstar_string text, out northstar_string dest);

        public static partial void northstar_icall_Utils_OS_GetPlatformName(out northstar_string dest);

        public static partial bool northstar_icall_Utils_OS_UnixFileHasExecutableAccess(in northstar_string filePath);

        #endregion
    }
}

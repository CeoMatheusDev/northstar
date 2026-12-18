using Northstar;
using Northstar.NativeInterop;
using System.Diagnostics.CodeAnalysis;
using System.Runtime.CompilerServices;

namespace NorthstarTools.Internals
{
    public static class Globals
    {
        public static float EditorScale => Internal.northstar_icall_Globals_EditorScale();

        // ReSharper disable once UnusedMethodReturnValue.Global
        public static Variant GlobalDef(string setting, Variant defaultValue, bool restartIfChanged = false)
        {
            using northstar_string settingIn = Marshaling.ConvertStringToNative(setting);
            using northstar_variant defaultValueIn = defaultValue.CopyNativeVariant();
            Internal.northstar_icall_Globals_GlobalDef(settingIn, defaultValueIn, restartIfChanged,
                out northstar_variant result);
            return Variant.CreateTakingOwnershipOfDisposableValue(result);
        }

        // ReSharper disable once UnusedMethodReturnValue.Global
        public static Variant EditorDef(string setting, Variant defaultValue, bool restartIfChanged = false)
        {
            using northstar_string settingIn = Marshaling.ConvertStringToNative(setting);
            using northstar_variant defaultValueIn = defaultValue.CopyNativeVariant();
            Internal.northstar_icall_Globals_EditorDef(settingIn, defaultValueIn, restartIfChanged,
                out northstar_variant result);
            return Variant.CreateTakingOwnershipOfDisposableValue(result);
        }

        public static Shortcut EditorDefShortcut(string setting, string name, Key keycode = Key.None, bool physical = false)
        {
            using northstar_string settingIn = Marshaling.ConvertStringToNative(setting);
            using northstar_string nameIn = Marshaling.ConvertStringToNative(name);
            Internal.northstar_icall_Globals_EditorDefShortcut(settingIn, nameIn, keycode, physical.ToNorthstarBool(), out northstar_variant result);
            return (Shortcut)Variant.CreateTakingOwnershipOfDisposableValue(result);
        }

        public static Shortcut EditorGetShortcut(string setting)
        {
            using northstar_string settingIn = Marshaling.ConvertStringToNative(setting);
            Internal.northstar_icall_Globals_EditorGetShortcut(settingIn, out northstar_variant result);
            return (Shortcut)Variant.CreateTakingOwnershipOfDisposableValue(result);
        }

        public static void EditorShortcutOverride(string setting, string feature, Key keycode = Key.None, bool physical = false)
        {
            using northstar_string settingIn = Marshaling.ConvertStringToNative(setting);
            using northstar_string featureIn = Marshaling.ConvertStringToNative(feature);
            Internal.northstar_icall_Globals_EditorShortcutOverride(settingIn, featureIn, keycode, physical.ToNorthstarBool());
        }

        [SuppressMessage("ReSharper", "InconsistentNaming")]
        public static string TTR(this string text)
        {
            using northstar_string textIn = Marshaling.ConvertStringToNative(text);
            Internal.northstar_icall_Globals_TTR(textIn, out northstar_string dest);
            using (dest)
                return Marshaling.ConvertStringToManaged(dest);
        }
    }
}

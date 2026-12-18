# Protect Northstar Engine Core
-keep class com.northstar.** { *; }
-keep class org.northstarengine.** { *; }
-keep class ** extends org.northstarengine.northstar.plugin.NorthstarPlugin { *; }

# Protect methods exposed to Northstar via @UsedByNorthstar
-keepattributes *Annotation*
-keepclassmembers class * {
    @org.northstarengine.northstar.plugin.UsedByNorthstar *;
}

# Protect JNI bindings
-keepclasseswithmembernames class * {
    native <methods>;
}
-keep public class * extends android.app.Activity
-keep public class * extends android.app.Application
-keep public class * extends android.app.Service

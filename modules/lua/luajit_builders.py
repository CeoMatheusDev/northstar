"""Build helpers for the Lua module."""

import os
import shutil
import subprocess


def build_luajit(target, source, env):
    source_dir = env.Dir("#thirdparty/LuaJIT").abspath
    output_path = target[0].abspath
    build_dir = os.path.dirname(output_path)
    luajit_dir = os.path.join(build_dir, "luajit-src")
    os.makedirs(build_dir, exist_ok=True)
    shutil.copytree(source_dir, luajit_dir, dirs_exist_ok=True, ignore=shutil.ignore_patterns(".git"))

    build_env = os.environ.copy()
    build_env.update(env["ENV"])
    if env["platform"] == "windows" and env.msvc:
        command = [build_env.get("COMSPEC", "cmd.exe"), "/c", "msvcbuild.bat", "static"]
        build_output = os.path.join(luajit_dir, "src", "lua51.lib")
    else:
        command = [env.get("MAKE", "make"), "BUILDMODE=static", f"CC={env.subst('$CC')}"]
        build_output = os.path.join(luajit_dir, "src", "libluajit.a")

    subprocess.run(command, cwd=os.path.join(luajit_dir, "src"), env=build_env, check=True)
    if not os.path.isfile(build_output):
        raise FileNotFoundError(f"LuaJIT build did not produce the expected library: {build_output}")
    shutil.copy2(build_output, output_path)

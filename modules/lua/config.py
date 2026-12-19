def can_build(env, platform):
    if platform == "linuxbsd":
        return env["arch"] in ["x86_32", "x86_64", "arm32", "arm64"]
    if platform == "macos":
        return env["arch"] in ["x86_64", "arm64"]
    if platform == "windows":
        return env["arch"] in ["x86_32", "x86_64", "arm64"]
    return False


def configure(env):
    pass

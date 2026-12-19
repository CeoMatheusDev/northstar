# LuaJIT scripting

The Lua module embeds LuaJIT and registers `.lua` files as engine scripts. Lua
scripts can be created from the editor's script dialog, attached to Nodes or
other Objects, edited with Lua syntax highlighting, and checked for syntax
errors. The editor offers basic completion for Lua keywords, built-ins,
functions in the current file, and reflected members of `self`. LuaJIT is
preselected when creating scripts and plugin scripts; GDScript remains
available as an alternative.

```lua
function _ready()
    self.name = "Lua node"
    self:get_node("Label"):set("text", "Hello from LuaJIT")
end

function _process(delta)
end
```

`self` is the Object running the script. Its reflected properties can be read or
assigned as fields, and its methods can be called with Lua's `:` syntax. The
`Vector2`, `Vector3`, and `Color` constructors are available for reflected
properties and method arguments.

Lua functions can be passed where the engine expects a `Callable`, including
signal connections:

```lua
function _ready()
    self:connect("tree_entered", _on_tree_entered)
end

function _on_tree_entered()
    print("Entered the tree")
end
```

Lua tables passed to engine methods are converted to `Array` when they contain
a dense sequence starting at index 1, and to `Dictionary` otherwise. Engine
`Array` and `Dictionary` values convert back to Lua tables. Empty Lua tables
convert to empty `Array` values. Lua `nil` cannot represent stored array or
dictionary values; attempts to convert those entries are reported.

LuaJIT's `io`, `os`, `package`, `debug`, and `jit` libraries, along with
`require`, `dofile`, and `loadfile`, are not exposed to scripts. Debugging, code
completion/LSP, script export, and mobile or Web targets are not implemented
yet. Supported builds are x86, x86-64, ARM32, and ARM64 on Linux/BSD; x86-64 and
ARM64 on macOS; and x86, x86-64, and ARM64 on Windows.

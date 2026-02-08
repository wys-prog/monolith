local lfs = require("lfs")

local FORCE = false
local CLEAN = false
local RUN   = false

for _, a in ipairs(arg) do
  if a == "-force" then FORCE = true end
  if a == "-clean" then CLEAN = true end
  if a == "-run"   then RUN   = true end
end

local colors = {
  reset  = "\27[0m",
  red    = "\27[31m",
  green  = "\27[32m",
  yellow = "\27[33m",
  blue   = "\27[34m",
}

local function cprint(color, ...)
  io.write(colors[color] or "")
  io.write(...)
  io.write(colors.reset .. "\n")
end

local sep = package.config:sub(1,1)

local function join(...)
  return table.concat({...}, sep):gsub(sep .. "+", sep)
end

local function parent_path(path)
  return path:match("(.+)" .. sep .. "[^" .. sep .. "]+$") or "."
end

local function mkdir_p(path)
  if not path or path == "" then return end

  local current = ""
  for part in path:gmatch("[^" .. sep .. "]+") do
    current = current == "" and part or (current .. sep .. part)
    if not lfs.attributes(current) then
      local ok, err = lfs.mkdir(current)
      if not ok then
        error("mkdir failed: " .. current .. " (" .. tostring(err) .. ")")
      end
    end
  end
end

local function rm_rf(path)
  local attr = lfs.attributes(path)
  if not attr then return end

  if attr.mode == "directory" then
    for entry in lfs.dir(path) do
      if entry ~= "." and entry ~= ".." then
        rm_rf(join(path, entry))
      end
    end

    local ok, err = lfs.rmdir(path)
    if not ok then
      error("rmdir failed: " .. path .. " (" .. tostring(err) .. ")")
    else
      print('removed ', path)
    end
  else
    local ok, err = os.remove(path)
    if not ok then
      error("remove failed: " .. path .. " (" .. tostring(err) .. ")")
    end
    print('removed ', path)
  end
end

local function file_exists(path)
  return lfs.attributes(path, "mode") == "file"
end

local function mtime(path)
  local attr = lfs.attributes(path)
  return attr and attr.modification or 0
end

local function collect_files(dir, pattern, out)
  out = out or {}
  for entry in lfs.dir(dir) do
    if entry ~= "." and entry ~= ".." and entry ~= "build" then
      local path = join(dir, entry)
      local attr = lfs.attributes(path)
      if attr then
        if attr.mode == "directory" then
          collect_files(path, pattern, out)
        elseif attr.mode == "file" and entry:match(pattern) then
          out[#out + 1] = path
        end
      end
    end
  end
  return out
end

local config = {
  compiler = {
    c   = "gcc",
    cpp = "g++",
  },

  flags = {
    c   = "-Wall -Wextra -std=c17",
    cpp = "-Wall -Wextra -std=c++23",
  },

  includes = {
    '-I/opt/homebrew/include/',
    '-I./inc/lua/',
    '-I./inc/',
    '-I./'
  },

  libs = {
    '-L/opt/homebrew/lib/ -lSDL3 -lcurl',
  },

  output = "bin/monolith",
}

local function join_flags(list)
  return table.concat(list or {}, " ")
end

-- =======================================================
-- CLEAN
-- =======================================================
if CLEAN then
  cprint("yellow", "Cleaning build directory...")
  rm_rf("build")
  return
end

mkdir_p("build")

-- =======================================================
-- COMPILE
-- =======================================================
local function compile(file, lang)
  local compiler = config.compiler[lang]
  local flags    = config.flags[lang] .. " " .. join_flags(config.includes)

  local out     = join("build", file)
  local obj     = out:gsub("%." .. lang .. "$", ".o")
  mkdir_p(parent_path(obj))

  if not FORCE and file_exists(obj) and mtime(obj) >= mtime(file) then
    cprint("yellow", "Skipping (up-to-date): ", obj)
    return obj
  end

  local cmd = compiler .. ' -c -o "' .. obj .. '" "' .. file .. '" ' .. flags
  cprint("blue", "Compiling ", file)
  if not os.execute(cmd) then
    cprint("red", "Compile failed")
    os.exit(1)
  end

  return obj
end

-- =======================================================
-- LINK
-- =======================================================
local function link(objects)
  mkdir_p(parent_path(config.output))
  local cmd = table.concat({
    "g++",
    "-o", '"' .. config.output .. '"',
    table.concat(objects, " "),
    join_flags(config.libs)
  }, " ")
  cprint("green", "Linking ", config.output)
  if not os.execute(cmd) then
    cprint("red", "Link failed")
    os.exit(1)
  end
end

-- =======================================================
-- BUILD
-- =======================================================
local c_files   = collect_files(".", "%.c$")
local cpp_files = collect_files(".", "%.cpp$")

local objects = {}
for _, f in ipairs(c_files) do objects[#objects+1] = compile(f, "c") end
for _, f in ipairs(cpp_files) do objects[#objects+1] = compile(f, "cpp") end

link(objects)

if RUN then
  cprint("green", "Running ", config.output)
  os.execute('"' .. config.output .. '"')
end

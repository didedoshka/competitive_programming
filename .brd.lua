M = {}
for task_i = 1, 8 do
    local task = string.char(string.byte('a') + task_i - 1)
    M[task] = {
        -- dir = "build_relwithdebinfo",
        dir = "build",
        -- dir = "build_release",
        build = "cmake --build . --target " .. task,
        run = "./" .. task .. " < ../input.txt",
        debug = {
            configuration = "cpp",
            executable = task
        }
    }
end


M["debug"] = {
    build = "python3 main.py < input.txt",
    run = "./build/d < input.txt",
}

return M

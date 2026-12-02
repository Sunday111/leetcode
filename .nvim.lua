vim.lsp.config('clangd', {
    flags = { allow_incremental_sync = false },
})

vim.api.nvim_create_autocmd('LspAttach', {
    group = vim.api.nvim_create_augroup('my.lsp', {}),
    callback = function(args)
        local client = assert(vim.lsp.get_client_by_id(args.data.client_id))
        -- Auto-format ("lint") on save.
        -- Usually not needed if server supports "textDocument/willSaveWaitUntil".
        if not client:supports_method('textDocument/willSaveWaitUntil')
            and client:supports_method('textDocument/formatting') then
            vim.api.nvim_create_autocmd('BufWritePre', {
                group = vim.api.nvim_create_augroup('my.lsp', { clear = false }),
                buffer = args.buf,
                callback = function()
                    vim.lsp.buf.format({ bufnr = args.buf, id = client.id, timeout_ms = 1000 })
                end,
            })
        end
    end,
})


-- Workspace root (directory containing this project config)
local exrc_path = debug.getinfo(1, "S").source:sub(2)
local root = vim.fs.dirname(vim.fs.normalize(vim.fn.fnamemodify(exrc_path, ":p")))

-- Absolute path to script
local automation_script_path = root .. "/" .. "scripts/automation.py"

local function automation_cmd(...)
    local cmd = { "uv", "run", "--project", root, automation_script_path }
    vim.list_extend(cmd, { ... })
    return cmd
end

local function embed_includes(opts, ...)
    local verbose = false

    for _, arg in ipairs(opts.fargs) do
        if arg == "--verbose" or arg == "-v" then
            verbose = true
        end
    end

    -- Save current buffer
    vim.cmd("write")

    -- Absolute path to current file
    local file_path = vim.fn.expand("%:p")
    if file_path == "" then
        vim.notify("No file is currently open", vim.log.levels.ERROR)
        return
    end

    if vim.fn.executable("clang-format") == 0 then
        vim.notify("EmbedIncludes: clang-format not found", vim.log.levels.ERROR)
        return
    end

    local command = automation_cmd('embed_includes', file_path)
    vim.list_extend(command, { ... })
    vim.system(command, { text = true },
        vim.schedule_wrap(function(embedded)
            if embedded.code ~= 0 then
                vim.notify("EmbedIncludes failed\n" .. embedded.stderr, vim.log.levels.ERROR)
                return
            end
            if verbose and embedded.stderr ~= "" then
                vim.notify(embedded.stderr)
            end

            vim.system({ "clang-format", "--style=file", "--assume-filename=" .. file_path },
                { text = true, stdin = embedded.stdout },
                vim.schedule_wrap(function(formatted)
                    if formatted.code ~= 0 then
                        vim.notify("EmbedIncludes: clang-format failed\n" .. formatted.stderr, vim.log.levels.ERROR)
                        return
                    end

                    local lines = vim.split(formatted.stdout, "\n", { plain = true })
                    if lines[#lines] == "" then table.remove(lines) end
                    vim.fn.setreg('"', lines, 'l')
                    local clipboard = vim.o.clipboard or ""
                    if clipboard:match("unnamedplus") then
                        vim.fn.setreg("+", lines, 'l')
                    end
                end))
        end))
end

local embed_options = {
    nargs = "*",
    complete = function()
        return { "--verbose", "-v" }
    end,
}
vim.api.nvim_create_user_command("EmbedIncludes", function(opts)
    embed_includes(opts)
end, embed_options)
vim.api.nvim_create_user_command("EmbedIncludesPreprocess", function(opts)
    embed_includes(opts, '--preprocess')
end, embed_options)
vim.api.nvim_create_user_command("EmbedIncludesPreprocessNoStd", function(opts)
    embed_includes(opts, '--preprocess', '--no-std')
end, embed_options)


local function normalize_name(name)
    name = string.lower(name)
    name = name:gsub("[^0-9a-zA-Z%s]", "")
    name = name:gsub("%s+", "_")
    return name
end


vim.api.nvim_create_user_command("CreateSolution", function(opts)
    -- Normalize project name
    local name = normalize_name(table.concat(opts.fargs, " "))

    -- Path to created header
    local header_path = root .. "/code/" .. name .. "/" .. name .. ".hpp"

    -- The command
    local cmd = automation_cmd('create', '--name', name)

    -- Execute
    vim.fn.jobstart(cmd, {
        stdout_buffered = true,
        stderr_buffered = true,

        on_stdout = function(_, data)
            if data and #data > 0 then
                vim.notify(table.concat(data, "\n"))
            end
        end,

        on_stderr = function(_, data)
            if data and #data > 0 then
                vim.notify(table.concat(data, "\n"), vim.log.levels.ERROR)
            end
        end,

        on_exit = function(_, code)
            if code == 0 then
                -- Open the created file on the main thread
                vim.schedule(function()
                    vim.cmd("edit " .. vim.fn.fnameescape(header_path))
                end)
            else
                vim.notify("CreateSolution failed", vim.log.levels.ERROR)
            end
        end,
    })
end, {
    nargs = 1
})

vim.api.nvim_create_user_command("CreateSolution2", function(opts)
    local raw_name = table.concat(opts.fargs, " ")
    local cmd = automation_cmd('create2', '--name', raw_name)

    local stdout_lines = {}

    vim.fn.jobstart(cmd, {
        stdout_buffered = true,
        stderr_buffered = true,

        on_stdout = function(_, data)
            if not data then return end
            for _, line in ipairs(data) do
                if line ~= "" then table.insert(stdout_lines, line) end
            end
        end,

        on_stderr = function(_, data)
            if data and #data > 0 then
                vim.notify(table.concat(data, "\n"), vim.log.levels.ERROR)
            end
        end,

        on_exit = function(_, code)
            if code ~= 0 then
                vim.notify("CreateSolution2 failed", vim.log.levels.ERROR)
                return
            end

            local project_dir = nil
            if #stdout_lines > 0 then
                project_dir = stdout_lines[#stdout_lines]:match("^%s*(.-)%s*$")
            end

            if not project_dir or project_dir == "" then
                vim.notify("CreateSolution2: no project directory printed by script", vim.log.levels.ERROR)
                return
            end

            local meta_file = project_dir .. "/project.json"
            if vim.fn.filereadable(meta_file) == 0 then
                vim.notify("CreateSolution2: project.json not found: " .. meta_file, vim.log.levels.ERROR)
                return
            end

            local lines = vim.fn.readfile(meta_file)
            local ok, obj = pcall(vim.fn.json_decode, table.concat(lines, "\n"))
            if not ok or not obj or not obj["path_to_solution_header"] then
                vim.notify("CreateSolution2: invalid project.json", vim.log.levels.ERROR)
                return
            end

            local file_to_open = obj["path_to_solution_header"]

            vim.schedule(function()
                -- Construct absolute path from project_dir + relative path
                local abs_path = project_dir .. "/" .. file_to_open
                vim.cmd("edit " .. vim.fn.fnameescape(abs_path))
             end)
        end,
    })
end, {
    nargs = 1
})

vim.api.nvim_create_user_command("CreateLeetcodeSolution", function(opts)
    local raw_name = table.concat(opts.fargs, " ")
    local cmd = automation_cmd('create_leetcode', '--name', raw_name)

    local stdout_lines = {}

    vim.fn.jobstart(cmd, {
        stdout_buffered = true,
        stderr_buffered = true,

        on_stdout = function(_, data)
            if not data then return end
            for _, line in ipairs(data) do
                if line ~= "" then table.insert(stdout_lines, line) end
            end
        end,

        on_stderr = function(_, data)
            if data and #data > 0 then
                vim.notify(table.concat(data, "\n"), vim.log.levels.ERROR)
            end
        end,

        on_exit = function(_, code)
            if code ~= 0 then
                vim.notify("CreateLeetcodeSolution failed", vim.log.levels.ERROR)
                return
            end

            local project_dir = nil
            if #stdout_lines > 0 then
                project_dir = stdout_lines[#stdout_lines]:match("^%s*(.-)%s*$")
            end

            if not project_dir or project_dir == "" then
                vim.notify("CreateLeetcodeSolution: no project directory printed by script", vim.log.levels.ERROR)
                return
            end

            -- raw_name is now expected to be just a number
            local problem_number = raw_name:match("^%s*(%d+)")
            if not problem_number then
                vim.notify("CreateLeetcodeSolution: invalid problem number: " .. raw_name, vim.log.levels.ERROR)
                return
            end

            local meta_file = project_dir .. "/" .. problem_number .. ".json"
            if vim.fn.filereadable(meta_file) == 0 then
                vim.notify("CreateLeetcodeSolution: " .. problem_number .. ".json not found: " .. meta_file, vim.log.levels.ERROR)
                return
            end

            local lines = vim.fn.readfile(meta_file)
            local ok, obj = pcall(vim.fn.json_decode, table.concat(lines, "\n"))
            if not ok or not obj or not obj["path_to_solution_header"] then
                vim.notify("CreateLeetcodeSolution: invalid " .. problem_number .. ".json", vim.log.levels.ERROR)
                return
            end

            local file_to_open = obj["path_to_solution_header"]

            vim.schedule(function()
                -- Construct absolute path from project_dir + relative path
                local abs_path = project_dir .. "/" .. file_to_open
                vim.cmd("edit " .. vim.fn.fnameescape(abs_path))
             end)
        end,
    })
end, {
    nargs = 1
})

vim.api.nvim_create_user_command("CreateGenericSolution", function(opts)
    local cmd = automation_cmd("create_generic", "--name", opts.args)
    vim.system(cmd, { text = true }, vim.schedule_wrap(function(result)
        if result.code ~= 0 then
            vim.notify(vim.trim(result.stderr), vim.log.levels.ERROR)
            return
        end
        vim.cmd.edit(vim.fn.fnameescape(vim.trim(result.stdout)))
    end))
end, { nargs = 1, desc = "Create and open a bare C++ solution" })

vim.api.nvim_create_user_command("RemoveCR", function()
    local buf = vim.api.nvim_get_current_buf()

    -- Get all lines
    local lines = vim.api.nvim_buf_get_lines(buf, 0, -1, false)

    -- Remove carriage returns
    for i, line in ipairs(lines) do
        lines[i] = line:gsub("\r", "")
    end

    -- Set lines back
    vim.api.nvim_buf_set_lines(buf, 0, -1, false, lines)
end, {})

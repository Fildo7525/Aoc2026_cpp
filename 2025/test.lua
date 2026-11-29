local current_bufnr = vim.api.nvim_get_current_buf()
local clients = vim.lsp.get_clients({bufnr=current_bufnr})
local ignore_servers = { "null-ls" }

if #clients == 0 then
	vim.notify("No cland server found for file " ..  vim.api.nvim_buf_get_name(current_bufnr))
	return
end

local to_reload = {
	cwd = vim.fn.getcwd(),
	buffers = { current_bufnr }
}

if #clients > 1 then
	vim.notify("Buffer " ..  vim.api.nvim_buf_get_name(current_bufnr) .. " has multiple cland servers")

	for _, client in ipairs(clients) do
		if not vim.tbl_contains(ignore_servers, client.name) then
			vim.notify(vim.api.nvim_buf_get_name(current_bufnr) .. " was found in server " .. client.name .. " => DETACHING")
			vim.lsp.buf_detach_client(current_bufnr, client.id)
		end
	end
end

local client = clients[1]

vim.print("Attached buffers: ", client.attached_buffers)

for bufnr, _ --[[filetype]] in pairs(client.attached_buffers) do
	vim.print("Buffer: " .. bufnr .. " is file: " .. vim.api.nvim_buf_get_name(bufnr))
	vim.print("WD: " .. vim.fn.getcwd(-1, -1, bufnr))

	if bufnr == current_bufnr then
		goto continue
	end

	if vim.fn.getcwd(-1, -1, bufnr) ~= to_reload.cwd then
		goto continue
	end

	table.insert(to_reload.buffers, bufnr)
	vim.lsp.buf_detach_client(bufnr, client.id)

	::continue::
end

if vim.tbl_isempty(client.attached_buffers) then
	vim.notify("Client " .. client.name .. " will have all the buffers dtached, stopping")
	client:stop(true)
end

vim.print(to_reload)

local clangConfig = vim.lsp.config.clangd
if not clangConfig then
	vim.notify("No cland server config found")
	return
end

clangConfig = vim.deepcopy(clangConfig)

clangConfig.init_options = {compilationDatabasePath = to_reload.cwd .. "/build"}
clangConfig.root_dir = vim.fs.root(current_bufnr, {{ 'build' },'.git'})
vim.print("Root dir: " .. clangConfig.root_dir)


local result, _ = string.gsub(to_reload.cwd, "%/", "")
local new_name = "clangd_" .. result
vim.print("New name of lsp: " .. new_name)
clangConfig.name = new_name
vim.lsp.config(new_name, clangConfig)

local client_id = vim.lsp.start(vim.lsp.config[new_name])
if not client_id then
	vim.notify("Count not start lsp client with name " .. new_name)
	return
end

for _, bufnr in ipairs(to_reload.buffers) do
	vim.notify("Attaching buffer " ..  vim.api.nvim_buf_get_name(bufnr))
	vim.lsp.buf_attach_client(bufnr, client_id)
end


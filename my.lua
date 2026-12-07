local grid_size = 120
local cell_size = 0.7
local height_scale = 0.3
local movement_speed = 8
local offset = 0

local function get_height(x, z)
local a = math.sin(x * 0.11 + z * 0.08)
local b = math.cos(x * 0.09 - z * 0.13)
local c = math.sin(x * 0.18 + z * 0.12)
local d = math.cos(x * 0.07 - z * 0.19)

local ridge_1 = (1 - math.abs(a)) * 4.2
local ridge_2 = (1 - math.abs(b)) * 3.4
local peaks = math.max(0, c * d) * 5.0
local roughness = (1 - math.abs(math.sin(x * 0.27 - z * 0.21))) * 1.35

return (ridge_1 + ridge_2 + peaks + roughness) * height_scale
end

local function get_position(x, z)
local px = (x - grid_size * 0.5) * cell_size
local pz = 10 - (z - 1) * cell_size

return px, get_height(px, pz - offset), pz
end

camera.set_position(0, 12.5, 12)
camera.set_target(0, 2, -25)
camera.set_fov(45)

function update(dt)
offset = offset + movement_speed * dt
end

function draw()
for x = 1, grid_size do
for z = 1, grid_size do
local px, py, pz = get_position(x, z)

if x < grid_size then
local nx, ny, nz = get_position(x + 1, z)
graphics.draw_line(px, py, pz, nx, ny, nz)
end

if z < grid_size then
local nx, ny, nz = get_position(x, z + 1)
graphics.draw_line(px, py, pz, nx, ny, nz)
end

if x < grid_size and z < grid_size then
local nx, ny, nz = get_position(x + 1, z + 1)
graphics.draw_line(px, py, pz, nx, ny, nz)
end
end
end
end
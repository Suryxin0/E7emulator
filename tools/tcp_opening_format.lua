-- TShark postdissector for the E7 TCP opening observation. Export a label only.
local opening = Proto("e7opening", "TCP opening format")
local format = ProtoField.string("e7opening.format", "Opening format")
opening.fields = {format}
local payload = Field.new("tcp.payload")
local sequence = Field.new("tcp.seq")

function opening.dissector(_, _, tree)
    local seq = sequence()
    local data = payload()
    if not seq or seq.value ~= 1 or not data then return end
    local bytes = data.range
    local size = bytes:len()
    local label = "unrecognized"
    if size >= 6 and bytes(0, 1):uint() == 22 and bytes(1, 1):uint() == 3
            and bytes(2, 1):uint() <= 3 and bytes(3, 2):uint() >= 4 then
        local kind = bytes(5, 1):uint()
        if kind == 1 then label = "TLS ClientHello prefix" end
        if kind == 2 then label = "TLS ServerHello prefix" end
    elseif size >= 5 and bytes(0, 5):string() == "HTTP/" then
        label = "HTTP response prefix"
    else
        for _, method in ipairs({"GET", "POST", "HEAD", "PUT", "DELETE", "OPTIONS", "PATCH", "CONNECT", "TRACE"}) do
            if size > #method and bytes(0, #method + 1):string() == method .. " " then
                label = "HTTP " .. method .. " prefix"
                break
            end
        end
    end
    tree:add(opening):add(format, label)
end

register_postdissector(opening)

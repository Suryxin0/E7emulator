-- Test doubles for the surrounding engine. The functions under test are loaded from pinned source files.
local function noop() end
UNIT = {maxInstId = 1, maxUid = 1}
var_0_0 = UNIT
UNIT.bindFunctions = function(obj) setmetatable(obj, {__index = UNIT}) end
UNIT.bindGameDB = function(obj, code)
    local hero = assert(catalog.heroes[code])
    obj.db = {code = code, grade = hero.base_grade, type = hero.type, skills = hero.skills}
    return true
end
UNIT.clearTurnVars = noop
UNIT.updateZodiacSkills = noop
UNIT.applyNpcSkillLevel = noop
UNIT.reset = noop
UNIT.setBlockUpdateEating = noop
Log = {d = noop}
SkillBundle = function() return {load = noop} end
UnitSkillSequencer = {get = noop}
StateList = {create = noop}
SkillEffectFilterManager = {addUnit = noop}
to_n = function(value) return tonumber(value) or 0 end
DB = function(name, key, tier)
    assert(name == "exp")
    -- The exported array begins with level 1 at Lua index 1; source row N advances to level N+1.
    return catalog.minimum_exp[tier:match("^tier(%d+)$")][tonumber(key) + 1]
end

local settings = {}
SAVE = {
    get = function(self, key) return settings[key] end,
    set = function(self, key, value) settings[key] = value end
}
Account = {onAddUnit = noop}
function seedSummary(id, level)
    settings["game.unit." .. id .. ".lv"] = level
end

local listed
local window = {setLocalZOrder = noop, getPositionX = function() return 0 end, setPositionX = noop}
HeroBelt = {createInstance = function()
    return {
        setEventHandler = noop,
        getWindow = function() return window end,
        resetData = function(self, units) listed = units end
    }
end}
SceneManager = {getCurrentSceneName = function() return "unit_ui" end}
UnitMain = {vars = {base_wnd = {addChild = noop}}}
function ingest(rows)
    Account:addUnitsByUnitInfos(rows, true)
end
function openList()
    UnitMain:createUnitList()
end
function applyUpdate(row)
    assert(Account:updateUnitByInfo(row))
end
function listReading(id)
    for _, unit in ipairs(listed) do
        if unit:getUID() == id then
            return unit:getLv(), unit:getMaxLevel(), settings["game.unit." .. id .. ".lv"], rawequal(unit, Account:getUnit(id))
        end
    end
    error("Instance missing from list")
end

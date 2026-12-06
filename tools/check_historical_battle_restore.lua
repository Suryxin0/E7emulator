-- Local substitutes for engine-owned objects used by the published restore functions.
Battle, BattleLogic, Account = {}, {}, {}
var_0_3 = BattleLogic
FRIEND = 1
__G__TRACKBACK__ = tostring

function probe(saved)
    local started, team, map = saved.started_data, saved.team, saved.map
    local byId = {}
    for _, member in ipairs(team.units) do byId[member.unit.id] = member.unit end
    local selected
    SAVE = {get = function(_, key)
        assert(key == "game.restore_battle_data")
        return saved
    end}
    Account.selectTeam = function(_, index) selected = index end
    BattleLogic.makeLogic = function(_, inMap, inTeam, options)
        assert(inMap == map and inTeam == team and options.started_data == started)
        assert(options.restore_data == saved and saved.started_data == nil)
        local side = {setRes = function(self, key, value) self[key] = value end}
        local logic = setmetatable({
            friends = {}, allocated_unit_tbl = {}, teams = {[FRIEND] = side}, battle_info = {}
        }, {__index = BattleLogic})
        for key in pairs(saved.battle_info) do logic.battle_info[key] = {} end
        for i, slot in ipairs(saved.team_info.layout) do
            local unit = {
                inst = {id = slot.id, exp = byId[slot.id].exp, hp = -1}, states = {},
                getSPName = function() return "resource" end,
                setPos = function(self, pos) self.inst.pos = pos end,
                getHP = function(self) return self.inst.hp end,
                calc = function(self) self.recalculated = true end
            }
            unit.states.restorePureData = function(self, state) self.received = state end
            logic.allocated_unit_tbl[slot.id] = unit
            -- Start in reverse order so matching units by instance ID is observable.
            logic.friends[#saved.team_info.layout - i + 1] = unit
        end
        logic:loadRestoreData(options.restore_data)
        return logic
    end
    assert(Battle:isSupportSaveFormat(saved))
    assert(not Battle:isSupportSaveFormat({fmtver = "other"}))
    local logic = assert(get_restore_battle(), "historical restore did not return a battle")
    assert(selected == saved.team_index)
    local experience = {}
    for i, slot in ipairs(saved.team_info.layout) do
        local unit = logic.friends[i]
        local state = assert(saved.team_info.units[tostring(slot.id)])
        assert(unit.inst.id == slot.id and unit.inst.pos == slot.pos)
        assert(unit.inst.exp == state.exp and unit.inst.hp == state.hp)
        assert(unit.inst.resource == state.sp and unit.inst.skill_cool == state.skill_cool)
        assert(unit.states.received == state.states and unit.recalculated)
        experience[slot.id] = unit.inst.exp
    end
    for _, key in ipairs({"turn", "soul_piece", "morale"}) do
        assert(logic.teams[FRIEND][key] == saved.team_info[key])
    end
    assert(logic.battle_info.road_info.road_id == saved.battle_info.road_info.road_id)
    return experience
end

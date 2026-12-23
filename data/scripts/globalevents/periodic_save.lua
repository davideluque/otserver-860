-- Saves online players, houses and the world every few minutes, so a crash or a
-- power cut loses minutes of play instead of everything since the last login.
local SAVE_INTERVAL = 5 * 60 * 1000

local periodicSave = GlobalEvent("PeriodicSave")

function periodicSave.onThink(interval)
	saveServer("periodic")
	return true
end

periodicSave:interval(SAVE_INTERVAL)
periodicSave:register()

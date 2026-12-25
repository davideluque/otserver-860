local antiAdvertising = {}

-- Endings of internet addresses: blocked only as part of an address ("server.com"),
-- so "come", "welcome", "bring" and "planeta" can be said
antiAdvertising.addressEndings = { "com", "br", "org", "net", "online" }

-- Names of other servers and address services: blocked only as whole words.
-- Everyday words (online, fast, karma, holiday...) do not belong here.
antiAdvertising.blockedWords = {
    "ddns", "sytes", "killermamonas", "normandierpg", "ilusion pex", "pysco",
    "aurera", "rubinot", "kaldrox", "demolidores", "luxot", "rexia",
    "gunzodus", "auroria", "cyleria", "canob", "unline", "aiolosot",
    "oxygenot", "blacktalon", "noxiousot", "otmadness", "furiaot",
    "retrotibia", "netunia", "icewar", "evolunia", "natala", "arinar",
    "primot", "rezoria", "baiaksp", "brazzinum", "pbotwars", "amonot",
    "mazeot", "redbaiak", "baiakworld", "nostalther", "baiakao", "taleon",
    "vantoria", "marlboro", "mythibia", "thornia", "slaynville", "necroxia",
    "taleonaura", "baiakeria", "heroserv", "giveria", "oldlucera", "glabela",
    "underwar", "baiakeros", "middleearth", "drakonia", "spiderot",
    "valdraken", "vestia", "tibiara", "alastera", "kimeraot", "balrogot",
    "mexas", "elderan", "modukot", "exordionlegacy", "jobot", "treasura",
    "valeriaot", "falumirot", "vendettaots", "realots", "geniumot",
    "aqueleot", "vanyria", "dragot", "galanaxot", "cyntara", "zinxot",
    "alphaot", "arcananemesis", "arcananmsis", "arcana nemesis", "tyr",
}

function antiAdvertising.normalizeText(text)
    if not text then return "" end
    text = text:lower()
    local accents = {
        ["á"] = "a", ["à"] = "a", ["ã"] = "a", ["â"] = "a", ["ä"] = "a",
        ["é"] = "e", ["è"] = "e", ["ê"] = "e", ["ë"] = "e",
        ["í"] = "i", ["ì"] = "i", ["î"] = "i", ["ï"] = "i",
        ["ó"] = "o", ["ò"] = "o", ["õ"] = "o", ["ô"] = "o", ["ö"] = "o",
        ["ú"] = "u", ["ù"] = "u", ["û"] = "u", ["ü"] = "u",
        ["ç"] = "c", ["ñ"] = "n"
    }
    for accent, normal in pairs(accents) do
        text = text:gsub(accent, normal)
    end
    return text
end

function antiAdvertising.checkText(text)
    if not text or text == "" then
        return false, nil
    end
    local normalizedText = antiAdvertising.normalizeText(text)
    if normalizedText:find("https?://") or normalizedText:find("%f[%w]www%f[%W]") then
        return true, "www"
    end
    for _, ending in ipairs(antiAdvertising.addressEndings) do
        if normalizedText:find("[^%s%p]%." .. ending .. "%f[%W]") then
            return true, ending
        end
    end
    for _, word in ipairs(antiAdvertising.blockedWords) do
        if normalizedText:find("%f[%w]" .. word .. "%f[%W]") then
            return true, word
        end
    end
    return false, nil
end

-- Global function called by the C++ engine (Game::playerSay)
function checkMessage(text, isStaff)
    if isStaff then
        return false, ""
    end
    
    local hasBlockedWord, word = antiAdvertising.checkText(text)
    
    if hasBlockedWord then
        return true, "[Mensaje bloqueado por contener publicidad]."
    end
    
    return false, ""
end

return antiAdvertising
